#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/ui/frontend/TAdRayGC.h"
#include "pso/ui/frontend/TAdGuideTxtGC.h"
#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "pso/ui/frontend/TAdSelectTxtGC.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/frontend/TAdDrawLineCtrl.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"

#include "types.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/TAdChrSelPlyPlateGC.h"
#include "pso/system/TextGroup.h"

s32 multi_chr_select_state;
const char *TAdMultiChgGameModeGC::class_name = "TAdMultiChgGameModeGC";

static const MultiChgGameModeTextLayouts multi_chg_game_mode_text_layout = {
    { { -1, 223.0f, 169.0f }, { -1, 193.0f, 221.0f }, { -1, 163.0f, 273.0f } }
};
static const NJS_POINT2 multi_chg_game_mode_cursor_size = { 302.0f, 28.0f };
static const MultiChgGameModePositions multi_chg_game_mode_position_table = {
    { { 200.0f, 170.0f }, { 170.0f, 222.0f }, { 140.0f, 274.0f } }
};

TAdMultiChgGameModeGC::TAdMultiChgGameModeGC(TObject *parent) : TObject(parent) {
    m_name = TAdMultiChgGameModeGC::class_name;
    pad_1C = 0;
    selection = MULTI_CHG_MENU_END_GAME;
    prev_selection = -1;
    guide_text = 0;
    select_cursor = 0;
    new TAdBackGC(this);
    new TAdBackTxtGC(this);
    new TAdRayGC(this);
    new TAdTitleGC(this, 15);
    {
        MultiChgGameModeTextLayouts txt = multi_chg_game_mode_text_layout;
        new TAdSelectTxtGC(this, &txt.v[0], 12);
        new TAdSelectTxtGC(this, &txt.v[1], 13);
        new TAdSelectTxtGC(this, &txt.v[2], 14);
        new TAdTitleTexGC(this);
        {
            NJS_POINT2 cur = multi_chg_game_mode_cursor_size;
            MultiChgGameModePositions pos = multi_chg_game_mode_position_table;
            select_cursor = new TAdSelectCurGC(this, &pos.v[0], &cur);
            select_cursor->append_entry(&pos.v[0]);
            select_cursor->append_entry(&pos.v[1]);
            select_cursor->append_entry(&pos.v[2]);
        }
    }
    select_cursor->set_selection_index(selection);
    guide_text = new TAdGuideTxtGC(this);
    create_draw_line_ctrl(this, 15, 0.0f);
}

TAdMultiChgGameModeGC::~TAdMultiChgGameModeGC() {}

void TAdMultiChgGameModeGC::run_task() {
    set_default_camera();
    selection = select_cursor->selection_index();
    if (prev_selection != selection) {
        guide_text->set_line(
            0, reinterpret_cast<const char *>(get_localized_text_entry(TEXT_GROUP_MULTI_GAME_MODE_CHANGE, selection)));
    }
    if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
        open_time_set_scene();
    } else if (select_cursor->confirmation_result() == 1) {
        switch (select_cursor->selection_index()) {
        case MULTI_CHG_MENU_GAME_SET_UP:
            open_multi_sel_game_mode_change_scene();
            break;
        case MULTI_CHG_MENU_CHARACTER_SELECT:
            TAdMultiPlyChrSelectGC::reset_slot_selections();
            multi_chr_select_state = 1;
            open_multi_ply_chr_change_scene();
            break;
        case MULTI_CHG_MENU_END_GAME:
            if (check_players_ready(this)) {
                open_multi_ply_chr_save_scene();
            } else {
                open_time_set_scene();
            }
            break;
        }
    }
    prev_selection = selection;
}

s32 TAdMultiChgGameModeGC::check_players_ready(void *_w0) {
    u32 slot;

    for (slot = 0U; slot < 4U; slot++) {
        if (is_multiplayer_character_slot_selected(slot) &&
            (TAdMultiPlyChrSelectGC::get_multiplayer_character_slot(slot) > 3)) {
            return 1;
        }
    }
    return 0;
}

void TAdMultiChgGameModeGC::render() {}

void TAdMultiChgGameModeGC::load_scene_resources() {}

void TAdMultiChgGameModeGC::free_scene_resources() {}
