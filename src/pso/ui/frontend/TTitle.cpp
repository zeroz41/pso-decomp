#include "pso/system/TFadeOut.h"
#include "pso/system/TFadeIn.h"
#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/system/scene/OnlineLobbyScene.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/camera/CameraViewParams.h"
#include "pso/ui/TTitleFront.h"
#include "pso/ui/TTitleMenu.h"
#include "pso/ui/frontend/TTitle.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/map/FloorArea.h"
#include "pso/ui/frontend/OpeningMovie.h"
#include "pso/ui/frontend/TTitleBack.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/item/TItemReverseTechCtrl.h"
#include "pso/enemy/dolmolm/TObjEneDolmOlm.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/object/TObjLuker.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/TitleTextureResources.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/map/area/AreaScene.h"
#include "pso/render/GinjaTexture.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/audio/MusicControl.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "ArrayCount.h"
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/ui/Language.h"

extern int lobby_game_mode_state;

struct TCameraCtrl;

NJS_TEXNAME title_texture_entries[21] = {
    { (char *)"f256_ad", 0, 0 },           { (char *)"f256_psotitle", 0, 0 },     { (char *)"f256_psotitle02", 0, 0 },
    { (char *)"f256_titlealpha01", 0, 0 }, { (char *)"f256_titlealpha02", 0, 0 }, { (char *)"f256_titlealpha03", 0, 0 },
    { (char *)"f256_titlealpha04", 0, 0 }, { (char *)"f256_titlealpha05", 0, 0 }, { (char *)"f256_titlealpha06", 0, 0 },
    { (char *)"f256_titlealpha07", 0, 0 }, { (char *)"f256_titlealpha08", 0, 0 }, { (char *)"f512_mahoujin", 0, 0 },
    { (char *)"f512_mahoujin_b", 0, 0 },   { (char *)"s256_1st_title01", 0, 0 },  { (char *)"s256_1st_title02", 0, 0 },
    { (char *)"s256_1st_title03", 0, 0 },  { (char *)"s256_1st_title04", 0, 0 },  { (char *)"s256_1st_title05", 0, 0 },
    { (char *)"s256_1st_title06", 0, 0 },  { (char *)"s256_1st_title07", 0, 0 },  { (char *)"s256_1st_title08", 0, 0 },
};

NJS_TEXLIST title_texture_list = { title_texture_entries, 21 };

FloorResourceCallbacks lobby_load_callback_table[4] = {
    { load_title_menu_resources, free_title_menu_resources },
    { clear_lobby_global_flags, free_lobby_global_flags },
    { load_title_texture_resources, free_title_texture_resources },
    { load_title_background_resources, free_title_background_resources },
};

typedef void (TTitle::*TitleStateHandler)();

// Indexed by lobby_game_mode_state (each handler stores its own index).
TitleStateHandler state_handler_pmf_table[4] = {
    &TTitle::enter_chg_game_mode,
    &TTitle::enter_game_mode_change,
    &TTitle::request_change_game_mode,
    &TTitle::open_keyboard,
};

