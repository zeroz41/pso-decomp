#pragma defer_codegen off
#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/map/Episode.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/ui/frontend/TAdRayGC.h"
#include "pso/ui/frontend/TAdGuideTxtGC.h"
#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "types.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/quest/challenge/TChallenge4P.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/ui/frontend/TAdMultiSelGameModeGC.h"
#include "pso/ui/frontend/TAdDrawLineCtrl.h"
#include "pso/enemy/dolmolm/TObjEneDolmOlm.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/frontend/TAdStorySelectGC.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/TAdSelectTxtGC.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/Difficulty.h"
#include "pso/system/TextGroup.h"
#include "pso/system/ControllerInputState.h"

s32 multi_sel_rule;

void apply_multi_sel_rule(void) {
    if (is_split_screen()) {
        switch (multi_sel_rule) {
        case MULTI_SEL_RULE_BATTLE:
            TLobby::set_player_count(1);
            break;
        case MULTI_SEL_RULE_CHALLENGE:
            enable_split_screen_challenge_mode();
            break;
        case MULTI_SEL_RULE_NORMAL:
            break;
        }
    }
}

#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/player/TPlyCharData.h"
#include "pso/ui/frontend/TAdChrSelPlyPlateGC.h"
#include "pso/map/FloorMapSelection.h"

typedef void (TAdMultiSelGameModeGC::*StateAction)();

s32 multi_sel_episode;

static const TAdSelectTxtLayout multi_sel_text_layouts[7] = {
    { -1, 133.0f, 145.0f }, { -1, 111.0f, 197.0f }, { -1, 89.0f, 250.0f },  { -1, 148.0f, 301.0f },
    { -1, 340.0f, 145.0f }, { -1, 310.0f, 197.0f }, { -1, 280.0f, 250.0f },
};
const char *TAdMultiSelGameModeGC::name = "TAdMultiSelGameModeGC";
extern Point3 multi_sel_game_mode_position;
extern Int3 multi_sel_game_mode_entry_ids;
extern Int3 multi_sel_game_mode_arr3;

void TAdMultiSelGameModeGC::render() {}

s32 TAdMultiSelGameModeGC::is_mode_entry_enabled(s32 menu, u32 idx) {
    switch (menu) {
    case MULTI_SEL_MENU_DIFFICULTY:
        return idx < (u32)(get_max_difficulty_for_party_level() + 1) ? 1 : 0;
    case MULTI_SEL_MENU_RULE:
        return 1;
    case MULTI_SEL_MENU_EPISODE:
        if (multi_sel_rule == MULTI_SEL_RULE_BATTLE) {
            return idx == 0 ? 1 : 0;
        }
        return 1;
    default:
        return 0;
    }
}

TWindowMenu *TAdMultiSelGameModeGC::build_mode_menu(s32 menu) {
    Point3 pos = multi_sel_game_mode_position;
    u32 counts[3];
    u32 n;
    TWindowMenu *r;
    u32 i;
    counts[0] = 4;
    counts[1] = 3;
    counts[2] = 2;
    {
        Int3 a = multi_sel_game_mode_entry_ids;
        Int3 b = multi_sel_game_mode_arr3;
        n = counts[menu];
        r = create_window_menu_default(&pos.p[menu], n);
        for (i = 0; i < n; i++) {
            if (is_mode_entry_enabled(menu, i)) {
                r->add_text_entry(get_localized_text_entry(TEXT_GROUP_MULTI_GAME_MODE_SELECT, i + b.v[menu]), 6,
                                  i + a.v[menu]);
            } else {
                add_gray_text_entry(
                    r, (const char *)(get_localized_text_entry(TEXT_GROUP_MULTI_GAME_MODE_SELECT, i + b.v[menu])), 6,
                    i + a.v[menu]);
            }
            r->update_layout_height(206.0f);
            r->set_selected_index(a.v[menu]);
            r->align_menu_entry_positions();
        }
        return r;
    }
}

void TAdMultiSelGameModeGC::exit_keyboard_mode() {
    TObjEneDolmOlm::reset_count();
    request_main_phase(MAIN_PHASE_OFFLINE_GAME);
}

void TAdMultiSelGameModeGC::update_transition_state() {
    switch (mode) {
    case MULTI_SEL_MODE_FROM_CONFIRM:
        TAdMultiChgGameModeGC::open_multi_confirm_scene();
        return;
    case MULTI_SEL_MODE_FROM_CHANGE_MENU:
        TAdMultiChgGameModeGC::open_multi_chg_game_mode_scene();
        return;
    }
}

