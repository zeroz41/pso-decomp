#include "pso/system/SoundEffect.h"
#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/ui/frontend/TAdRayGC.h"
#include "pso/ui/frontend/TAdGuideTxtGC.h"
#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "pso/ui/frontend/TAdSelectGameModeGC.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/frontend/TAdDrawLineCtrl.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/TAdChrSelPlyPlateGC.h"
#include "pso/ui/frontend/TAdPlyChrSelPlateGC.h"
#include "pso/ui/frontend/TAdChrMoveEffectGC.h"
#include "pso/ui/charcreate/TObjCMHairMenu.h"

#include "types.h"
#include "pso/ui/frontend/TAdSelectTxtGC.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/ui/window/TWindowActionPalette.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/task/TObject.h"
#include "pso/system/scene/OfflineGameScene.h"
#include "pso/player/PlayerCharacterRecord.h"
#include "pso/system/TextGroup.h"

const char *TAdSelectGameModeGC::name = "TAdSelectGameModeGC";
const SelectGameModeTextLayouts select_game_mode_text_layout = { { { -1, 208.0f, 197.0f }, { -1, 178.0f, 249.0f } } };
const NJS_POINT2 select_game_mode_button_size = { 302.0f, 28.0f };
const SelectGameModeButtonRects select_game_mode_button_rect = { { { 185.0f, 198.0f }, { 155.0f, 250.0f } } };

s32 TAdSelectGameModeGC::cached_mode_value;

TAdSelectGameModeGC::TAdSelectGameModeGC(TObject *parent) : TObject(parent) {
    m_name = TAdSelectGameModeGC::name;
    TAdSelectGameModeGC::cached_mode_value = 0;
    cursor = 0;
    guide = 0;
    new TAdBackGC(this);
    new TAdBackTxtGC(this);
    new TAdRayGC(this);
    new TAdTitleGC(this, 4);
    new TAdTitleTexGC(this);
    {
        SelectGameModeTextLayouts txt = select_game_mode_text_layout;
        new TAdSelectTxtGC(this, &txt.t[0], 6);
        new TAdSelectTxtGC(this, &txt.t[1], 7);
    }
    {
        NJS_POINT2 a = select_game_mode_button_size;
        SelectGameModeButtonRects b = select_game_mode_button_rect;
        cursor = new TAdSelectCurGC(this, reinterpret_cast<const NJS_POINT2 *>(&b), &a);
        cursor->append_entry(&b.x[0]);
        cursor->append_entry(&b.x[1]);
    }
    guide = new TAdGuideTxtGC(this);
    guide->set_line(0, reinterpret_cast<const char *>(
                           get_localized_text_entry(TEXT_GROUP_GAME_MODE_SELECT, TEXT_GAME_MODE_SELECT_TITLE)));
    guide->set_line(1, reinterpret_cast<const char *>(
                           get_localized_text_entry(TEXT_GROUP_GAME_MODE_SELECT, TEXT_GAME_MODE_SELECT_FIRST_GUIDE)));
    create_draw_line_ctrl(this, 10, 0.0f);
}

TAdSelectGameModeGC::~TAdSelectGameModeGC() {}

void TAdSelectGameModeGC::run_task() {
    s32 mode_data;
    TAdMultiChgGameModeGC::set_default_camera();
    if ((s32)TAdSelectGameModeGC::cached_mode_value != cursor->selection_index()) {
        guide->set_line(
            1, reinterpret_cast<const char *>(get_localized_text_entry(
                   TEXT_GROUP_GAME_MODE_SELECT, cursor->selection_index() + TEXT_GAME_MODE_SELECT_FIRST_GUIDE)));
    }
    TAdSelectGameModeGC::cached_mode_value = cursor->selection_index();
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        TAdMultiChgGameModeGC::open_time_set_scene();
        return;
    }
    if (cursor->confirmation_result() == 1) {
        mode_data = TAdSelectGameModeGC::get_mode_data();
        switch (mode_data) {
        case 0:
            TAdMultiChgGameModeGC::open_single_ply_chr_select_scene();
            return;
        case 1:
            TAdMultiChgGameModeGC::open_multi_ply_chr_select_scene();
            break;
        }
    }
}

void TAdSelectGameModeGC::setup_views(void) {
    s32 mode_data;
    if (get_main_phase() == MAIN_PHASE_OFFLINE_GAME) {
        mode_data = TAdSelectGameModeGC::get_mode_data();
        switch (mode_data) {
        case 0:
            TAdSelectGameModeGC::enable_camera();
            return;
        case 1:
            set_split_screen_views(TAdMultiPlyChrSelectGC::count_selected_slots());
            return;
        }
    } else {
        TAdSelectGameModeGC::enable_camera();
    }
}

void TAdSelectGameModeGC::call_enable_camera(void *p) {
    TAdSelectGameModeGC::enable_camera();
}

void TAdSelectGameModeGC::render() {}

int on_local_player_created(void *p) {
    return sync_char_select_state();
}