// Sprite cells of the title textures (size, centre, uv rectangle, texture id),
// shared by every lobby_record_table sprite.
NJS_TEXANIM title_sprite_frames[46] = {
    { 256, 256, 0, 0, 0, 0, 256, 256, 0, 0 },  { 256, 256, 0, 0, 0, 0, 256, 256, 1, 0 },
    { 256, 256, 0, 0, 0, 0, 256, 256, 2, 0 },  { 256, 256, 0, 0, 0, 0, 256, 256, 3, 0 },
    { 128, 128, 0, 0, 0, 0, 256, 256, 4, 0 },  { 128, 128, 0, 0, 0, 0, 256, 256, 5, 0 },
    { 128, 128, 0, 0, 0, 0, 256, 256, 6, 0 },  { 128, 128, 0, 0, 0, 0, 256, 256, 7, 0 },
    { 256, 96, 0, 0, 0, 0, 255, 95, 8, 0 },    { 256, 160, 0, 0, 0, 96, 255, 255, 8, 0 },
    { 256, 32, 0, 0, 0, 0, 255, 31, 0, 0 },    { 256, 32, 0, 0, 0, 32, 255, 63, 0, 0 },
    { 256, 32, 0, 0, 0, 64, 255, 95, 0, 0 },   { 256, 32, 0, 0, 0, 96, 255, 127, 0, 0 },
    { 256, 32, 0, 0, 0, 128, 255, 159, 0, 0 }, { 16, 18, 0, 0, 0, 224, 15, 241, 0, 0 },
    { 16, 18, 0, 0, 0, 224, 15, 241, 0, 0 },   { 16, 18, 0, 0, 0, 224, 15, 241, 0, 0 },
    { 16, 18, 0, 0, 0, 224, 15, 241, 0, 0 },   { 16, 18, 0, 0, 16, 224, 31, 241, 0, 0 },
    { 16, 18, 0, 0, 16, 224, 31, 241, 0, 0 },  { 16, 18, 0, 0, 16, 224, 31, 241, 0, 0 },
    { 16, 18, 0, 0, 16, 224, 31, 241, 0, 0 },  { 16, 18, 0, 0, 32, 224, 47, 241, 0, 0 },
    { 16, 18, 0, 0, 32, 224, 47, 241, 0, 0 },  { 16, 18, 0, 0, 32, 224, 47, 241, 0, 0 },
    { 16, 18, 0, 0, 32, 224, 47, 241, 0, 0 },  { 16, 18, 0, 0, 49, 224, 64, 241, 0, 0 },
    { 16, 18, 0, 0, 49, 224, 64, 241, 0, 0 },  { 16, 18, 0, 0, 49, 224, 64, 241, 0, 0 },
    { 16, 18, 0, 0, 49, 224, 64, 241, 0, 0 },  { 16, 18, 0, 0, 65, 224, 80, 241, 0, 0 },
    { 16, 18, 0, 0, 65, 224, 80, 241, 0, 0 },  { 16, 18, 0, 0, 65, 224, 80, 241, 0, 0 },
    { 16, 18, 0, 0, 65, 224, 80, 241, 0, 0 },  { 16, 18, 0, 0, 81, 224, 96, 241, 0, 0 },
    { 16, 18, 0, 0, 81, 224, 96, 241, 0, 0 },  { 16, 18, 0, 0, 81, 224, 96, 241, 0, 0 },
    { 16, 18, 0, 0, 81, 224, 96, 241, 0, 0 },  { 128, 24, 0, 0, 0, 128, 127, 151, 0, 0 },
    { 16, 18, 0, 0, 128, 32, 144, 50, 0, 0 },  { 16, 18, 0, 0, 144, 32, 160, 50, 0, 0 },
    { 16, 18, 0, 0, 160, 32, 176, 50, 0, 0 },  { 16, 18, 0, 0, 49, 224, 55, 242, 0, 0 },
    { 16, 18, 0, 0, 55, 224, 71, 242, 0, 0 },  { 16, 18, 0, 0, 87, 224, 103, 242, 0, 0 },
};

// Title screen sprites; get_record hands one to draw_with_camera.
NJS_SPRITE lobby_record_table[46] = {
    { { 0.0f, -16.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 0.0f, 240.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 256.0f, -16.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 256.0f, 240.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 512.0f, -16.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 512.0f, 112.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 512.0f, 240.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 512.0f, 368.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 96.0f, 172.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 352.0f, 172.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 193.0f, 338.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 193.0f, 300.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 193.0f, 332.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 193.0f, 364.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 193.0f, 396.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 192.0f, 308.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 192.0f, 340.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 192.0f, 372.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 192.0f, 404.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 208.0f, 308.0f, 0.0f }, 14.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 208.0f, 340.0f, 0.0f }, 14.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 208.0f, 372.0f, 0.0f }, 14.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 208.0f, 404.0f, 0.0f }, 14.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 432.0f, 308.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 432.0f, 340.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 432.0f, 372.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 432.0f, 404.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 192.0f, 308.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 192.0f, 340.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 192.0f, 372.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 192.0f, 404.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 208.0f, 308.0f, 0.0f }, 14.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 208.0f, 340.0f, 0.0f }, 14.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 208.0f, 372.0f, 0.0f }, 14.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 208.0f, 404.0f, 0.0f }, 14.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 432.0f, 308.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 432.0f, 340.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 432.0f, 372.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 432.0f, 404.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 259.0f, 415.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 208.0f, 418.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 224.0f, 418.0f, 0.0f }, 12.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 416.0f, 418.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 192.0f, 418.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 208.0f, 418.0f, 0.0f }, 12.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
    { { 432.0f, 418.0f, 0.0f }, 1.0f, 1.0f, 0, &title_texture_list, title_sprite_frames },
};