void TAdMultiSelGameModeGC::run_state_2() {
    switch (cursor->selection_index()) {
    case MULTI_SEL_MENU_DIFFICULTY:
        if (menu->is_cancelled()) {
            cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            state = MULTI_SEL_STATE_CURSOR;
        } else if (menu->is_decided()) {
            game_difficulty_selection = menu->get_selected_value();
            difficulty_text->reset_slots((TAdSelectTxtLayout *)&multi_sel_text_layouts[4], game_difficulty_selection);
            cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            state = MULTI_SEL_STATE_CURSOR;
        }
        break;
    case MULTI_SEL_MENU_RULE:
        if (menu->is_cancelled()) {
            cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            state = MULTI_SEL_STATE_CURSOR;
        } else if (menu->is_decided()) {
            switch (menu->get_selected_value()) {
            case 0:
                multi_sel_rule = MULTI_SEL_RULE_NORMAL;
                break;
            case 1:
                multi_sel_rule = MULTI_SEL_RULE_BATTLE;
                break;
            case 2:
                multi_sel_rule = MULTI_SEL_RULE_CHALLENGE;
                break;
            }
            rule_text->reset_slots((TAdSelectTxtLayout *)&multi_sel_text_layouts[5], multi_sel_rule + 9);
            if (multi_sel_rule == MULTI_SEL_RULE_BATTLE && multi_sel_episode == EPISODE_2) {
                multi_sel_episode = EPISODE_1;
                select_episode(EPISODE_1);
                episode_text->reset_slots((TAdSelectTxtLayout *)&multi_sel_text_layouts[6], multi_sel_episode + 4);
            }
            if (multi_sel_rule == MULTI_SEL_RULE_CHALLENGE && game_difficulty_selection != DIFFICULTY_NORMAL) {
                game_difficulty_selection = DIFFICULTY_NORMAL;
                difficulty_text->reset_slots((TAdSelectTxtLayout *)&multi_sel_text_layouts[4], 0);
            }
            cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            state = MULTI_SEL_STATE_CURSOR;
        }
        break;
    case MULTI_SEL_MENU_EPISODE:
        if (menu->is_cancelled()) {
            cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            state = MULTI_SEL_STATE_CURSOR;
        } else if (menu->is_decided()) {
            switch (menu->get_selected_value()) {
            case 0:
                multi_sel_episode = EPISODE_1;
                select_episode(EPISODE_1);
                break;
            case 1:
                multi_sel_episode = EPISODE_2;
                select_episode(EPISODE_2);
                break;
            }
            episode_text->reset_slots((TAdSelectTxtLayout *)&multi_sel_text_layouts[6], multi_sel_episode + 4);
            cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            state = MULTI_SEL_STATE_CURSOR;
        }
        break;
    case MULTI_SEL_MENU_START:
        break;
    }
}

void TAdMultiSelGameModeGC::run_state_1() {
    selection = cursor->selection_index();
    if (prev_selection != selection) {
        guide->set_line(
            0, reinterpret_cast<const char *>(get_localized_text_entry(TEXT_GROUP_MULTI_GAME_MODE_SELECT, selection)));
    }
    if (menu != NULL) {
        menu->queue_destruction();
        menu = NULL;
    }
    if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
        state = MULTI_SEL_STATE_LEAVE;
    } else if (cursor->confirmation_result() == 1) {
        switch (cursor->selection_index()) {
        case MULTI_SEL_MENU_DIFFICULTY:
        case MULTI_SEL_MENU_RULE:
        case MULTI_SEL_MENU_EPISODE:
            menu = build_mode_menu(cursor->selection_index());
            state = MULTI_SEL_STATE_MENU;
            break;
        case MULTI_SEL_MENU_START:
            state = MULTI_SEL_STATE_START;
            break;
        }
    }
    prev_selection = selection;
}

void TAdMultiSelGameModeGC::run_state_0() {
    state = MULTI_SEL_STATE_CURSOR;
}

void TAdMultiSelGameModeGC::run_task() {
    TAdMultiChgGameModeGC::set_default_camera();
    static StateAction tbl[5] = {
        &TAdMultiSelGameModeGC::run_state_0,        &TAdMultiSelGameModeGC::run_state_1,
        &TAdMultiSelGameModeGC::run_state_2,        &TAdMultiSelGameModeGC::update_transition_state,
        &TAdMultiSelGameModeGC::exit_keyboard_mode,
    };
    (this->*tbl[state])();
}

