#include "pso/system/RelModuleBuffer.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "types.h"
#include <dolphin/dvd.h>
#include <ginja/gjSystem.h>
#include <ginja/GinjaView.h>
#include <stddef.h>
#include <string.h>
#include "pso/system/movie/TMovie.h"
#include "pso/network/TLobby.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/CameraCapture.h"
#include "pso/system/memory.h"
#include "pso/system/main_loop.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/audio/MusicControl.h"
#include "pso/ui/frontend/TAdEndText.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/task/TObject.h"
#include "pso/system/RelModule.h"
#include "pso/ui/frontend/EndingSequence.h"
#include "pso/ui/frontend/OpeningMovie.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/ui/charcreate/CharCreateScene.h"
#include "pso/system/ControllerInputState.h"

const char *TMovie::class_name = "TMovie";
// The eye, target and up of the view a movie plays in.
static const Vec movie_camera_eye = { 0.0f, 0.0f, 0.0f };
static const Vec movie_camera_target = { 0.0f, 0.0f, 1.0f };
static const Vec movie_camera_up = { 0.0f, 1.0f, 0.0f };

void set_ending_movie_active(void) {
    ending_movie_active_flag = 1;
}

void set_movie_reset_requested(void) {
    movie_reset_requested = 1;
}

int get_opening_movie_selector(void) {
    return opening_movie_selector;
}

TMovie::TMovie(TObject *parent, const char *filename, void (*finish_callback)(TMovie *), s32 movie_mode,
               s32 is_normal_ending, s32)
    : TObject(parent) {
    m_name = class_name;
    this->finish_callback = finish_callback;
    module = NULL;
    this->movie_mode = movie_mode;
    player = NULL;
    strncpy(this->filename, filename, sizeof(this->filename));
    RelModuleBuffer *loaded = new RelModuleBuffer;
    if (loaded != NULL) {
        loaded = load_rel_module(loaded, "movie.rel");
    }
    module = loaded;
    player = new MovieState(filename, this->movie_mode, (u8) !this->movie_mode, is_normal_ending);
}

void TMovie::run_task() {
    TAdEndText *txt;
    if (this->module == NULL || this->player == NULL) {
        this->queue_destruction();
        return;
    }
    render_tick();
    render_tick();
    calc_frame_buffer_size((u32 *)video_initial_display_framebuffer, (u32 *)video_initial_draw_framebuffer);
    txt = NULL;
    if (is_ending_sequence_active()) {
        txt = new TAdEndText(this);
    }
    for (;;) {
        if (this->check_skip_input() != 0) {
            break;
        }
        begin_gx_frame();
        update_controller_input();
        update_keyboard_input_frame();
        this->player->decode_frame();
        if (movie_mode != 0) {
            this->player->update_stop();
            run_frame_update_callback();
        } else {
            Vec eye = movie_camera_eye;
            Vec at = movie_camera_target;
            Vec up = movie_camera_up;
            // 0x4B angle units (under half a degree), not 75 degrees like the other callers.
            set_perspective_projection_from_fov(0x4B, 1.1333334f, 1.0f, 21000.0f);
            set_camera_look_at(&eye, &at, &up);
            this->player->update_stop();
            if (txt != NULL) {
                txt->run_task();
                txt->render();
            }
            render_tick();
        }
    }
    this->queue_destruction();
}

s32 TMovie::check_skip_input() {
    if (is_ending_sequence_active()) {
        if ((run_disk_error_check() == 0) || this->player->is_playback_finished() ||
            (static_cast<s8>(poll_reset_request()) != 0)) {
            if ((run_disk_error_check() == 0) || (static_cast<s8>(poll_reset_request()) != 0)) {
                set_ending_movie_active();
            }
            return 1;
        }
    } else {
        switch (get_opening_movie_purpose()) {
        case OPENING_MOVIE_PURPOSE_ATTRACT:
            if (test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_A) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_B) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_X) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_Y) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_START) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_UP) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_DOWN) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_LEFT) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_RIGHT) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_L) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_R) ||
                test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_A) ||
                test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B) ||
                (run_disk_error_check() == 0) || (check_reset_button() != 0) || this->player->is_playback_finished()) {
                set_queued_main_phase(MAIN_PHASE_TIME_SET);
                return 1;
            }
            break;
        case OPENING_MOVIE_PURPOSE_NEW_CHARACTER: {
            s32 reset_pressed = 0;
            if (check_reset_button() != 0) {
                reset_pressed = 1;
            }
            if (test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_B) ||
                test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[0], BUTTON_START) ||
                test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_A) ||
                test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B) ||
                (run_disk_error_check() == 0) || (reset_pressed != 0) || this->player->is_playback_finished()) {
                if ((static_cast<s8>(poll_reset_request()) != 0) || (reset_pressed != 0)) {
                    set_movie_reset_requested();
                }
                return 1;
            }
            break;
        }
        }
    }
    return 0;
}

void TMovie::render_until_finished() {
    for (;;) {
        if ((DVDCheckDisk() != 0) || (run_disk_error_check() != 0)) {
            break;
        }
        render_tick();
    }
}

TMovie::~TMovie() {
    this->render_until_finished();
    render_tick();
    if (player != NULL) {
        delete player;
        player = NULL;
    }
    render_tick();
    render_tick();
    RelModuleBuffer *loaded = module;
    if (loaded != NULL) {
        destroy_rel_module(loaded, 1);
        module = NULL;
    }
    render_tick();
    if (finish_callback != NULL) {
        finish_callback(this);
    }
    set_pre_retrace_callback();
}

