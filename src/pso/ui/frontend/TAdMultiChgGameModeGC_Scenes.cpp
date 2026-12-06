// The game mode select scene: the scene-change state machine of the front end (title, story/mode
// select, character select, multi-play setup...), the scene's load/release hook tables and its frame
// loop. One TU: the hook tables open its .data, the frame loop's state (.sbss) and the mode state
// (.sdata) are read and written by every part.
#include "types.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include <dolphin/mtx/GeoTypes.h>
#include <string.h>
#include "pso/map/FloorResourceCallbacks.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/system/main_loop.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/AngleLookup.h>
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/audio/MusicControl.h"
#include "pso/network/TLobby.h"
#include "pso/audio/SoundPlayback.h"
#include "pso/audio/SoundRequests.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/system/AsyncFileRead.h"
#include <ginja/gjSystem.h>
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/window/TWindowMessageLog.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/boss/derolle/TObjBoss2Tunnel_Snapshot.h"
#include "pso/ui/TLogo.h"
#include "pso/ui/frontend/TAdSEGAlogo.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/frontend/TAdDialingSelectGC.h"
#include "pso/ui/frontend/DrawLineResource.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdChrSelSlotGC.h"
#include "pso/ui/frontend/TAdEnterPPPPassGC.h"
#include "pso/ui/frontend/TAdEnterPasswordGC.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/ui/frontend/TAdEp3Exist.h"
#include "pso/ui/frontend/TAdGameStartGC.h"
#include "pso/ui/frontend/TAdMultiConfirmGC.h"
#include "pso/ui/frontend/TAdMultiOkGC.h"
#include "pso/ui/frontend/TAdChrSelPlayerGC.h"
#include "pso/ui/frontend/TAdMultiSaveGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdPlyPltAnimGC.h"
#include "pso/ui/frontend/TAdRayGC.h"
#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "pso/ui/frontend/TAdSelectTxtGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/ui/charcreate/CharacterLoadBuffer.h"
#include "pso/ui/frontend/TAdSoniclogo.h"
#include "pso/ui/frontend/TAdTimeSetGC.h"
#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/ui/frontend/TAdExNetConfirmGC.h"
#include "pso/ui/frontend/TAdLicAgreementGC.h"
#include "pso/ui/frontend/TAdTrialAgreementGC.h"
#include "pso/ui/frontend/TAdTrialModemChkGC.h"
#include "pso/ui/frontend/TAdVIConfigGC.h"
#include "pso/ui/frontend/TAdSnAkPassConfirmGC.h"
#include "pso/ui/frontend/TAdPsoPassSaveGC.h"
#include "pso/ui/frontend/TAdSystemFileCheckGC.h"
#include "pso/ui/frontend/TAdStorySelectGC.h"
#include "pso/ui/frontend/TAdMultiSelGameModeGC.h"
#include "pso/ui/frontend/TAdSelectGameModeGC.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/ui/frontend/TTitleScene.h"
#include "pso/map/area/AreaScene.h"
#include <ginja/GinjaView.h>
#include "pso/ui/window/SmallFontText.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/TAdMultiPlayerNoGC.h"
#include "pso/ui/TCharSaveSequence.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "AngleUnits.h"

// The mode the scene machine shows (create_mode_scene picks the scene object by it) and the one
// before it (sync_mode_state).
game_mode_scene_id multi_chg_game_mode_state = GAME_MODE_SCENE_NONE;
game_mode_scene_id chg_game_mode_state_synced = GAME_MODE_SCENE_NONE;

// Scene change request: the open_*_scene functions set the next scene and DESTROY_CURRENT; the frame loop
// (run_game_mode_select_frame) then destroys the current scene object and creates the next one.
game_mode_scene_change_state_id game_mode_scene_change_state;
TObject *game_mode_scene_instance;
int TAdPlayerLoadGC::load_state;

// The scene camera's start pose (init_game_mode_select_scene). File-scope objects: they open the
// unit's .rodata, before set_default_camera's own initialisers.
static const Vec game_mode_scene_camera_eye = { 0.0f, 0.0f, 0.0f };
static const Vec game_mode_scene_camera_target = { 0.0f, 0.0f, -100.0f };