s32 TAdMultiSelGameModeGC::get_max_difficulty_for_party_level() {
    s32 m;
    s32 i;
    if (multi_sel_rule == MULTI_SEL_RULE_CHALLENGE) {
        return DIFFICULTY_NORMAL;
    }
    m = max_difficulty_level_stub();
    for (i = 0; i < 4; i++) {
        if (is_multiplayer_character_slot_selected(i)) {
            s32 t = TAdSinglePlyChrSelectGC::get_char_table_entry(i)->m_stats.level + 1;
            if ((u32)t < (u32)m) {
                m = t;
            }
        }
    }
    if (m < 20) {
        return DIFFICULTY_NORMAL;
    }
    if (m < 40) {
        return DIFFICULTY_HARD;
    }
    return (m < 80 ? -1 : 0) + DIFFICULTY_ULTIMATE; // DIFFICULTY_VERY_HARD below 80
}

TAdMultiSelGameModeGC::~TAdMultiSelGameModeGC() {}

#pragma pool_data off

TAdMultiSelGameModeGC::TAdMultiSelGameModeGC(TObject *parent, TAdMultiSelGameModeGC_mode mode) : TObject(parent) {
    m_name = TAdMultiSelGameModeGC::name;
    state = MULTI_SEL_STATE_INIT;
    selection = MULTI_SEL_MENU_START;
    this->mode = mode;
    prev_selection = -1;
    guide = 0;
    cursor = 0;
    difficulty_text = 0;
    rule_text = 0;
    episode_text = 0;
    menu = 0;
    multi_sel_episode = get_episode();
    if (multi_sel_rule == MULTI_SEL_RULE_BATTLE) {
        multi_sel_episode = EPISODE_1;
    }
    switch (multi_sel_episode) {
    case EPISODE_1:
        select_episode(EPISODE_1);
        break;
    case EPISODE_2:
        select_episode(EPISODE_2);
        break;
    }
    new TAdBackGC(this);
    new TAdBackTxtGC(this);
    new TAdRayGC(this);
    new TAdTitleGC(this, 14);
    new TAdTitleTexGC(this);
    new TAdSelectTxtGC(this, (TAdSelectTxtLayout *)&multi_sel_text_layouts[0], 16);
    new TAdSelectTxtGC(this, (TAdSelectTxtLayout *)&multi_sel_text_layouts[1], 17);
    new TAdSelectTxtGC(this, (TAdSelectTxtLayout *)&multi_sel_text_layouts[2], 8);
    new TAdSelectTxtGC(this, (TAdSelectTxtLayout *)&multi_sel_text_layouts[3], 15);
    {
        s32 max = get_max_difficulty_for_party_level();
        game_difficulty_selection = (game_difficulty_selection <= max) ? game_difficulty_selection : 0;
    }
    if (multi_sel_rule == MULTI_SEL_RULE_CHALLENGE) {
        game_difficulty_selection = DIFFICULTY_NORMAL;
    }
    difficulty_text =
        new TAdSelectTxtGC(this, (TAdSelectTxtLayout *)&multi_sel_text_layouts[4], game_difficulty_selection);
    rule_text = new TAdSelectTxtGC(this, (TAdSelectTxtLayout *)&multi_sel_text_layouts[5], multi_sel_rule + 9);
    episode_text = new TAdSelectTxtGC(this, (TAdSelectTxtLayout *)&multi_sel_text_layouts[6], multi_sel_episode + 4);
    {
        Float2 cur = { { 442.0f, 28.0f } };
        Float8 pos = { { 144.0f, 146.0f, 114.0f, 198.0f, 84.0f, 250.0f, 54.0f, 302.0f } };
        cursor = new TAdSelectCurGC(this, reinterpret_cast<const NJS_POINT2 *>(&pos),
                                    reinterpret_cast<const NJS_POINT2 *>(&cur));
        cursor->append_entry(&pos.v[0]);
        cursor->append_entry(&pos.v[2]);
        cursor->append_entry(&pos.v[4]);
        cursor->append_entry(&pos.v[6]);
    }
    cursor->set_selection_index(selection);
    guide = new TAdGuideTxtGC(this);
    create_draw_line_ctrl(this, 16, 0.0f);
}

#pragma pool_data reset

__declspec(section ".rodata") Point3 multi_sel_game_mode_position = { 364.0f, 145.0f, 340.0f, 197.0f, 318.0f, 250.0f };
__declspec(section ".rodata") Int3 multi_sel_game_mode_entry_ids = { 0 };
__declspec(section ".rodata") Int3 multi_sel_game_mode_arr3 = { 0x4, 0x8, 0xB };