// Texture archive per language (Japanese, then English for the others);
// initialize_lobby_title_scene copies the whole table before indexing it.
const TitleTextureFilenameTable title_texture_filename_table = {
    { "Title", "Title_eng", "Title_eng", "Title_eng", "Title_eng" },
};

TTitle *title_instance;
int lobby_game_mode_state;
NJS_TEXLIST *lobby_title_texture_list;

void clear_multi_chr_select_slot_chosen() {
    multi_chr_select_slot_chosen = 0;
}

void initialize_lobby_title_scene(void) {
    title_instance = NULL;
    update_menu_cursor();
    TitleTextureFilenameTable names = title_texture_filename_table;
    lobby_title_texture_list = &title_texture_list;
    load_streamed_prs_texture(names.archive[current_language], &title_texture_list);
    run_load_callback_table(lobby_load_callback_table, sizeof(lobby_load_callback_table));
    clear_challenge_task_created();
    set_current_floor_area(0);
}

void destroy_global_object() {
    call_funcs_reverse(lobby_load_callback_table, sizeof(lobby_load_callback_table));
    if (lobby_title_texture_list != NULL) {
        release_texture_list(lobby_title_texture_list);
        lobby_title_texture_list = NULL;
    }
}

TTitle::TTitle(TObject *parent) : TObject(parent) {
    title_instance = this;
    pad_30 = 0;
    attract_tick = 0;
    auxiliary_window = NULL;
    transition_flags = 0;
    set_fallback_main_phase(MAIN_PHASE_LOGO);
    TAdMultiPlyChrSelectGC::reset_slot_selections();
    reset_multi_chr_select_state();
    clear_multi_chr_select_slot_chosen();
    lobby_game_mode_state = 0;
    if (get_video_standard() == VIDEO_STANDARD_NTSC) {
        attract_timeout = 1200;
    } else {
        attract_timeout = 800;
    }
    title_layer = new TTitleBack(this);
    transition_controller = new TTitleMenu(this);
    overlay_layer = new TTitleFront(tl_clipout);
    pad_28 = 0;
    if (transition_controller != NULL) {
        transition_controller->suspend_update();
    }
    TAdMultiChgGameModeGC::apply_bgm_col_ctrl("title.adx");
    {
        CameraViewParams cam;
        cam.screen.projection.center_x = 320.0f;
        cam.screen.projection.center_y = 200.0f;
        cam.screen.viewport_width = 640.0f;
        cam.screen.viewport_height = 480.0f;
        cam.scissor.y0 = cam.scissor.x0 = 0.0f;
        cam.scissor.x1 = 20.0f;
        cam.scissor.y1 = 15.0f;
        cam.view_scale[0] = 1.0f;
        cam.view_scale[1] = 0.85f;
        cam.begin_override();
    }
    {
        NJS_POINT3 v = { 0.0f, 0.0f, -47.0f };
        transition_children[0] = create_particle_controller(&v, 483, 1);
        transition_children[1] = create_particle_controller(&v, 484, 1);
        transition_children[2] = create_particle_controller(&v, 485, 1);
    }
    new TFadeIn(tl_fade, destroy_download_server);
    TItemReverseTechCtrl::create(this);
}

TTitle::~TTitle() {
    title_instance = NULL;
    if (overlay_layer != NULL) {
        overlay_layer->queue_destruction();
    }
    close_auxiliary_window();
    end_view_override();
    stop_audio_streams();
}

void TTitle::close_auxiliary_window() {
    if (auxiliary_window != NULL) {
        auxiliary_window->queue_destruction();
        auxiliary_window = NULL;
    }
}