// Load and release hooks of the scene, in pairs: init_game_mode_select_scene runs each load
// front to back (run_load_callback_table), release_scene_resources each release back
// to front (call_funcs_reverse).
FloorResourceCallbacks game_mode_select_scene_callbacks[23] = {
    { TCameraCtrl::reset_view_state, TCameraCtrl::reset },
    { TCameraCtrl::init_default_view, TCameraCtrl::reset_default_view },
    { update_keyboard_menu, free_keyboard_soft_resources },
    { register_texture_f256_ad_pic_2, free_global },
    { register_texture_f256_backtext, free_texture_f256_backtext },
    { register_texture_f128_ray, TAdRayGC::destroy_instance },
    { load_multi_ply_chr_select_resources, free_multi_ply_chr_select_resources },
    { TAdTimeSetGC::load_scene_resources, TAdTimeSetGC::free_scene_resources },
    { register_texture_f512_multiplay, release_texture_f512_multiplay },
    { TAdSinglePlyChrSelectGC::alloc_char_buffers, TAdSinglePlyChrSelectGC::free_callbacks },
    { TAdMultiChgGameModeGC::load_scene_resources, TAdMultiChgGameModeGC::free_scene_resources },
    { load_multi_confirm_textures, free_multi_confirm_textures },
    { register_texture_logo_e, free_held_object },
    { load_sonic_logo_texture, free_sonic_logo_texture },
    { init_chat_log_heap, free_chat_log_lines },
    { register_player_prate, free_player_prate },
    { load_data_buffers, TObjBoss2Tunnel::free_buffers },
    { KeyboardKeyState::reset_global_keys_b, KeyboardKeyState::reset_global_keys_a },
    { TWindowCtrlMain::reset_windows, TWindowCtrlMain::free_all_windows },
    { set_ending_callback, free_ending_callback },
    { load_keyboard_resources, free_keyboard_resources },
    { alloc_quest_download_buffer, free_chr_select_singleton },
    { load_draw_line_task_resource, free_draw_line_task_resource },
};

// The front-end screens' hooks, run after the table above and released before it.
FloorResourceCallbacks lobby_scene_release_callback_table[7] = {
    { initialize_lobby_title_scene, destroy_global_object },
    { load_title_midashi_texture, free_title_midashi_texture },
    { load_player_tex_texture, free_player_tex_texture },
    { load_select_gamen_texture, free_select_gamen_texture },
    { load_select_cursor_texture, free_select_cursor_texture },
    { load_chr_sel_slot_texture, free_chr_sel_slot_texture },
    { update_menu_cursor_selection, free_global_object },
};

void TAdMultiChgGameModeGC::sync_mode_state() {
    chg_game_mode_state_synced = multi_chg_game_mode_state;
}

void TAdMultiChgGameModeGC::init_title_phase() {
    init_game_mode_select_scene();
    TAdMultiChgGameModeGC::open_title_scene();
    render_tick();
}

void TAdMultiChgGameModeGC::init_story_select_phase() {
    init_game_mode_select_scene();
    TAdMultiChgGameModeGC::open_story_select_scene();
    render_tick();
}

void TAdMultiChgGameModeGC::init_time_set_phase() {
    init_game_mode_select_scene();
    TAdMultiChgGameModeGC::open_time_set_scene();
    render_tick();
}

void TAdMultiChgGameModeGC::init_multi_save_phase() {
    init_game_mode_select_scene();
    TAdMultiChgGameModeGC::open_multi_save_scene();
    render_tick();
}

void TAdMultiChgGameModeGC::init_enter_password_phase() {
    init_game_mode_select_scene();
    TAdMultiChgGameModeGC::open_enter_password_scene();
    render_tick();
}

void TAdMultiChgGameModeGC::init_trial_agreement_phase() {
    init_game_mode_select_scene();
    TAdMultiChgGameModeGC::open_trial_agreement_scene();
    render_tick();
}

void TAdMultiChgGameModeGC::open_ep3_exist_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_EP3_EXIST;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::init_level_select_phase() {
    init_game_mode_select_scene();
    TAdMultiChgGameModeGC::open_level_select_scene();
    render_tick();
}

void TAdMultiChgGameModeGC::init_dialing_select_phase() {
    init_game_mode_select_scene();
    TAdMultiChgGameModeGC::open_dialing_select_scene();
    render_tick();
}

