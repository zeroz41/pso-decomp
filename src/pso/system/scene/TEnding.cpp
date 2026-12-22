#include "pso/system/task/TMainTask.h"
#include "pso/system/scene/TEndingC.h"
#include "types.h"
#include "clib/fp_convert.h"
#include <ginja/gjSystem.h>
#include "pso/system/main_loop.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/TEnding.h"
#include <ginja/GinjaView.h>
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/audio/MusicControl.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/scene/TScene.h"
#include "pso/system/scene/TEndingAB.h"
#include "pso/ui/charcreate/CharacterLoadBuffer.h"
#include "pso/item/TItem.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/TObjEndingPlayer.h"
#include "pso/ui/frontend/TAdEndText.h"
#include "pso/ui/frontend/TAdRicoRingCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/map/area/AreaScene.h"
#include "pso/player/TPlyMotionCtrl.h"
#include "pso/system/AsyncFileRead.h"
#include "pso/audio/SoundRequests.h"
#include "pso/system/TFadeOut.h"
#include "pso/map/FloorArea.h"
#include "pso/system/scene/TAdEndPlayer.h"
#include "pso/effect/particle/TParticleVacuum.h"
#include "pso/system/scene/TEndingPic.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/ui/window/SmallFontText.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/item/item_create.h"
#include "pso/ui/TVMSave.h"
#include "pso/map/FloorResourceCallbacks.h"

const char TEnding::class_name_string[] = "TEnding";

// Load and release hooks of the ending scene, in pairs: run_load_callback_table
// calls the first of each pair, call_funcs_reverse the second, last pair first.
FloorResourceCallbacks ending_scene_callbacks[13] = {
    { TCameraCtrl::reset_view_state, TCameraCtrl::reset },
    { TCameraCtrl::init_default_view, TCameraCtrl::reset_default_view },
    { update_keyboard_menu, free_keyboard_soft_resources },
    { set_ending_callback, free_ending_callback },
    { ending_scene_nop_load, ending_scene_nop_release },
    { register_texture_ed_512kabe_c, TEndingC::release_lobby },
    { TEndingAB::bind_ending_wall_textures, TEndingAB::destroy_instance },
    { alloc_quest_download_buffer, free_chr_select_singleton },
    { init_item_system, free_item_system },
    { create_player_ending_motion, free_player_ending_motion },
    { init_game_player_actions, release_game_player_actions },
    { TAdEndText::load_ending_font, TAdEndText::free_resources },
    { TAdRicoRingCtrl::load_static_resource, TAdRicoRingCtrl::release_static_resource },
};

u32 ending_frame_counter;
s32 secret_ending_active;

const char *TEnding::class_name = TEnding::class_name_string;

void reset_ending_stub() {}

TEnding::TEnding() : TObject(tl_window) {
    m_name = class_name;
    reset_ending_stub();
    cleanup_game_objects();
    set_current_floor_area(1);
    switch (get_video_standard()) {
    case VIDEO_STANDARD_NTSC:
        timing_rate = 30;
        break;
    case VIDEO_STANDARD_PAL:
        timing_rate = 25;
        break;
    }
    new TEndingPic(tl_01);
    new TEndingAB(this);
    new TEndingC(this);
    ending_frame_counter = 0;
    phase = PHASE_WAIT_PIC_STAGE;
    elapsed_ticks = 0;
    TAdRicoRingCtrl *ring = new TAdRicoRingCtrl(this);
    ring_controller = ring;
    if (ring_controller != NULL)
        ring_controller->start_fade_all(2.0f * (f32)timing_rate);
    new TAdEndText(this);
}

TEnding::~TEnding() {
    secret_ending_active = 0;
    stop_audio_streams();
}

void TEnding::run_task() {
    switch (phase) {
    case PHASE_WAIT_PIC_STAGE: {
        TAdMultiChgGameModeGC::set_default_camera();
        u32 ticks = ending_frame_counter + 1;
        ending_frame_counter = ticks;
        s32 rate = timing_rate;
        if (ticks > (u32)(rate * 140)) {
            new TAdEndPlayer(this);
            phase = PHASE_WAIT_END_TEXT;
            return;
        }
        f32 duration = 2.0f * (f32)rate;
        if (ending_frame_counter > ((rate * 139) - __cvt_fp2unsigned(duration)))
            ring_controller->start_rings_anim(duration);
        return;
    }
    case PHASE_FADE_OUT:
        break;
    case PHASE_WAIT_END_TEXT:
        if (get_end_text_font_loaded_flag() != 0) {
            s32 ticks = elapsed_ticks + 1;
            elapsed_ticks = ticks;
            if (ticks > timing_rate * 10) {
                new TFadeOut(tl_fade, destroy_keyboard_objects);
                phase = PHASE_FADE_OUT;
            }
        }
        break;
    }
}

int get_ending_c_start_seconds(void) {
    return 140;
}

void TEnding::render() {}

void ending_scene_nop_load() {}

// The empty load/unload pair in ending_scene_callbacks
void ending_scene_nop_release() {}

void TEnding::start_ending_scene() {
    set_screen_size(1.0f, 0.85f);
    set_copy_clear_color_argb(0, 0, 0);
    reset_controller_input_state();
    init_map_lights(&default_scene_light_config);
    new TCameraCtrl(tl_camera);
    Vec a = { 0.0f, 0.0f, 0.0f };
    Vec b = { 0.0f, 0.0f, -100.0f };
    TCameraCtrl::select_active_controller(CAMERA_MODE_FIXED);
    set_active_camera_pose(&a, &b);
    clear_resource_load_tasks();
    run_load_callback_table(ending_scene_callbacks, sizeof(ending_scene_callbacks));
    set_fallback_main_phase(MAIN_PHASE_TITLE);
    set_queued_main_phase(MAIN_PHASE_TITLE);
    play_area_music("ending.adx");
    create_quad_sprites();
    new TEnding;
    render_tick();
}

void TEnding::start_secret_ending_scene() {
    secret_ending_active = 1;
    start_ending_scene();
}

void run_game_frame(void) {
    begin_gx_frame();
    update_controller_input();
    update_keyboard_input_frame();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render();
    main_task.render_screen_overlay();
    process_async_file_reads();
    update_sound_request_slots();
    noop();
    if (static_cast<s8>(poll_reset_request()) != 0) {
        switch_to_fallback_main_phase();
    }
    if (is_ready() != 0) {
        request_main_phase(MAIN_PHASE_RESET);
    }
    render_tick();
}

void release_ending_scene(void) {
    stop_audio_streams();
    main_task.delete_layer_children();
    call_funcs_reverse(ending_scene_callbacks, sizeof(ending_scene_callbacks));
    render_tick();
}

// Queues fade's destruction and requests MAIN_PHASE_CHAR_SELECT (MAIN_PHASE_TITLE queued after it) with the
// audio streams stopped.
void destroy_keyboard_objects(TObject *fade) {
    fade->queue_destruction();
    set_queued_main_phase(MAIN_PHASE_TITLE);
    request_main_phase(MAIN_PHASE_CHAR_SELECT);
    stop_audio_streams();
    stop_cue_stream();
}