void MovieState::init(const char *filename) {
    reset_movie_state();
    // Everything from the handle up to the movie mode, which the constructor has already set.
    memset(&handle, 0, offsetof(MovieState, movie_mode) - offsetof(MovieState, handle));
    buffer = xmalloc(MOVIE_WORK_BUFFER_SIZE);
    handle = NULL;
    pad_C8 = 1;
    pad_C4 = 0;
    strcpy(this->filename, filename);
    init_params.vsync_hz = 59.94f;
    init_params.display_cycle = 1;
    init_params.display_latency = 2;
    init_params.decode_server = 0;
    mwPlyInitSfdFx_hook(&init_params);
}

void MovieState::free_buffer() {
    if (buffer != NULL) {
        xfree(buffer);
        buffer = NULL;
    }
    mwPlyFinishSfdFx_hook();
    reset_and_release_capture_texture();
}

void MovieFrameInfo::copy(MovieFrameInfo *src) {
    buffer = src->buffer;
    frame_id = src->frame_id;
    width = src->width;
    height = src->height;
    body[0] = src->body[0];
    body[1] = src->body[1];
    body[2] = src->body[2];
    body[3] = src->body[3];
    body[4] = src->body[4];
    body[5] = src->body[5];
    body[6] = src->body[6];
    body[7] = src->body[7];
    body[8] = src->body[8];
    body[9] = src->body[9];
    body[10] = src->body[10];
    body[11] = src->body[11];
}

s32 MovieState::decode_frame() {
    MovieFrameInfo current;
    s32 stat;

    if (movie_mode != 0) {
        flush_and_reset();
    }
    mwPlyGetCurFrm_hook(handle, &current);
    if (current.buffer != 0) {
        if (movie_mode != 0) {
            set_pending_movie_frame(current.buffer, current.width, current.height);
        } else {
            flush_framebuffer(this, handle, &current);
        }
        frame.copy(&current);
        mwPlyRelCurFrm_hook(handle);
    }
    stat = handle->vt->get_status(handle);
    if (stat == MWSFD_STAT_PLAYEND) {
        return 0;
    }
    status = stat;
    return 1;
}

void MovieState::init_sfd_player(s32 is_ending, s32 is_normal_ending) {
    MwsfdCrePrm *params = &create_params;
    MwsfdPly *ply;

    work = buffer;
    pad_48 = 0x11;
    if (is_ending != 0) {
        params->file_type = 1;
    } else {
        params->file_type = 2;
    }
    params->max_bps = 6000000;
    params->max_width = 640;
    params->max_height = 480;
    params->frame_pool_count = 3;
    params->work_size = mwPlyCalcWorkCprmSfd_hook(params);
    if (params->work_size > MOVIE_WORK_BUFFER_SIZE) {
        return;
    }
    params->work = work;
    params->pad_14 = 1;
    ply = mwPlyCreateSofdec_hook(params);
    handle = ply;
    if (is_ending != 0) {
        if (is_normal_ending != 0) {
            mwPlyEntryFname_hook(ply, "ending_normal.sfd");
        } else {
            mwPlyEntryFname_hook(ply, "ult01.sfd");
            mwPlyEntryFname_hook(ply, "ult02.sfd");
            mwPlyEntryFname_hook(ply, "ult03.sfd");
            mwPlyEntryFname_hook(ply, "ult03.sfd");
            mwPlyEntryFname_hook(ply, "ult03.sfd");
            mwPlyEntryFname_hook(ply, "ult04.sfd");
        }
        mwPlyStartSeamless_hook(ply);
        mwPlyReleaseSeamless_hook(ply);
    } else {
        ply->vt->start_fname(ply, filename);
    }
    ply->vt->set_output_vol(ply, get_music_user_gain());
}

void MovieState::release() {
    handle->vt->destroy(handle);
    handle = NULL;
}

void MovieState::update_stop() {
    if (movie_mode != 0) {
        check_finished();
        return;
    }
    stop_if_advanced();
}

s32 MovieState::is_playback_finished() {
    if (handle->vt->get_status(handle) == MWSFD_STAT_PLAYEND) {
        return 1;
    }
    return 0;
}

s32 MovieState::check_finished() {
    if (status >= 2) {
        flip_frame_buffer();
    }
    return 1;
}

s32 MovieState::stop_if_advanced() {
    if (status >= 2) {
        draw_screen_quad(-1, 0, 0.0f);
    }
    return 1;
}

MovieState::MovieState(const char *filename, s32 movie_mode, s32 is_ending, s32 is_normal_ending) {
    this->movie_mode = movie_mode;
    pad_00 = 0;
    init(filename);
    init_sfd_player(is_ending, is_normal_ending);
    if (is_ending != 0) {
        play_area_music("CUBE_ENDING.adx");
    } else if ((get_opening_movie_purpose() == OPENING_MOVIE_PURPOSE_ATTRACT) && (get_opening_movie_selector() == 1)) {
        play_area_music("CUBE_OPENING.adx");
    } else {
        play_area_music("OPENING.ADX");
    }
}

MovieState::~MovieState() {
    release();
    free_buffer();
    stop_audio_streams();
}