void run_game_mode_select_frame(void) {
    switch (game_mode_scene_change_state) {
    case GAME_MODE_SCENE_CHANGE_NONE:
        break;
    case GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT:
        if (game_mode_scene_instance != NULL) {
            game_mode_scene_instance->queue_destruction();
            game_mode_scene_instance = NULL;
        }
        game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_CREATE_NEXT;
        break;
    case GAME_MODE_SCENE_CHANGE_CREATE_NEXT:
        game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_NONE;
        TAdMultiChgGameModeGC::create_mode_scene();
        break;
    }
    begin_gx_frame();
    update_controller_input();
    update_keyboard_input_frame();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render();
    main_task.render_screen_overlay();
    process_async_file_reads();
    update_sound_request_slots();
    TAdSinglePlyChrSelectGC::run_save_load_sequence();
    noop();
    if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        if (static_cast<s8>(poll_reset_request()) != 0) {
            switch_to_fallback_main_phase();
        }
        if (is_ready() != 0) {
            request_main_phase(MAIN_PHASE_RESET);
        }
    }
    render_tick();
}

void init_game_mode_select_scene(void) {
    s32 i;
    f32 c;
    void *p;
    set_screen_size(1.0f, 1.0f);
    set_copy_clear_color_argb(0, 0, 0);
    for (i = 0; i < 128; i++) {
    }
    reset_controller_input_state();
    clear_resource_load_tasks();
    reset_keyboard_state();
    apply_phase_keyboard_mode();
    run_load_callback_table(game_mode_select_scene_callbacks, sizeof(game_mode_select_scene_callbacks));
    if (is_area_transfer_pending()) {
        invoke_callback();
        TLobby::clear_callback_and_reset_keyboard();
        reset_keyboard_state();
        return;
    }
    run_load_callback_table(lobby_scene_release_callback_table, sizeof(lobby_scene_release_callback_table));
    if (is_area_transfer_pending()) {
        invoke_callback();
        TLobby::clear_callback_and_reset_keyboard();
        reset_keyboard_state();
        return;
    }
    TLobby::clear_callback_and_reset_keyboard();
    TParticleCtrl::init_heap(0x100000);
    init_menu_scene_lights(&default_scene_light_config, 4);
    scene_light_state.direction.y = -1.0f * sin_table_lookup(ANGLE_DEGREES(30));
    c = cos_table_lookup(ANGLE_DEGREES(30));
    scene_light_state.direction.x = c * sin_table_lookup(0x9000);
    scene_light_state.direction.z = c * cos_table_lookup(0x9000);
    new TCameraCtrl(tl_camera);
    {
        Vec eye = game_mode_scene_camera_eye;
        Vec at = game_mode_scene_camera_target;
        TCameraCtrl::select_active_controller(CAMERA_MODE_FIXED);
        set_active_camera_pose(&eye, &at);
    }
    create_quad_sprites();
    p = (void *)new TWindowCtrlMain();
    game_mode_scene_instance = 0;
    load_floor_sound_bank(0);
}

void release_scene_resources() {
    refresh_render_state();
    stop_audio_streams();
    if (game_mode_scene_instance != NULL) {
        game_mode_scene_instance->queue_destruction();
        game_mode_scene_instance = NULL;
    }
    main_task.delete_layer_children();
    call_funcs_reverse(lobby_scene_release_callback_table, sizeof(lobby_scene_release_callback_table));
    call_funcs_reverse(game_mode_select_scene_callbacks, sizeof(game_mode_select_scene_callbacks));
    TParticleCtrl::free_heap();
    clear_resource_load_tasks();
    render_tick();
}

void load_lobby_scene_resources(void) {
    run_load_callback_table(lobby_scene_release_callback_table, sizeof(lobby_scene_release_callback_table));
}

void unload_lobby_scene_resources(void) {
    call_funcs_reverse(lobby_scene_release_callback_table, sizeof(lobby_scene_release_callback_table));
}