void TTitle::run_task() {
    TAdMultiChgGameModeGC::set_default_camera();
    if (TAdPlayerLoadGC::probe_card_slot(0) == 0) {
        for (s32 i = 0; i != ARRAY_COUNT(transition_children); i++) {
            if (transition_children[i] != NULL) {
                transition_children[i]->queue_destruction();
                transition_children[i] = NULL;
            }
        }
        TAdMultiChgGameModeGC::open_time_set_scene();
        return;
    }
    if (attract_tick < attract_timeout) {
        if (hardware_keyboard_state.has_any_key_pressed() || any_pad_input_active()) {
            attract_tick = 0;
        }
        dispatch_title_choice();
    }
    if (attract_timeout == attract_tick) {
        transition_controller->suspend_update();
        start_music_crossfade(30);
    }
    if (attract_timeout < attract_tick && start_offline_seq() != 0) {
        set_fallback_main_phase(MAIN_PHASE_TITLE);
        set_opening_movie_purpose(OPENING_MOVIE_PURPOSE_ATTRACT);
        request_main_phase(MAIN_PHASE_OPENING_MOVIE);
    }
    attract_tick++;
}

void TTitle::render() {}

void TTitle::dispatch_title_choice() {
    if (transition_controller->is_title_choice_confirmed()) {
        set_fallback_main_phase(MAIN_PHASE_TITLE);
        if (start_offline_seq() != 0) {
            title_choice_stub();
            TitleStateHandler handler = state_handler_pmf_table[get_transition_cursor()];
            (this->*handler)();
        }
    }
}

void TTitle::enter_chg_game_mode() {
    lobby_game_mode_state = 0;
    TAdMultiChgGameModeGC::open_ex_net_confirm_scene();
}

void TTitle::enter_game_mode_change() {
    lobby_game_mode_state = 1;
    TAdMultiChgGameModeGC::open_select_game_mode_scene();
}

void TTitle::request_change_game_mode() {
    lobby_game_mode_state = 2;
    TAdMultiChgGameModeGC::open_dialing_select_scene();
}

void TTitle::open_keyboard() {
    lobby_game_mode_state = 3;
    request_main_phase(MAIN_PHASE_MODEM_CHECK);
}

void TTitle::title_choice_stub() {}

void TTitle::set_flag_and_clear_download() {
    transition_flags |= 1;
    if (transition_controller != NULL) {
        // This shared out-of-line helper clears the common TObject update flag.
        transition_controller->clear_update_suspension();
    }
}

void TTitle::hide_title_layers_and_release() {
    transition_flags |= 4;
    if (title_layer != NULL) {
        title_layer->disallow_rendering();
    }
    if (transition_controller != NULL) {
        transition_controller->disallow_rendering();
    }
    if (overlay_layer != NULL) {
        overlay_layer->disallow_rendering();
    }
    for (s32 i = 0; i != ARRAY_COUNT(transition_children); i++) {
        if (transition_children[i] != NULL) {
            transition_children[i]->queue_destruction();
            transition_children[i] = NULL;
        }
    }
}

void destroy_download_server(TObject *fade) {
    fade->queue_destruction();
    if (title_instance != NULL) {
        title_instance->set_flag_and_clear_download();
    }
}

void queue_destruction_and_cleanup(TObject *fade) {
    fade->queue_destruction();
    if (title_instance != NULL) {
        title_instance->hide_title_layers_and_release();
    }
}

s32 TTitle::start_offline_seq() {
    if (!(transition_flags & 2)) {
        new TFadeOut(tl_fade, queue_destruction_and_cleanup);
        transition_flags |= 2;
    }
    return transition_flags & 4;
}

s8 lobby_server_choice_stub(void) {
    return 0;
}

int TAdSinglePlyChrSelectGC::get_data() {
    return lobby_game_mode_state;
}

int TTitle::get_transition_cursor() {
    return transition_controller->get_cursor();
}

void bind_title_texture_list(void) {
    set_texlist(&title_texture_list);
}

NJS_SPRITE *get_record(int index) {
    return &lobby_record_table[index];
}

NJS_TEXLIST *get_title_texture_list(void) {
    return &title_texture_list;
}
