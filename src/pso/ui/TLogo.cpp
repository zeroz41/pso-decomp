#include "pso/object/base/TObjMotion.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/frontend/TAdSoniclogo.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/TLogo.h"
#include "pso/network/NetworkSettings.h"
#include "pso/system/main_loop.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/network/TLobby.h"

#include "types.h"
#include "pso/ui/frontend/TAdADXlogo.h"
#include "pso/ui/frontend/TAdTrialModemChkGC.h"
#include "pso/ui/frontend/TAdVIConfigGC.h"
#include "pso/ui/frontend/TAdSEGAlogo.h"

#include "pso/system/task/TMainTask.h"

#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/map/area/AreaScene.h"
#include <ginja/gjSystem.h>
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/AsyncFileRead.h"
#include "pso/audio/SoundRequests.h"
#include "pso/audio/MusicControl.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/map/FloorResourceCallbacks.h"

const char *logo_class_name = "TLogo";

// Load and release hooks run by run_load_callback_table / call_funcs_reverse.
FloorResourceCallbacks logo_load_callback_table[9] = {
    { TCameraCtrl::reset_view_state, TCameraCtrl::reset },
    { TCameraCtrl::init_default_view, TCameraCtrl::reset_default_view },
    { update_keyboard_menu, free_keyboard_soft_resources },
    { register_texture_f256_ad_pic_2, free_global },
    { register_texture_f256_backtext, free_texture_f256_backtext },
    { register_texture_logo_e, free_held_object },
    { load_sonic_logo_texture, free_sonic_logo_texture },
    { TWindowCtrlMain::reset_windows, TWindowCtrlMain::free_all_windows },
    { load_adx_logo_texture, free_adx_logo_texture },
};

int is_logo_clear_flag_set(void) {
    return logo_clear_flag;
}

s32 TAdVIConfigGC::is_answered() {
    return answered;
}

int is_sega_logo_done(TAdSEGAlogo *logo) {
    return sega_logo_done_flag;
}

int is_logo_exit_requested(TAdSoniclogo *logo) {
    return TLogo::exit_requested_flag;
}

int is_adx_logo_done(TAdADXlogo *logo) {
    return TAdADXlogo::done;
}

void TLogo::init_logo_scene() {
    s32 i;

    set_copy_clear_color_argb(0, 0, 0);
    reset_controller_input_state();
    for (i = 0; i < 128; i++) {
    }
    init_menu_scene_lights(&default_scene_light_config, 4);
    new TCameraCtrl(tl_camera);
    Vec a = { 0.0f, 0.0f, 0.0f };
    Vec b = { 0.0f, 0.0f, -100.0f };
    TCameraCtrl::select_active_controller(CAMERA_MODE_FIXED);
    set_active_camera_pose(&a, &b);
    set_fallback_main_phase(MAIN_PHASE_LOGO);
    apply_phase_keyboard_mode();
    run_load_callback_table(logo_load_callback_table, sizeof(logo_load_callback_table));
    if (is_area_transfer_pending()) {
        invoke_callback();
        TLobby::clear_callback_and_reset_keyboard();
        reset_keyboard_state();
        return;
    }
    TLobby::clear_callback_and_reset_keyboard();
    create_quad_sprites();
    new TLogo(tl_01);
    new TWindowCtrlMain();
}

void TLogo::run_frame() {
    begin_gx_frame();
    Vec a = { 0.0f, 0.0f, 0.0f };
    Vec b = { 0.0f, 0.0f, -100.0f };
    activate_camera_mode(CAMERA_MODE_FIXED);
    set_active_camera_pose(&a, &b);
    update_controller_input();
    update_keyboard_input_frame();
    main_task.begin_frame();
    main_task.run_task();
    main_task.render();
    main_task.render_screen_overlay();
    process_async_file_reads();
    update_sound_request_slots();
    if (static_cast<s8>(poll_reset_request()) != 0) {
        switch_to_fallback_main_phase();
    }
    if (is_ready() != 0) {
        request_main_phase(MAIN_PHASE_RESET);
    }
    render_tick();
}

void TLogo::exit_logo_scene() {
    main_task.delete_layer_children();
    call_funcs_reverse(logo_load_callback_table, sizeof(logo_load_callback_table));
    render_tick();
}

TLogo::TLogo(TObject *parent) : TObject(parent) {
    m_name = logo_class_name;
    state = LOGO_SEQUENCE_CHECK_VIDEO_MODE;
    vi_config = NULL;
    modem_check = NULL;
    sega_logo = NULL;
    sonic_logo = NULL;
    adx_logo = NULL;
}

TLogo::~TLogo() {}

void TLogo::run_task() {
    switch (state) {
    case LOGO_SEQUENCE_CHECK_VIDEO_MODE:
        if (TLogo::check_progressive_ready() != 0) {
            if (is_logo_clear_flag_set()) {
                vi_config = new TAdVIConfigGC(this);
                state = LOGO_SEQUENCE_VI_CONFIG;
                return;
            }
            sega_logo = new TAdSEGAlogo(this);
            state = LOGO_SEQUENCE_SEGA_LOGO;
            return;
        }
        sega_logo = new TAdSEGAlogo(this);
        state = LOGO_SEQUENCE_SEGA_LOGO;
        return;
    case LOGO_SEQUENCE_VI_CONFIG:
        if ((vi_config != NULL) && vi_config->is_answered()) {
            sega_logo = new TAdSEGAlogo(this);
            state = LOGO_SEQUENCE_SEGA_LOGO;
            return;
        }
        break;
    case LOGO_SEQUENCE_CHECK_MODEM_UNUSED:
        if (has_network_adapter(NETWORK_ADAPTER_MODE_MODEM) == 0) {
            modem_check = new TAdTrialModemChkGC(this);
            state = LOGO_SEQUENCE_TRIAL_MODEM_CHECK;
            return;
        }
        sega_logo = new TAdSEGAlogo(this);
        state = LOGO_SEQUENCE_SEGA_LOGO;
        return;
    case LOGO_SEQUENCE_SEGA_LOGO:
        if (is_sega_logo_done(sega_logo)) {
            sega_logo->queue_destruction();
            sega_logo = NULL;
            sonic_logo = new TAdSoniclogo(this);
            state = LOGO_SEQUENCE_SONIC_LOGO;
            return;
        }
        break;
    case LOGO_SEQUENCE_SONIC_LOGO:
        if (is_logo_exit_requested(sonic_logo)) {
            sonic_logo->queue_destruction();
            sonic_logo = NULL;
            adx_logo = new TAdADXlogo(this);
            state = LOGO_SEQUENCE_ADX_LOGO;
            return;
        }
        break;
    case LOGO_SEQUENCE_ADX_LOGO:
        if (is_adx_logo_done(adx_logo)) {
            adx_logo->queue_destruction();
            adx_logo = NULL;
            state = LOGO_SEQUENCE_EXIT;
            return;
        }
        break;
    case LOGO_SEQUENCE_EXIT:
        request_main_phase(MAIN_PHASE_TRIAL_AGREEMENT);
        break;
    }
}

void TLogo::render() {}

s32 CursorAction::get() {
    return kind;
}

s32 TObjCollidable::get_cursor_action() {
    return cursor_action.get();
}