void TAdMultiChgGameModeGC::create_mode_scene() {
    TObject *p;
    switch (multi_chg_game_mode_state) {
    case GAME_MODE_SCENE_TITLE:
    case GAME_MODE_SCENE_TIME_SET:
    case GAME_MODE_SCENE_MULTI_SAVE:
    case GAME_MODE_SCENE_VI_CONFIG:
    case GAME_MODE_SCENE_LOGO:
    case GAME_MODE_SCENE_EX_NET_CONFIRM:
    case GAME_MODE_SCENE_TRIAL_MODEM_CHK:
    case GAME_MODE_SCENE_TRIAL_AGREEMENT:
    case GAME_MODE_SCENE_SYSTEM_FILE_CHECK:
        break;
    default:
        TAdMultiChgGameModeGC::apply_bgm_col_ctrl("advr.adx");
        break;
    }
    switch (multi_chg_game_mode_state) {
    case GAME_MODE_SCENE_TITLE:
        game_mode_scene_instance = new TTitleScene(tl_01);
        break;
    case GAME_MODE_SCENE_STORY_SELECT:
        game_mode_scene_instance = new TAdStorySelectGC(tl_01);
        break;
    case GAME_MODE_SCENE_SELECT_GAME_MODE:
        game_mode_scene_instance = new TAdSelectGameModeGC(tl_01);
        break;
    case GAME_MODE_SCENE_SINGLE_PLY_CHR_SELECT:
        game_mode_scene_instance = new TAdSinglePlyChrSelectGC(tl_01);
        break;
    case GAME_MODE_SCENE_MULTI_PLY_CHR_SELECT:
        game_mode_scene_instance = TAdMultiPlyChrSelectGC::get_or_create(tl_01, TAdMultiPlyChrSelectGC::MODE_SELECT);
        break;
    case GAME_MODE_SCENE_TIME_SET:
        game_mode_scene_instance = (TObject *)new TAdTimeSetGC(tl_01);
        break;
    case GAME_MODE_SCENE_MULTI_SAVE:
        game_mode_scene_instance = (TObject *)new TAdMultiSaveGC(tl_01);
        break;
    case GAME_MODE_SCENE_MULTI_CONFIRM:
        game_mode_scene_instance = new TAdMultiConfirmGC(tl_01);
        break;
    case GAME_MODE_SCENE_MULTI_CHG_GAME_MODE:
        game_mode_scene_instance = new TAdMultiChgGameModeGC(tl_01);
        break;
    case GAME_MODE_SCENE_MULTI_SEL_GAME_MODE:
        game_mode_scene_instance = new TAdMultiSelGameModeGC(tl_01, TAdMultiSelGameModeGC::MODE_FROM_CONFIRM);
        break;
    case GAME_MODE_SCENE_MULTI_SEL_GAME_MODE_CHANGE:
        game_mode_scene_instance = new TAdMultiSelGameModeGC(tl_01, TAdMultiSelGameModeGC::MODE_FROM_CHANGE_MENU);
        break;
    case GAME_MODE_SCENE_MULTI_PLY_CHR_SAVE:
        game_mode_scene_instance = TAdMultiPlyChrSelectGC::get_or_create(tl_01, TAdMultiPlyChrSelectGC::MODE_SAVE);
        break;
    case GAME_MODE_SCENE_ENTER_SERIAL_ACCESS:
        game_mode_scene_instance = new TAdEnterSerialAccessGC(tl_02);
        break;
    case GAME_MODE_SCENE_ENTER_PASSWORD:
        game_mode_scene_instance = new TAdEnterPasswordGC(tl_02);
        break;
    case GAME_MODE_SCENE_LIC_AGREEMENT:
        game_mode_scene_instance = new TAdLicAgreementGC(tl_01);
        break;
    case GAME_MODE_SCENE_VI_CONFIG:
        game_mode_scene_instance = new TAdVIConfigGC(tl_01);
        break;
    case GAME_MODE_SCENE_LOGO:
        p = new TLogo(tl_01);
        game_mode_scene_instance = p;
        break;
    case GAME_MODE_SCENE_SN_AK_PASS_CONFIRM:
        game_mode_scene_instance = new TAdSnAkPassConfirmGC(tl_01);
        break;
    case GAME_MODE_SCENE_EX_NET_CONFIRM:
        game_mode_scene_instance = new TAdExNetConfirmGC(tl_01);
        break;
    case GAME_MODE_SCENE_TRIAL_MODEM_CHK:
        game_mode_scene_instance = new TAdTrialModemChkGC(tl_01);
        break;
    case GAME_MODE_SCENE_TRIAL_AGREEMENT:
        game_mode_scene_instance = new TAdTrialAgreementGC(tl_01);
        break;
    case GAME_MODE_SCENE_MULTI_PLY_CHR_CHANGE:
        game_mode_scene_instance = TAdMultiPlyChrSelectGC::get_or_create(tl_01, TAdMultiPlyChrSelectGC::MODE_CHANGE);
        break;
    case GAME_MODE_SCENE_ENTER_PPP_PASS:
        game_mode_scene_instance = new TAdEnterPPPPassGC(tl_01);
        break;
    case GAME_MODE_SCENE_PSO_PASS_SAVE:
        game_mode_scene_instance = new TAdPsoPassSaveGC(tl_01);
        break;
    case GAME_MODE_SCENE_SYSTEM_FILE_CHECK:
        game_mode_scene_instance = new TAdSystemFileCheckGC(tl_01);
        break;
    case GAME_MODE_SCENE_EP3_EXIST:
        game_mode_scene_instance = new TAdEp3Exist(tl_01);
        break;
    case GAME_MODE_SCENE_LEVEL_SELECT:
        game_mode_scene_instance = new TLevelSelect();
        break;
    case GAME_MODE_SCENE_DIALING_SELECT:
        game_mode_scene_instance = new TAdDialingSelectGC();
        break;
    case GAME_MODE_SCENE_NONE:
        break;
    }
}

void TAdMultiChgGameModeGC::open_title_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_TITLE;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_story_select_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_STORY_SELECT;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_select_game_mode_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_SELECT_GAME_MODE;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_single_ply_chr_select_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_SINGLE_PLY_CHR_SELECT;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_multi_ply_chr_select_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_MULTI_PLY_CHR_SELECT;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_time_set_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_TIME_SET;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_multi_save_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_MULTI_SAVE;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_multi_confirm_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_MULTI_CONFIRM;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_multi_chg_game_mode_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_MULTI_CHG_GAME_MODE;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_multi_sel_game_mode_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_MULTI_SEL_GAME_MODE;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_multi_sel_game_mode_change_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_MULTI_SEL_GAME_MODE_CHANGE;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_multi_ply_chr_save_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_MULTI_PLY_CHR_SAVE;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_enter_serial_access_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_ENTER_SERIAL_ACCESS;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_enter_password_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_ENTER_PASSWORD;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_lic_agreement_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_LIC_AGREEMENT;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_sn_ak_pass_confirm_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_SN_AK_PASS_CONFIRM;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_ex_net_confirm_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_EX_NET_CONFIRM;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_trial_agreement_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_TRIAL_AGREEMENT;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_multi_ply_chr_change_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_MULTI_PLY_CHR_CHANGE;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_enter_ppp_pass_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_ENTER_PPP_PASS;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_pso_pass_save_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_PSO_PASS_SAVE;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::apply_bgm_col_ctrl(const char *name) {
    if (strcmp((const char *)get_current_slot_entry(), name) != 0) {
        play_area_music((char *)name);
    }
}

void TAdMultiChgGameModeGC::open_level_select_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_LEVEL_SELECT;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::open_dialing_select_scene() {
    TAdMultiChgGameModeGC::sync_mode_state();
    multi_chg_game_mode_state = GAME_MODE_SCENE_DIALING_SELECT;
    game_mode_scene_change_state = GAME_MODE_SCENE_CHANGE_DESTROY_CURRENT;
}

void TAdMultiChgGameModeGC::set_default_camera() {
    Vec a = { 0.0f, 0.0f, 0.0f };
    Vec b = { 0.0f, 0.0f, -100.0f };
    activate_camera_mode(CAMERA_MODE_FIXED);
    set_active_camera_pose(&a, &b);
}

s32 TAdMultiChgGameModeGC::is_input_phase_active() {
    s32 r = 0;
    switch (get_main_phase()) {
    case MAIN_PHASE_RESET:
    case MAIN_PHASE_LOGO:
    case MAIN_PHASE_OPENING_MOVIE:
    case MAIN_PHASE_EPISODE2_ENDING:
    case MAIN_PHASE_ENTER_PASSWORD:
    case MAIN_PHASE_EPISODE1_SECRET_ENDING:
        break;
    case MAIN_PHASE_TITLE:
    case MAIN_PHASE_DIALING_SELECT:
    case MAIN_PHASE_STORY_SELECT:
    case MAIN_PHASE_MULTI_SAVE:
    case MAIN_PHASE_TIME_SET:
    case MAIN_PHASE_TRIAL_AGREEMENT:
    case MAIN_PHASE_LEVEL_SELECT:
        switch (multi_chg_game_mode_state) {
        case GAME_MODE_SCENE_MULTI_PLY_CHR_SELECT:
        case GAME_MODE_SCENE_MULTI_PLY_CHR_SAVE:
        case GAME_MODE_SCENE_MULTI_PLY_CHR_CHANGE:
            r = 1;
            break;
        default:
            r = 0;
            break;
        }
        break;
    case MAIN_PHASE_CHAR_CREATE:
        r = 1;
        break;
    }
    return r;
}
