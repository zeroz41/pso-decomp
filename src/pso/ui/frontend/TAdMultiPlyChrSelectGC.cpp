#include "pso/system/SoundEffect.h"
#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/ui/frontend/TAdFadeGC.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdPlyPltAnimCtrlGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/frontend/CharacterSelectionRequest.h"
#include "pso/ui/frontend/TAdGuideTxtGC.h"
#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "types.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/quest/TQuestThread.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdChrMoveEffectGC.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/frontend/OpeningMovie.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/frontend/TAdChrSelPlyPlateGC.h"
#include "pso/ui/frontend/TAdPlyChrSelPlateGC.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/ControllerInputState.h"
#include <stdio.h>
#include "pso/ui/frontend/TAdGameStartGC.h"
#include <string.h>
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/TAdChrSelBSlotGC.h"
#include "pso/ui/frontend/TAdChrSelPlayerGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

s32 TAdSinglePlyChrSelectGC::check_slot_flags(s32 slot, u32 mask) {
    u32 flags;
    if (secondary_card_character_save_buffer != 0) {
        if (slot >= 7) {
            return (u8)(0);
        }
        flags = *(u32 *)((u8 *)secondary_card_character_save_buffer + slot * 0x2798 + 0x420);
        return (u8)((flags & mask) != 0);
    }
    return (u8)(0);
}

s32 TAdGameStartGC::is_active() {
    return m_active;
}

int TAdMultiPlyChrSelectGC::get_chr_select_state() {
    return multi_chr_select_state;
}

void TAdSelectCurGC::lock_navigation() {
    navigation_locked = 1;
}

game_mode_scene_id TAdMultiPlyChrSelectGC::get_previous_scene() {
    return chg_game_mode_state_synced;
}

TAdChrMoveEffectGC *TAdMultiPlyChrSelectGC::get_global_state() {
    return chr_move_effect_instance;
}

s32 TAdChrSelBSlotGC::is_state_closing() {
    switch (state) {
    case CHR_SEL_B_SLOT_STATE_FORMAT_PROMPT:
    case CHR_SEL_B_SLOT_STATE_FORMAT_CONFIRM:
    case CHR_SEL_B_SLOT_STATE_FORMATTING:
    case CHR_SEL_B_SLOT_STATE_FORMATTED:
    case CHR_SEL_B_SLOT_STATE_FORMAT_FAILED:
        return 1;
    }
    return 0;
}

TAdChrSelBSlotGC_state TAdChrSelBSlotGC::get_state() {
    return state;
}

void TAdChrSelBSlotGC::set_state(TAdChrSelBSlotGC_state value) {
    state = value;
}

s32 TAdChrSelPlyPlateGC::is_confirm_pressed() {
    return confirm_pressed;
}

void TAdChrSelPlyPlateGC::capture_card_index() {
    captured_card_index = get_active_card_slot();
}

void TAdChrSelPlyPlateGC::restore_selection() {
    TAdMultiPlyChrSelectGC::selected_slot = multi_ply_chr_select_active_player;
}

void TAdChrSelPlyPlateGC::set_cursor_fields(s32 field_4f4, s32 field_4f0) {
    unk_4f4 = field_4f4;
    unk_4f0 = field_4f0;
}

void TAdChrSelPlyPlateGC::set_cursor_column(s32 column) {
    cursor_col = column;
}

u8 player_number_text_buffer[128];

static const ChrSelPlateLayout multi_chr_select_plate_layout = { 180.0f, 38.0f, { 0xDD, 0x90, 0x48, 0x00 }, 0 };
static const NJS_POINT2 multi_chr_select_character_slot_positions[4] = {
    { 28.0f, 182.0f },
    { 28.0f, 225.0f },
    { 28.0f, 268.0f },
    { 28.0f, 311.0f },
};
static const NJS_POINT2 multi_play_chr_select_slot_positions[3] = {
    { 234.0f, 182.0f },
    { 234.0f, 225.0f },
    { 234.0f, 268.0f },
};
static const NJS_POINT2 multi_chr_select_item_rect_table[4] = {
    { 434.0f, 182.0f },
    { 434.0f, 225.0f },
    { 434.0f, 268.0f },
    { 434.0f, 311.0f },
};
static const NJS_POINT2 multi_chr_select_cursor_size = { 180.0f, 38.0f };
s32 multi_chr_select_slot_chosen;
u32 multi_chr_select_serial_access_state;
TAdMultiPlyChrSelectGC *TAdMultiPlyChrSelectGC::instance;

const char *TAdMultiPlyChrSelectGC::name = "TAdMultiPlyChrSelectGC";

void TAdChrSelPlyPlateGC::set_select_mode(int mode) {
    TAdMultiPlyChrSelectGC::select_mode = mode;
}

s32 TAdChrSelPlyPlateGC::get_selection() {
    return selection;
}

TAdChrSelPlyPlateGC *TAdMultiPlyChrSelectGC::get_card_instance() {
    return ad_chr_sel_ply_plate_instance;
}

s32 TAdChrSelPlyPlateGC::get_card_index(s32) {
    return captured_card_index;
}

void TAdChrSelPlyPlateGC::set_active_card_slot(s32 slot) {
    sel[multi_ply_chr_select_active_player][cursor_col] = slot;
}

void TAdChrSelPlyPlateGC::set_selection(s32 value) {
    selection = value;
}

s32 TAdChrSelPlyPlateGC::get_cursor() {
    return cursor_col;
}

void TAdChrSelPlyPlateGC::set_state_ready() {
    ready = 1;
}

s32 TAdChrSelPlyPlateGC::get_active_card_slot() {
    return sel[multi_ply_chr_select_active_player][cursor_col];
}

int TAdChrSelPlyPlateGC::get_instance() {
    return TAdMultiPlyChrSelectGC::selected_slot;
}

TAdMultiPlyChrSelectGC *TAdMultiPlyChrSelectGC::get_or_create(TObject *parent, TAdMultiPlyChrSelectGC_mode mode) {
    if (TAdMultiPlyChrSelectGC::instance != NULL) {
        return TAdMultiPlyChrSelectGC::instance;
    }
    TAdMultiPlyChrSelectGC *scene = new TAdMultiPlyChrSelectGC(parent, mode);
    TAdMultiPlyChrSelectGC::instance = scene;
    return scene;
}

TAdMultiPlyChrSelectGC::TAdMultiPlyChrSelectGC(TObject *parent, TAdMultiPlyChrSelectGC_mode mode) : TObject(parent) {
    m_name = TAdMultiPlyChrSelectGC::name;
    this->initialize_selection_state(mode);
    this->create_widgets();
    this->handle_event(TAdMultiPlyChrSelectGC::get_previous_scene());
}

TAdMultiPlyChrSelectGC::~TAdMultiPlyChrSelectGC() {
    TAdChrMoveEffectGC *move_effect = TAdMultiPlyChrSelectGC::get_global_state();
    if (move_effect != NULL) {
        move_effect->queue_destruction();
    }
    if (player_plate != NULL) {
        player_plate->queue_destruction();
        player_plate = NULL;
    }
    if (game_start != NULL) {
        game_start->queue_destruction();
        game_start = NULL;
    }
    if (confirm_window != NULL) {
        confirm_window->queue_destruction();
        confirm_window = NULL;
    }
    if (yes_no_prompt != NULL) {
        yes_no_prompt->queue_destruction();
        yes_no_prompt = NULL;
    }
    if (create_character_prompt != NULL) {
        create_character_prompt->queue_destruction();
        create_character_prompt = NULL;
    }
    if (yes_no_dialog != NULL) {
        yes_no_dialog->queue_destruction();
        yes_no_dialog = NULL;
    }
    if (delete_prompt != NULL) {
        delete_prompt->queue_destruction();
        delete_prompt = NULL;
    }
    if (choice_menu != NULL) {
        choice_menu->queue_destruction();
        choice_menu = NULL;
    }
    if (moving_notice != NULL) {
        moving_notice->queue_destruction();
        moving_notice = NULL;
    }
    if (full_notice != NULL) {
        full_notice->queue_destruction();
        full_notice = NULL;
    }
    if (TAdMultiPlyChrSelectGC::instance != NULL) {
        TAdMultiPlyChrSelectGC::instance = NULL;
    }
}

#pragma push
#pragma optimization_level 2
#pragma opt_propagation off
#pragma dont_inline on

void TAdMultiPlyChrSelectGC::initialize_selection_state(TAdMultiPlyChrSelectGC_mode mode) {
    s32 v;
    this->state_frames = 0;
    this->last_card_slot = -1;
    this->last_cursor = -1;
    this->guide_state = MULTI_PLY_CHR_GUIDE_READY;
    this->swap_slot = 0;
    this->swap_search = 0;
    v = TAdMultiPlyChrSelectGC::get_clamped_cursor();
    this->cursor = v;
    exit_action = MULTI_PLY_CHR_SELECT_EXIT_NONE;
    v = 0;
    this->mode = mode;
    this->fade_task = reinterpret_cast<TAdFadeGC *>(v);
    multi_chr_select_slot_chosen = v;
    this->move_requested = v;
    this->move_finished = 1;
    this->a_slot = reinterpret_cast<TAdChrSelASlotGC *>(v);
    this->player_preview = reinterpret_cast<TAdChrSelPlayerGC *>(v);
    player_plate = reinterpret_cast<TAdChrSelPlyPlateGC *>(v);
    this->game_start = reinterpret_cast<TAdGameStartGC *>(v);
    this->select_cursor = reinterpret_cast<TAdSelectCurGC *>(v);
    this->choice_menu = reinterpret_cast<TWindowMenu *>(v);
    this->moving_notice = reinterpret_cast<TWindowMenu *>(v);
    this->full_notice = reinterpret_cast<TWindowMenu *>(v);
    this->confirm_window = reinterpret_cast<TWindowMessageYesNo *>(v);
    this->yes_no_prompt = reinterpret_cast<TWindowMessageYesNo *>(v);
    this->create_character_prompt = reinterpret_cast<TWindowMessageYesNo *>(v);
    this->yes_no_dialog = reinterpret_cast<TWindowMessageYesNo *>(v);
    this->delete_prompt = reinterpret_cast<TWindowMessageYesNo *>(v);
    this->controllers_ready = v;
    this->show_flag_notice = v;
    this->resumed = v;
    if (this->mode == MULTI_PLY_CHR_SELECT_MODE_SAVE) {
        v = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS;
    }
    this->state = (TAdMultiPlyChrSelectGC_state)v;
}

#pragma pop

void TAdMultiPlyChrSelectGC::handle_event(game_mode_scene_id previous_scene) {
    SlotGridPosition restored_position;
    SlotGridPosition fallback_position;
    s32 last_selected_player;

    switch (previous_scene) {
    case GAME_MODE_SCENE_MULTI_CONFIRM:
        last_selected_player = TAdMultiPlyChrSelectGC::get_last_selected_player();
        TAdMultiPlyChrSelectGC::split_slot_index(last_selected_player, &restored_position.cursor_column,
                                                 &restored_position.card_slot);
        TAdMultiPlyChrSelectGC::init();
        player_plate->set_cursor_column(restored_position.cursor_column);
        player_plate->set_active_card_slot(restored_position.card_slot);
        this->resumed = 1;
        return;
    case GAME_MODE_SCENE_STORY_SELECT:
        if (!TAdSinglePlyChrSelectGC::is_slot_active(TAdMultiPlyChrSelectGC::get_multiplayer_character_slot(
                TAdMultiPlyChrSelectGC::get_last_selected_player()))) {
            last_selected_player = TAdMultiPlyChrSelectGC::get_last_selected_player();
            TAdMultiPlyChrSelectGC::split_slot_index(last_selected_player, &fallback_position.cursor_column,
                                                     &fallback_position.card_slot);
            TAdMultiPlyChrSelectGC::init();
            player_plate->set_cursor_column(fallback_position.cursor_column);
            player_plate->set_active_card_slot(fallback_position.card_slot);
        }
        this->resumed = 1;
        return;
    }
}

#pragma push
#pragma pool_data off

void TAdMultiPlyChrSelectGC::create_widgets() {
    new TAdBackGC(this);
    new TAdBackTxtGC(this);
    switch (this->mode) {
    case MULTI_PLY_CHR_SELECT_MODE_SELECT:
    case MULTI_PLY_CHR_SELECT_MODE_CHANGE:
        new TAdTitleGC(this, 0);
        this->a_slot = get_or_create_slot_window(this, CHR_SEL_A_SLOT_MODE_PLATES_A_AND_B);
        this->player_preview = get_or_create_player(this, CHR_SEL_PLAYER_LAYOUT_ENTRY_CENTER, -1, 0);
        break;
    case MULTI_PLY_CHR_SELECT_MODE_SAVE: {
        new TAdTitleGC(this, 8);
        this->a_slot = get_or_create_slot_window(this, CHR_SEL_A_SLOT_MODE_PLATE_B);
        this->b_slot = TAdChrSelBSlotGC::create(this);
        NJS_POINT2 pos = { 0.0f, 0.0f };
        this->select_cursor = new TAdSelectCurGC(this, &pos, &multi_chr_select_cursor_size);
        this->player_preview = get_or_create_player(this, CHR_SEL_PLAYER_LAYOUT_LOADED_CENTER, -1, 0);
        break;
    }
    }
    guide = new TAdGuideTxtGC(this);
    guide->set_line(0, "");
    guide->set_line(1, "");
    TAdTitleTexGC *tex = new TAdTitleTexGC(this);
    TitleTexPositions positions = { { { 156.0f, 421.0f }, { 299.0f, 421.0f }, { 432.0f, 421.0f } } };
    set_title_tex_positions(tex, &positions.p[0], &positions.p[1], &positions.p[2]);
    game_start = new TAdGameStartGC(tl_clipout);
    NJS_POINT2 v = { multi_chr_select_plate_layout.width, multi_chr_select_plate_layout.height };
    player_plate = TAdChrSelPlyPlateGC::create_singleton(tl_02, (vec2f *)&v);
    TAdMultiPlyChrSelectGC::get_move_effect(tl_clipout);
}

#pragma pop

void TAdMultiPlyChrSelectGC::run_task() {
    TAdMultiChgGameModeGC::set_default_camera();
    this->controllers_ready = 1;
    if (this->mode != MULTI_PLY_CHR_SELECT_MODE_SAVE && !TAdMultiPlyChrSelectGC::is_controller_connected(0)) {
        this->controllers_ready = 0;
        this->guide->set_line(
            0, reinterpret_cast<const char *>(get_localized_text_entry(
                   TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_NO_CONTROLLER_IN_SOCKET_1)));
        this->guide->set_line(1, "");
    } else if (this->mode != MULTI_PLY_CHR_SELECT_MODE_SAVE && TAdMultiPlyChrSelectGC::count_ready() < 2) {
        this->controllers_ready = 0;
        this->guide->set_line(
            0, reinterpret_cast<const char *>(get_localized_text_entry(
                   TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_REQUIRES_2_CONTROLLERS)));
        this->guide->set_line(1, "");
    } else {
        switch (this->mode) {
        case MULTI_PLY_CHR_SELECT_MODE_SELECT:
        case MULTI_PLY_CHR_SELECT_MODE_CHANGE:
            if (this->state >= MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW &&
                this->state < MULTI_PLY_CHR_SELECT_STATE_SLOT_CHOSEN) {
                if (TAdMultiPlyChrSelectGC::count_selected_slots() > 0) {
                    if (this->show_flag_notice == 0) {
                        if (TAdMultiPlyChrSelectGC::is_controller_connected(
                                TAdMultiPlyChrSelectGC::get_last_selected_player())) {
                            this->guide->set_line(0, reinterpret_cast<const char *>(this->format_player_number_text(
                                                         TAdMultiPlyChrSelectGC::get_last_selected_player())));
                            this->guide->set_line(1, "");
                        } else {
                            this->guide->set_line(0, "");
                            this->guide->set_line(1, "");
                        }
                    } else {
                        this->guide->set_line(0, reinterpret_cast<const char *>(get_localized_text_entry(
                                                     TEXT_GROUP_MULTI_CHARACTER_SELECT,
                                                     TEXT_MULTI_CHARACTER_SELECT_NOT_CLOSED_NORMALLY)));
                        this->guide->set_line(1, reinterpret_cast<const char *>(get_localized_text_entry(
                                                     TEXT_GROUP_MULTI_CHARACTER_SELECT,
                                                     TEXT_MULTI_CHARACTER_SELECT_ITEM_DATA_ELIMINATED)));
                    }
                } else if (this->show_flag_notice == 0) {
                    this->guide->set_line(0, "");
                    this->guide->set_line(1, "");
                } else {
                    this->guide->set_line(
                        0, reinterpret_cast<const char *>(get_localized_text_entry(
                               TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_NOT_CLOSED_NORMALLY)));
                    this->guide->set_line(
                        1, reinterpret_cast<const char *>(get_localized_text_entry(
                               TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_ITEM_DATA_ELIMINATED)));
                }
            } else if (this->state >= MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT &&
                       TAdMultiPlyChrSelectGC::is_controller_connected(TAdMultiPlyChrSelectGC::get_clamped_cursor())) {
                if (this->show_flag_notice == 0) {
                    this->update_guide_text(TAdMultiPlyChrSelectGC::get_clamped_cursor());
                } else {
                    this->guide->set_line(
                        0, reinterpret_cast<const char *>(get_localized_text_entry(
                               TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_NOT_CLOSED_NORMALLY)));
                    this->guide->set_line(
                        1, reinterpret_cast<const char *>(get_localized_text_entry(
                               TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_ITEM_DATA_ELIMINATED)));
                }
            } else if (this->show_flag_notice == 0) {
                this->guide->set_line(0, "");
                this->guide->set_line(1, "");
            } else {
                this->guide->set_line(
                    0, reinterpret_cast<const char *>(get_localized_text_entry(
                           TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_NOT_CLOSED_NORMALLY)));
                this->guide->set_line(
                    1, reinterpret_cast<const char *>(get_localized_text_entry(
                           TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_ITEM_DATA_ELIMINATED)));
            }
            break;
        case MULTI_PLY_CHR_SELECT_MODE_SAVE:
            this->guide->set_line(
                0, reinterpret_cast<const char *>(get_localized_text_entry(
                       TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_RETURNING_CHARACTER_TO_SLOT_A)));
            this->guide->set_line(1, "");
            break;
        }
    }
    static void (TAdMultiPlyChrSelectGC::*handlers[MULTI_PLY_CHR_SELECT_STATE_COUNT])() = {
        &TAdMultiPlyChrSelectGC::update_state_serial,
        &TAdMultiPlyChrSelectGC::run_state_1,
        &TAdMultiPlyChrSelectGC::update_button_input,
        &TAdMultiPlyChrSelectGC::run_state_3,
        &TAdMultiPlyChrSelectGC::update_card_confirm,
        &TAdMultiPlyChrSelectGC::update_state_option,
        &TAdMultiPlyChrSelectGC::update_card_select,
        &TAdMultiPlyChrSelectGC::update,
        &TAdMultiPlyChrSelectGC::close_windows,
        &TAdMultiPlyChrSelectGC::open_char_select,
        &TAdMultiPlyChrSelectGC::init_windows,
        &TAdMultiPlyChrSelectGC::reset_to_select,
        &TAdMultiPlyChrSelectGC::run_state_12,
        &TAdMultiPlyChrSelectGC::run_state_13,
        &TAdMultiPlyChrSelectGC::update_select,
        &TAdMultiPlyChrSelectGC::update_state_wait_card,
        &TAdMultiPlyChrSelectGC::update_card_select_state,
        &TAdMultiPlyChrSelectGC::update_state,
        &TAdMultiPlyChrSelectGC::run_state_18,
        &TAdMultiPlyChrSelectGC::handle_confirm_state,
        &TAdMultiPlyChrSelectGC::run_state_20,
        &TAdMultiPlyChrSelectGC::update_state_move,
        &TAdMultiPlyChrSelectGC::run_state_22,
        &TAdMultiPlyChrSelectGC::run_state_23,
        &TAdMultiPlyChrSelectGC::handle_cancel_state,
        &TAdMultiPlyChrSelectGC::update_confirm_start,
        &TAdMultiPlyChrSelectGC::update_idle_timer,
        &TAdMultiPlyChrSelectGC::run_state_27,
        &TAdMultiPlyChrSelectGC::run_state_28,
        &TAdMultiPlyChrSelectGC::close_and_reset,
        &TAdMultiPlyChrSelectGC::run_state_30,
        &TAdMultiPlyChrSelectGC::run_state_31,
        &TAdMultiPlyChrSelectGC::update_input_state,
        &TAdMultiPlyChrSelectGC::run_state_33,
        &TAdMultiPlyChrSelectGC::handle_input,
        &TAdMultiPlyChrSelectGC::run_state_35,
        &TAdMultiPlyChrSelectGC::check_cancel_input,
        &TAdMultiPlyChrSelectGC::run_state_37,
        &TAdMultiPlyChrSelectGC::request_scene_change,
    };
    this->prev_state = this->state;
    this->cursor = TAdMultiPlyChrSelectGC::get_clamped_cursor();
    (this->*handlers[this->state])();
    if (this->prev_state != this->state) {
        this->state_frames = 0;
    }
}

void TAdMultiPlyChrSelectGC::update_state_serial() {
    if (this->create_character_prompt != NULL) {
        this->create_character_prompt->close();
        this->create_character_prompt = NULL;
    }
    if (this->moving_notice != NULL) {
        this->moving_notice->close();
        this->moving_notice = NULL;
    }
    if (this->yes_no_prompt != NULL) {
        this->yes_no_prompt->close();
        this->yes_no_prompt = NULL;
    }
    if (this->delete_prompt != NULL) {
        this->delete_prompt->close();
        this->delete_prompt = NULL;
    }
    if (this->choice_menu != NULL) {
        this->choice_menu->close();
        this->choice_menu = NULL;
    }
    if (this->fade_task != NULL) {
        this->fade_task->queue_destruction();
        this->fade_task = NULL;
    }
    player_plate->set_state_ready();
    player_plate->reset_cursor_state();
    player_preview->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
    this->last_card_slot = -1;
    this->state_frames = (this->state_frames + 1);
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B) &&
        (TAdMultiPlyChrSelectGC::get_chr_select_state() == 0)) {
        if ((this->a_slot->get_state() != CHR_SEL_A_SLOT_STATE_READY) && (this->state_frames > 10)) {
            play_sound_effect(0x52F16, 0, 0, 0);
            this->state = MULTI_PLY_CHR_SELECT_STATE_BACK;
            return;
        }
        if (TAdMultiPlyChrSelectGC::count_selected_slots() < 1) {
            play_sound_effect(0x52F16, 0, 0, 0);
            this->state = MULTI_PLY_CHR_SELECT_STATE_BACK;
            return;
        }
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_READY) {
        this->state = MULTI_PLY_CHR_SELECT_STATE_ADD_SLOT_POSITIONS;
        if (this->resumed != 0) {
            this->resumed = 0;
            if (multi_chr_select_serial_access_state != TAdEnterSerialAccessGC::get_serial_seed()) {
                TAdMultiPlyChrSelectGC::reset_slot_selections();
            }
        }
    }
}

void TAdMultiPlyChrSelectGC::run_state_1() {
    s32 slot_index;
    player_preview->set_index_and_close_status(CHR_SEL_PLAYER_LAYOUT_LOADED_SIDE);
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B) &&
        (TAdMultiPlyChrSelectGC::get_chr_select_state() == 0) && (TAdMultiPlyChrSelectGC::count_selected_slots() < 1)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state = MULTI_PLY_CHR_SELECT_STATE_BACK;
        return;
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        TAdMultiPlyChrSelectGC::reset_slot_selections();
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW;
        return;
    }
    player_plate->reset_cursor_state();
    player_plate->add_slot_position(&multi_chr_select_character_slot_positions[0], 0);
    player_plate->add_slot_position(&multi_chr_select_character_slot_positions[1], 0);
    player_plate->add_slot_position(&multi_chr_select_character_slot_positions[2], 0);
    player_plate->add_slot_position(&multi_chr_select_character_slot_positions[3], 0);
    player_plate->add_slot_position(&multi_play_chr_select_slot_positions[0], 1);
    player_plate->add_slot_position(&multi_play_chr_select_slot_positions[1], 1);
    player_plate->add_slot_position(&multi_play_chr_select_slot_positions[2], 1);
    player_plate->set_cursor_fields(0, 1);
    slot_index = 0;
    do {
        if (is_multiplayer_character_slot_selected(slot_index)) {
            if (!TAdSinglePlyChrSelectGC::is_slot_active(
                    TAdMultiPlyChrSelectGC::get_multiplayer_character_slot(slot_index))) {
                TAdMultiPlyChrSelectGC::reset_slot_selections();
            }
        }
        slot_index += 1;
    } while (slot_index < 4);
    player_plate->show_selected_slot_tags();
    this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
}

void TAdMultiPlyChrSelectGC::update_button_input() {
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B) &&
        (TAdMultiPlyChrSelectGC::get_chr_select_state() == 0) && (TAdMultiPlyChrSelectGC::count_selected_slots() < 1)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state = MULTI_PLY_CHR_SELECT_STATE_BACK;
        return;
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        TAdMultiPlyChrSelectGC::reset_slot_selections();
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW;
        return;
    }
    if (!TAdMultiPlyChrSelectGC::is_controller_connected(0)) {
        if (this->guide_state != MULTI_PLY_CHR_GUIDE_NO_CONTROLLER_1) {
            this->guide_state = MULTI_PLY_CHR_GUIDE_NO_CONTROLLER_1;
            guide->set_line(
                0, reinterpret_cast<const char *>((get_localized_text_entry(
                       TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_NO_CONTROLLER_IN_SOCKET_1))));
            guide->set_line(1, "");
        }
    } else if (TAdMultiPlyChrSelectGC::count_ready() < 2) {
        if (this->guide_state != MULTI_PLY_CHR_GUIDE_NEEDS_2_CONTROLLERS) {
            this->guide_state = MULTI_PLY_CHR_GUIDE_NEEDS_2_CONTROLLERS;
            guide->set_line(
                0, reinterpret_cast<const char *>((get_localized_text_entry(
                       TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_REQUIRES_2_CONTROLLERS))));
            guide->set_line(1, "");
        }
    } else {
        this->guide_state = MULTI_PLY_CHR_GUIDE_READY;
        update_guide_text(TAdMultiPlyChrSelectGC::get_clamped_cursor());
        this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
    }
}

void TAdMultiPlyChrSelectGC::run_state_3() {
    static const NJS_POINT2 yes_no_prompt_position = { 91.0f, 160.0f };
    static const NJS_POINT2 create_character_prompt_position = { 428.0f, 132.0f };
    SlotGridPosition split;
    s32 card_index;
    s32 slot_index;
    s32 cancel_pressed;
    if (this->create_character_prompt != NULL) {
        this->create_character_prompt->close();
        this->create_character_prompt = NULL;
    }
    if (this->yes_no_prompt != NULL) {
        this->yes_no_prompt->close();
        this->yes_no_prompt = NULL;
    }
    if (this->choice_menu != NULL) {
        this->choice_menu->close();
        this->choice_menu = NULL;
    }
    if (this->delete_prompt != NULL) {
        this->delete_prompt->close();
        this->delete_prompt = NULL;
    }
    if (this->fade_task != NULL) {
        this->fade_task->queue_destruction();
        this->fade_task = NULL;
    }
    if (TAdMultiPlyChrSelectGC::count_selected_slots() > 0) {
        cancel_pressed = test_pressed_buttons_packed(
            &controller_physical_port_bank.controllers[TAdMultiPlyChrSelectGC::get_last_selected_player()], BUTTON_B);
    } else {
        cancel_pressed = test_pressed_buttons_packed(
            &controller_physical_port_bank.controllers[((s32)TAdMultiPlyChrSelectGC::get_clamped_cursor())], BUTTON_B);
    }
    if (cancel_pressed != 0) {
        play_sound_effect(0x52F16, 0, 0, 0);
        if (TAdMultiPlyChrSelectGC::count_selected_slots() > 0) {
            TAdMultiPlyChrSelectGC::split_slot_index(TAdMultiPlyChrSelectGC::get_last_selected_player(),
                                                     &split.cursor_column, &split.card_slot);
            TAdMultiPlyChrSelectGC::init();
            player_plate->set_cursor_column(split.cursor_column);
            player_plate->set_active_card_slot(split.card_slot);
            return;
        }
        if (TAdMultiPlyChrSelectGC::get_chr_select_state() == 0) {
            this->state = MULTI_PLY_CHR_SELECT_STATE_BACK;
        }
    } else {
        slot_index = 0;
        do {
            if (is_multiplayer_character_slot_selected(slot_index) &&
                !TAdMultiPlyChrSelectGC::is_controller_connected(slot_index)) {
                TAdMultiPlyChrSelectGC::deselect_slot(slot_index);
            }
            slot_index += 1;
        } while (slot_index < 4);
        if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
            TAdMultiPlyChrSelectGC::reset_slot_selections();
            this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW;
            return;
        }
        card_index = cursor_to_card_index(player_plate->get_cursor());
        if ((this->last_card_slot != player_plate->get_active_card_slot()) ||
            (this->last_cursor != player_plate->get_cursor())) {
            player_preview->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
            this->show_flag_notice = 0;
            if (get_card_slot_summary(card_index) != 0U) {
                load_tables(card_index);
                player_preview->request_state(CHR_SEL_PLAYER_STATE_LOAD + 1);
                if ((TAdSinglePlyChrSelectGC::check_flag(1) != 0U) && (this->controllers_ready != 0)) {
                    this->show_flag_notice = 1;
                }
            }
            this->last_card_slot = player_plate->get_active_card_slot();
            this->last_cursor = player_plate->get_cursor();
        }
        if (player_plate->get_selection() != 0) {
            load_tables(card_index);
            if (player_plate->get_cursor() == 1) {
                if (!TAdSinglePlyChrSelectGC::is_slot_active(card_index)) {
                    play_sound_effect(0x52D01, 0, 0, 0);
                    player_plate->capture_card_index();
                    player_plate->restore_selection();
                    player_plate->select_slot_at_cursor();
                    if (this->a_slot != NULL) {
                        this->a_slot->queue_destruction();
                        this->a_slot = NULL;
                    }
                    this->state = MULTI_PLY_CHR_SELECT_STATE_OPEN_SLOT_B_WINDOW;
                    return;
                }
                this->choice_menu = this->create_choice_menu();
                this->state = MULTI_PLY_CHR_SELECT_STATE_CHOICE_MENU;
                return;
            }
            if (TAdSinglePlyChrSelectGC::is_slot_active(card_index)) {
                if (this->a_slot->is_character_transferred(player_plate->get_active_card_slot()) != 0) {
                    this->fade_task = new TAdFadeGC(tl_fade, TAD_FADE_MODE_WIPE);
                    this->yes_no_prompt = this->a_slot->open_yes_no_window(
                        (NJS_POINT2 *)&yes_no_prompt_position, TAdMultiPlyChrSelectGC::get_clamped_cursor());
                    this->state = MULTI_PLY_CHR_SELECT_STATE_TRANSFERRED_PROMPT;
                    return;
                }
                play_sound_effect(0x52D01, 0, 0, 0);
                player_plate->start_selected_slot_anim();
                player_plate->select_slot_at_cursor();
                this->state = MULTI_PLY_CHR_SELECT_STATE_SLOT_CHOSEN;
                return;
            }
            this->create_character_prompt =
                this->a_slot->open_create_character_prompt((NJS_POINT2 *)&create_character_prompt_position);
            this->state = MULTI_PLY_CHR_SELECT_STATE_CREATE_CHARACTER_PROMPT;
            return;
        }
        if (player_plate->is_confirm_pressed() && (TAdMultiPlyChrSelectGC::count_selected_slots() > 1) &&
            is_multiplayer_character_slot_selected(0)) {
            this->next_state = MULTI_PLY_CHR_SELECT_STATE_EXIT;
            this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_PLATE_ANIMATION;
            this->exit_action = MULTI_PLY_CHR_SELECT_EXIT_CONFIRM;
            return;
        }
        if ((TAdMultiPlyChrSelectGC::count_ready() == TAdMultiPlyChrSelectGC::count_selected_slots()) &&
            is_multiplayer_character_slot_selected(0) && (TAdMultiPlyChrSelectGC::count_selected_slots() > 1)) {
            this->next_state = MULTI_PLY_CHR_SELECT_STATE_EXIT;
            this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_PLATE_ANIMATION;
            this->exit_action = MULTI_PLY_CHR_SELECT_EXIT_CONFIRM;
        }
    }
}

void TAdMultiPlyChrSelectGC::update_card_confirm() {
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        TAdMultiPlyChrSelectGC::reset_slot_selections();
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW;
        return;
    }
    if (!TAdMultiPlyChrSelectGC::is_controller_connected(TAdMultiPlyChrSelectGC::get_clamped_cursor())) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
        return;
    }
    if (this->create_character_prompt->is_cancelled()) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
        return;
    }
    if (this->create_character_prompt->is_child_visible()) {
        switch (this->create_character_prompt->get_selected_value()) {
        case 1:
            player_plate->set_state_ready();
            this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
            return;
        case 0:
            play_sound_effect(0x52D01, 0, 0, 0);
            player_plate->start_selected_slot_anim();
            player_plate->select_slot_at_cursor();
            multi_chr_select_slot_chosen = 1;
            if (this->create_character_prompt != NULL) {
                this->create_character_prompt->close();
                this->create_character_prompt = NULL;
            }
            this->next_state = MULTI_PLY_CHR_SELECT_STATE_EXIT;
            this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_PLATE_ANIMATION;
            this->exit_action = MULTI_PLY_CHR_SELECT_EXIT_OPENING_MOVIE;
            break;
        }
    }
}

void TAdMultiPlyChrSelectGC::update_state_option() {
    s32 selected_menu_value;

    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        TAdMultiPlyChrSelectGC::reset_slot_selections();
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW;
        return;
    }
    if (!TAdMultiPlyChrSelectGC::is_controller_connected(TAdMultiPlyChrSelectGC::get_clamped_cursor())) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
        return;
    }
    if (this->choice_menu->is_cancelled()) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
        return;
    }
    if (this->choice_menu->is_decided()) {
        selected_menu_value = this->choice_menu->get_selected_value();
        switch (selected_menu_value) {
        case MULTI_CHR_MENU_CHOICE_PLAY:
            play_sound_effect(0x52D01, 0, 0, 0);
            player_plate->start_selected_slot_anim();
            player_plate->select_slot_at_cursor();
            this->state = MULTI_PLY_CHR_SELECT_STATE_SLOT_CHOSEN;
            return;
        case MULTI_CHR_MENU_CHOICE_RETURN_TO_SLOT_B:
            play_sound_effect(0x52D01, 0, 0, 0);
            player_plate->capture_card_index();
            player_plate->restore_selection();
            player_plate->select_slot_at_cursor();
            player_plate->set_state_ready();
            if (this->a_slot != NULL) {
                this->a_slot->queue_destruction();
                this->a_slot = NULL;
            }
            this->state = MULTI_PLY_CHR_SELECT_STATE_OPEN_SLOT_B_WINDOW_FOR_RETURN;
            return;
        case MULTI_CHR_MENU_CHOICE_DELETE:
            this->choice_menu->open();
            this->delete_prompt = create_delete_prompt();
            this->state = MULTI_PLY_CHR_SELECT_STATE_DELETE_PROMPT;
            return;
        case MULTI_CHR_MENU_CHOICE_CANCEL:
            player_plate->set_state_ready();
            this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
            break;
        }
    }
}

void TAdMultiPlyChrSelectGC::update_card_select() {
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        if (this->choice_menu != NULL) {
            this->choice_menu->close();
            this->choice_menu = NULL;
        }
        TAdMultiPlyChrSelectGC::reset_slot_selections();
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW;
        return;
    }
    if (!TAdMultiPlyChrSelectGC::is_controller_connected(TAdMultiPlyChrSelectGC::get_clamped_cursor())) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
        return;
    }
    if (this->delete_prompt->is_cancelled()) {
        this->choice_menu->clear_transition_flag();
        this->choice_menu->clear_flag_and_release();
        if (this->delete_prompt != NULL) {
            this->delete_prompt->close();
            this->delete_prompt = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CHOICE_MENU;
        return;
    }
    if (this->delete_prompt->is_child_visible()) {
        switch (this->delete_prompt->get_selected_value()) {
        case 1:
            this->choice_menu->clear_transition_flag();
            this->choice_menu->clear_flag_and_release();
            if (this->delete_prompt != NULL) {
                this->delete_prompt->close();
                this->delete_prompt = NULL;
            }
            this->state = MULTI_PLY_CHR_SELECT_STATE_CHOICE_MENU;
            return;
        case 0:
            if (this->delete_prompt != NULL) {
                this->delete_prompt->close();
                this->delete_prompt = NULL;
            }
            TAdSinglePlyChrSelectGC::clear_slot_body(player_plate->get_active_card_slot() + 4);
            this->a_slot->set_state(CHR_SEL_A_SLOT_STATE_START_SAVE);
            this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_SAVE;
            break;
        }
    }
}

void TAdMultiPlyChrSelectGC::update() {
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        TAdMultiPlyChrSelectGC::reset_slot_selections();
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW;
        return;
    }
    if (!TAdMultiPlyChrSelectGC::is_controller_connected(TAdMultiPlyChrSelectGC::get_clamped_cursor())) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
        return;
    }
    if (this->yes_no_prompt->is_cancelled()) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
        return;
    }
    if (this->yes_no_prompt->is_child_visible()) {
        switch (this->yes_no_prompt->get_selected_value()) {
        case 1:
            player_plate->set_state_ready();
            this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
            return;
        case 0:
            TAdSinglePlyChrSelectGC::clear_entry(player_plate->get_active_card_slot());
            this->a_slot->set_state(CHR_SEL_A_SLOT_STATE_START_SAVE);
            player_plate->set_state_ready();
            this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_SAVE;
            break;
        }
    }
}

void TAdMultiPlyChrSelectGC::close_windows() {
    if (this->choice_menu != NULL) {
        this->choice_menu->close();
        this->choice_menu = NULL;
    }
    if (this->yes_no_prompt != NULL) {
        this->yes_no_prompt->close();
        this->yes_no_prompt = NULL;
    }
    if (this->fade_task != NULL) {
        this->fade_task->queue_destruction();
        this->fade_task = NULL;
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        TAdMultiPlyChrSelectGC::reset_slot_selections();
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW;
        return;
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW;
    }
}

void TAdMultiPlyChrSelectGC::open_char_select() {
    player_plate->set_cursor_column(2);
    player_plate->set_cursor_fields(2, 2);
    player_plate->set_state_ready();
    open_windows();
}

void TAdMultiPlyChrSelectGC::init_windows() {
    if (this->choice_menu != NULL) {
        this->choice_menu->close();
        this->choice_menu = NULL;
    }
    player_plate->set_cursor_fields(2, 2);
    player_plate->set_cursor_column(2);
    player_plate->set_selection(1);
    player_preview->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
    this->move_requested = 1;
    this->move_finished = 0;
    open_windows();
}

void TAdMultiPlyChrSelectGC::open_windows() {
    game_start->destroy_windows();
    player_plate->set_select_mode(1);
    player_preview->set_index_and_close_status(CHR_SEL_PLAYER_LAYOUT_ENTRY_CENTER);
    this->a_slot = get_or_create_slot_window(this, CHR_SEL_A_SLOT_MODE_PLATE_B);
    this->b_slot = TAdChrSelBSlotGC::create(this);
    guide->set_line(0, "");
    guide->set_line(1, "");
    this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
}

void TAdMultiPlyChrSelectGC::reset_to_select() {
    SlotGridPosition split;
    s32 ready_count;
    s32 selected_count;
    {
        TAdChrMoveEffectGC *effect = TAdMultiPlyChrSelectGC::get_global_state();
        if (effect != NULL) {
            effect->clear_entries();
        }
    }
    if (TAdMultiPlyChrSelectGC::count_selected_slots() > 0) {
        if (!TAdSinglePlyChrSelectGC::is_slot_active(TAdMultiPlyChrSelectGC::get_multiplayer_character_slot(
                TAdMultiPlyChrSelectGC::get_last_selected_player())) ||
            (this->move_finished == 0)) {
            TAdMultiPlyChrSelectGC::split_slot_index(TAdMultiPlyChrSelectGC::get_last_selected_player(),
                                                     &split.cursor_column, &split.card_slot);
            TAdMultiPlyChrSelectGC::init();
            player_plate->set_cursor_column(split.cursor_column);
            player_plate->set_active_card_slot(split.card_slot);
        }
    }
    if (this->b_slot != NULL) {
        this->b_slot->queue_destruction();
        this->b_slot = NULL;
    }
    if (this->full_notice != NULL) {
        this->full_notice->close();
        this->full_notice = NULL;
    }
    if (this->confirm_window != NULL) {
        this->confirm_window->close();
        this->confirm_window = NULL;
    }
    this->move_requested = 0;
    this->a_slot = get_or_create_slot_window(this, CHR_SEL_A_SLOT_MODE_PLATES_A_AND_B);
    player_plate->set_select_mode(0);
    player_plate->set_state_ready();
    if (!game_start->is_active() && (TAdMultiPlyChrSelectGC::count_selected_slots() > 1) &&
        is_multiplayer_character_slot_selected(0)) {
        ready_count = TAdMultiPlyChrSelectGC::count_ready();
        selected_count = TAdMultiPlyChrSelectGC::count_selected_slots();
        if (selected_count != ready_count) {
            game_start->create_effects();
        }
    }
    this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW;
}

void TAdMultiPlyChrSelectGC::run_state_12() {
    s32 frames;
    if (this->confirm_window != NULL) {
        this->confirm_window->close();
        this->confirm_window = NULL;
    }
    if (this->yes_no_prompt != NULL) {
        this->yes_no_prompt->close();
        this->yes_no_prompt = NULL;
    }
    player_preview->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
    if (this->fade_task != NULL) {
        this->fade_task->queue_destruction();
        this->fade_task = NULL;
    }
    this->last_card_slot = -1;
    if (!this->b_slot->is_state_closing()) {
        if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[player_plate->get_instance()],
                                        BUTTON_B)) {
            play_sound_effect(0x52F16, 0, 0, 0);
            if (this->a_slot != NULL) {
                this->a_slot->queue_destruction();
                this->a_slot = NULL;
            }
            this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
            return;
        }
    }
    player_plate->clear_slot_entries(2);
    if (this->a_slot->get_state() >= CHR_SEL_A_SLOT_STATE_READY) {
        player_plate->init_slot_position(&multi_chr_select_character_slot_positions[0], 0, 1);
        player_plate->init_slot_position(&multi_chr_select_character_slot_positions[1], 1, 1);
        player_plate->init_slot_position(&multi_chr_select_character_slot_positions[2], 2, 1);
    } else {
        player_plate->init_slot_position(&multi_chr_select_character_slot_positions[0], 0, 0);
        player_plate->init_slot_position(&multi_chr_select_character_slot_positions[1], 1, 0);
        player_plate->init_slot_position(&multi_chr_select_character_slot_positions[2], 2, 0);
    }
    if (this->b_slot->get_state() == CHR_SEL_B_SLOT_STATE_READY) {
        this->state = MULTI_PLY_CHR_SELECT_STATE_ADD_SLOT_B_POSITIONS;
        return;
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        frames = this->state_frames + 1;
        this->state_frames = frames;
        if (frames > 10) {
            TAdMultiPlyChrSelectGC::reset_slot_selections();
            play_sound_effect(0x52F16, 0, 0, 0);
            if (this->a_slot != NULL) {
                this->a_slot->queue_destruction();
                this->a_slot = NULL;
            }
            this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
        }
    }
}

void TAdMultiPlyChrSelectGC::run_state_13() {
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[player_plate->get_instance()],
                                    BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
        return;
    }
    if (this->b_slot->get_state() <= CHR_SEL_B_SLOT_STATE_NO_CARD) {
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
            TAdMultiPlyChrSelectGC::reset_slot_selections();
            if (this->a_slot != NULL) {
                this->a_slot->queue_destruction();
                this->a_slot = NULL;
            }
            this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
            return;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
        return;
    }
    player_plate->add_slot_position(&multi_chr_select_item_rect_table[0], 2);
    player_plate->add_slot_position(&multi_chr_select_item_rect_table[1], 2);
    player_plate->add_slot_position(&multi_chr_select_item_rect_table[2], 2);
    player_plate->add_slot_position(&multi_chr_select_item_rect_table[3], 2);
    this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT_B;
}

void TAdMultiPlyChrSelectGC::update_select() {
    static const NJS_POINT2 yes_no_prompt_position = { 91.0f, 160.0f };
    s32 card_index;
    s32 instance;

    if (this->create_character_prompt != NULL) {
        this->create_character_prompt->close();
        this->create_character_prompt = NULL;
    }
    if (this->yes_no_prompt != NULL) {
        this->yes_no_prompt->close();
        this->yes_no_prompt = NULL;
    }
    if (this->fade_task != NULL) {
        this->fade_task->queue_destruction();
        this->fade_task = NULL;
    }
    instance = player_plate->get_instance();
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[instance], BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
        return;
    }
    if (this->b_slot->get_state() <= CHR_SEL_B_SLOT_STATE_NO_CARD) {
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
            TAdMultiPlyChrSelectGC::reset_slot_selections();
            if (this->a_slot != NULL) {
                this->a_slot->queue_destruction();
                this->a_slot = NULL;
            }
            this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
            return;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
        return;
    }
    card_index = cursor_to_card_index(player_plate->get_cursor());
    if (this->last_card_slot != player_plate->get_active_card_slot()) {
        player_preview->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
        this->show_flag_notice = 0;
        if (get_secondary_slot_summary(card_index) != 0U) {
            load_tables(card_index);
            player_preview->set_status_value(card_index);
            player_preview->request_state(CHR_SEL_PLAYER_STATE_LOAD + 1);
            if ((TAdSinglePlyChrSelectGC::check_slot_flags(card_index, 1) != 0U) && (this->controllers_ready != 0)) {
                this->show_flag_notice = 1;
            }
        }
        this->last_card_slot = player_plate->get_active_card_slot();
    }
    if (this->move_requested != 0) {
        player_preview->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
        this->state = MULTI_PLY_CHR_SELECT_STATE_RETURN_FIND_SLOT;
        return;
    }
    if (player_plate->get_selection() != 0) {
        load_tables(card_index);
        if (is_secondary_slot_active(card_index)) {
            if (this->b_slot->is_character_transferred(card_index) == 0) {
                this->confirm_window = create_confirm_window(player_plate->get_instance());
                this->state = MULTI_PLY_CHR_SELECT_STATE_MOVE_PROMPT;
                return;
            }
            this->fade_task = new TAdFadeGC(tl_fade, TAD_FADE_MODE_WIPE);
            this->yes_no_prompt =
                this->a_slot->open_yes_no_window((NJS_POINT2 *)&yes_no_prompt_position, player_plate->get_instance());
            this->state = MULTI_PLY_CHR_SELECT_STATE_SLOT_B_TRANSFERRED_PROMPT;
            return;
        }
        player_plate->set_state_ready();
    }
}

void TAdMultiPlyChrSelectGC::update_state_wait_card() {
    static const NJS_POINT2 moving_notice_position = { 225.0f, 132.0f };
    s32 active_card_slot;
    s32 card_index;

    if (this->b_slot->get_state() <= CHR_SEL_B_SLOT_STATE_NO_CARD) {
        play_sound_effect(0x52F16, 0, 0, 0);
        player_plate->set_state_ready();
        if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
            TAdMultiPlyChrSelectGC::reset_slot_selections();
            if (this->a_slot != NULL) {
                this->a_slot->queue_destruction();
                this->a_slot = NULL;
            }
            this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
            return;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
        return;
    }
    if (!TAdMultiPlyChrSelectGC::is_controller_connected(get_card_instance()->get_instance())) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
        return;
    }
    if (this->confirm_window->is_cancelled()) {
        play_sound_effect(0x52F16, 0, 0, 0);
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
        return;
    }
    if (this->confirm_window->is_child_visible()) {
        switch (this->confirm_window->get_selected_value()) {
        case 1:
            player_plate->set_state_ready();
            this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
            return;
        case 0:
            active_card_slot = player_plate->get_active_card_slot();
            card_index = player_plate->get_card_index(1);
            if (TAdSinglePlyChrSelectGC::try_move_char(card_index + 4, active_card_slot) != 0) {
                {
                    TAdChrMoveEffectGC *effect = TAdMultiPlyChrSelectGC::get_global_state();
                    if (effect != NULL) {
                        effect->setup_move_effect_params(active_card_slot + 3, card_index);
                    }
                }
                this->moving_notice = create_moving_notice(&moving_notice_position);
                this->b_slot->set_state(CHR_SEL_B_SLOT_STATE_START_CHECKED_SAVE);
                this->state = MULTI_PLY_CHR_SELECT_STATE_MOVE_WAIT_SLOT_B_SAVE;
                return;
            }
            player_plate->set_state_ready();
            this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
            break;
        }
    }
}

void TAdMultiPlyChrSelectGC::update_card_select_state() {
    if (this->b_slot->get_state() <= CHR_SEL_B_SLOT_STATE_NO_CARD) {
        player_plate->set_state_ready();
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
            TAdMultiPlyChrSelectGC::reset_slot_selections();
            if (this->a_slot != NULL) {
                this->a_slot->queue_destruction();
                this->a_slot = NULL;
            }
            this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
            return;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
        return;
    }
    if (!TAdMultiPlyChrSelectGC::is_controller_connected(get_card_instance()->get_instance())) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT_B;
        return;
    }
    if (this->yes_no_prompt->is_cancelled()) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT_B;
        return;
    }
    if (this->yes_no_prompt->is_child_visible()) {
        switch (this->yes_no_prompt->get_selected_value()) {
        case 1:
            player_plate->set_state_ready();
            this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT_B;
            return;
        case 0:
            TAdSinglePlyChrSelectGC::clear_slot_entry(player_plate->get_active_card_slot());
            this->b_slot->set_state(CHR_SEL_B_SLOT_STATE_START_CLOSING_SAVE);
            this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_SAVE;
            break;
        }
    }
}

void TAdMultiPlyChrSelectGC::update_state() {
    if (this->confirm_window != NULL) {
        this->confirm_window->queue_destruction();
        this->confirm_window = NULL;
    }
    if (this->b_slot->get_state() <= CHR_SEL_B_SLOT_STATE_NO_CARD) {
        if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
            TAdMultiPlyChrSelectGC::reset_slot_selections();
        }
        player_plate->set_state_ready();
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
        return;
    }
    if (this->b_slot->get_state() == CHR_SEL_B_SLOT_STATE_SAVE_DONE) {
        this->a_slot->set_state(CHR_SEL_A_SLOT_STATE_START_SAVE);
        this->state = MULTI_PLY_CHR_SELECT_STATE_MOVE_WAIT_SLOT_A_SAVE;
        return;
    }
    if (this->b_slot->get_state() == CHR_SEL_B_SLOT_STATE_SAVE_FAILED) {
        if (this->moving_notice != NULL) {
            this->moving_notice->queue_destruction();
            this->moving_notice = NULL;
        }
        {
            TAdChrMoveEffectGC *effect = TAdMultiPlyChrSelectGC::get_global_state();
            if (effect != NULL) {
                effect->clear_entries();
            }
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_MOVE_SLOT_B_SAVE_FAILED;
    }
}

void TAdMultiPlyChrSelectGC::run_state_18() {
    if (this->b_slot->get_state() <= CHR_SEL_B_SLOT_STATE_NO_CARD ||
        test_pressed_buttons_packed(&controller_physical_port_bank.controllers[player_plate->get_instance()],
                                    BUTTON_B)) {
        if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
            TAdMultiPlyChrSelectGC::reset_slot_selections();
        }
        player_plate->set_state_ready();
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
    }
}

void TAdMultiPlyChrSelectGC::handle_confirm_state() {
    if (this->b_slot->get_state() <= CHR_SEL_B_SLOT_STATE_NO_CARD) {
        if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
            TAdMultiPlyChrSelectGC::reset_slot_selections();
        }
        player_plate->set_state_ready();
        play_sound_effect(0x52F16, 0, 0, 0);
        this->move_requested = 0;
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
        return;
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        this->move_requested = 0;
        this->move_finished = 1;
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
    }
}

void TAdMultiPlyChrSelectGC::run_state_20() {
    if (this->yes_no_prompt != NULL) {
        this->yes_no_prompt->close();
        this->yes_no_prompt = NULL;
    }
    if (this->fade_task != NULL) {
        this->fade_task->queue_destruction();
        this->fade_task = NULL;
    }
    if (this->b_slot->get_state() == CHR_SEL_B_SLOT_STATE_NO_CARD) {
        player_plate->set_state_ready();
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
    }
}

void TAdMultiPlyChrSelectGC::update_state_move() {
    static const NJS_POINT2 moving_notice_position = { 225.0f, 132.0f };
    static const NJS_POINT2 full_notice_position = { 225.0f, 132.0f };
    u32 iter;
    TAdChrMoveEffectGC *effect;
    s32 instance;
    s32 ret;
    s32 card_index;

    if (this->b_slot->get_state() <= CHR_SEL_B_SLOT_STATE_NO_CARD) {
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW;
        return;
    }
    instance = player_plate->get_instance();
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[instance], BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
        return;
    }
    for (iter = 0; iter < 4U; iter++) {
        ret = player_plate->get_card_index(1);
        if (TAdSinglePlyChrSelectGC::swap_characters(iter, ret + 4) == 1) {
            if (this->full_notice != NULL) {
                this->full_notice->close();
                this->full_notice = NULL;
            }
            effect = TAdMultiPlyChrSelectGC::get_global_state();
            if (effect != NULL) {
                effect->setup_move_effect_params(ret, iter + 3);
            }
            player_plate->set_active_card_slot(iter);
            player_plate->set_selection(1);
            card_index = cursor_to_card_index(player_plate->get_cursor());
            load_tables(card_index);
            player_preview->set_status_value(card_index);
            player_preview->request_state(CHR_SEL_PLAYER_STATE_LOAD + 1);
            this->moving_notice = create_moving_notice(&moving_notice_position);
            this->a_slot->set_state(CHR_SEL_A_SLOT_STATE_START_CHECKED_SAVE);
            this->state = MULTI_PLY_CHR_SELECT_STATE_RETURN_WAIT_SLOT_A_SAVE;
            return;
        }
    }
    this->move_finished = 0;
    if (this->full_notice == NULL) {
        this->full_notice = create_full_notice(&full_notice_position);
    }
    this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT_B;
}

void TAdMultiPlyChrSelectGC::run_state_22() {
    if (this->b_slot->get_state() <= CHR_SEL_B_SLOT_STATE_NO_CARD) {
        TAdMultiPlyChrSelectGC::reset_slot_selections();
        player_plate->set_state_ready();
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
        return;
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_SAVE_DONE) {
        this->state = MULTI_PLY_CHR_SELECT_STATE_RETURN_WAIT_SLOT_B_SAVE;
        this->b_slot->set_state(CHR_SEL_B_SLOT_STATE_START_SAVE);
        return;
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_SAVE_FAILED) {
        if (this->moving_notice != NULL) {
            this->moving_notice->queue_destruction();
            this->moving_notice = NULL;
        }
        {
            TAdChrMoveEffectGC *effect = TAdMultiPlyChrSelectGC::get_global_state();
            if (effect != NULL) {
                effect->clear_entries();
            }
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_RETURN_SLOT_A_SAVE_FAILED;
    }
}

void TAdMultiPlyChrSelectGC::run_state_23() {
    if (this->b_slot->get_state() > CHR_SEL_B_SLOT_STATE_NO_CARD) {
        if (!test_pressed_buttons_packed(&controller_physical_port_bank.controllers[player_plate->get_instance()],
                                         BUTTON_B)) {
            return;
        }
    }
    {
        TAdMultiPlyChrSelectGC::reset_slot_selections();
        player_plate->set_state_ready();
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
    }
}

void TAdMultiPlyChrSelectGC::handle_cancel_state() {
    if (this->b_slot->get_state() <= CHR_SEL_B_SLOT_STATE_NO_CARD) {
        if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
            TAdMultiPlyChrSelectGC::reset_slot_selections();
        }
        player_plate->set_state_ready();
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
        return;
    }
    if (this->b_slot->get_state() == CHR_SEL_B_SLOT_STATE_SAVE_FINISHED) {
        this->move_requested = 0;
        this->move_finished = 1;
        player_plate->set_state_ready();
        if (this->a_slot != NULL) {
            this->a_slot->queue_destruction();
            this->a_slot = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW;
    }
}

void TAdMultiPlyChrSelectGC::update_confirm_start() {
    s32 ready_count;
    s32 selected_count;

    if (!game_start->is_active() && (TAdMultiPlyChrSelectGC::count_selected_slots() > 1) &&
        is_multiplayer_character_slot_selected(0)) {
        ready_count = TAdMultiPlyChrSelectGC::count_ready();
        selected_count = TAdMultiPlyChrSelectGC::count_selected_slots();
        if (selected_count != ready_count) {
            game_start->create_effects();
        }
    }
    player_plate->set_state_ready();
    this->state = MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT;
}

void TAdMultiPlyChrSelectGC::update_idle_timer() {
    s32 frames;
    TAdPlyPltAnimCtrlGC *plates;
    frames = this->state_frames + 1;
    this->state_frames = frames;
    if (((f32)frames > 4.5f) && (plates = TAdMultiPlyChrSelectGC::get_selected_slot()) != NULL &&
        !plates->is_plate_animation_running()) {
        this->state = this->next_state;
    }
}

void TAdMultiPlyChrSelectGC::run_state_27() {
    TAdMultiPlyChrSelectGC::reset_slot_selections();
    switch (this->mode) {
    case MULTI_PLY_CHR_SELECT_MODE_SELECT:
        if (TAdMultiPlyChrSelectGC::get_chr_select_state() != 0) {
            TAdMultiChgGameModeGC::open_multi_chg_game_mode_scene();
            return;
        }
        TAdMultiChgGameModeGC::open_select_game_mode_scene();
        return;
    case MULTI_PLY_CHR_SELECT_MODE_SAVE:
        TAdMultiChgGameModeGC::open_time_set_scene();
        return;
    case MULTI_PLY_CHR_SELECT_MODE_CHANGE:
        TAdMultiChgGameModeGC::open_multi_chg_game_mode_scene();
        return;
    }
}

void TAdMultiPlyChrSelectGC::run_state_28() {
    multi_chr_select_serial_access_state = TAdEnterSerialAccessGC::get_serial_seed();
    switch (exit_action) {
    case MULTI_PLY_CHR_SELECT_EXIT_NONE:
        break;
    case MULTI_PLY_CHR_SELECT_EXIT_OPENING_MOVIE:
        set_opening_movie_purpose(1);
        request_main_phase(MAIN_PHASE_OPENING_MOVIE);
        break;
    case MULTI_PLY_CHR_SELECT_EXIT_CONFIRM:
        collect_player_slots();
        TAdMultiChgGameModeGC::open_multi_confirm_scene();
        break;
    }
}

void TAdMultiPlyChrSelectGC::close_and_reset() {
    if (this->moving_notice != NULL) {
        this->moving_notice->close();
        this->moving_notice = NULL;
    }
    if (this->yes_no_dialog != NULL) {
        this->yes_no_dialog->close();
        this->yes_no_dialog = NULL;
    }
    player_plate->reset_cursor_state();
    if (this->select_cursor != NULL) {
        this->select_cursor->disallow_rendering();
    }
    player_preview->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
    guide->set_line(0, "");
    guide->set_line(1, "");
    this->last_card_slot = -1;
    if (!this->b_slot->is_state_closing() &&
        test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->next_state = MULTI_PLY_CHR_SELECT_STATE_BACK;
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_PLATE_ANIMATION;
        return;
    }
    if ((this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_READY) &&
        (this->b_slot->get_state() == CHR_SEL_B_SLOT_STATE_READY)) {
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_ADD_SLOT_POSITIONS;
    }
}

void TAdMultiPlyChrSelectGC::run_state_30() {
    player_preview->set_index_and_close_status(CHR_SEL_PLAYER_LAYOUT_LOADED_CENTER);
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->next_state = MULTI_PLY_CHR_SELECT_STATE_BACK;
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_PLATE_ANIMATION;
        return;
    }
    if (this->b_slot->get_state() < CHR_SEL_B_SLOT_STATE_READY) {
        if (this->a_slot->get_state() < CHR_SEL_A_SLOT_STATE_READY) {
            this->swap_search = 0;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS;
        return;
    }
    player_plate->reset_cursor_state();
    player_plate->add_slot_position(&multi_chr_select_character_slot_positions[0], 1);
    player_plate->add_slot_position(&multi_chr_select_character_slot_positions[1], 1);
    player_plate->add_slot_position(&multi_chr_select_character_slot_positions[2], 1);
    player_plate->add_slot_position(&multi_chr_select_item_rect_table[0], 2);
    player_plate->add_slot_position(&multi_chr_select_item_rect_table[1], 2);
    player_plate->add_slot_position(&multi_chr_select_item_rect_table[2], 2);
    player_plate->add_slot_position(&multi_chr_select_item_rect_table[3], 2);
    this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_FIND_CHARACTER;
}

void TAdMultiPlyChrSelectGC::run_state_31() {
    u32 i;
    s32 k;
    if (this->moving_notice != NULL) {
        this->moving_notice->close();
        this->moving_notice = NULL;
    }
    if (this->full_notice != NULL) {
        this->full_notice->close();
        this->full_notice = NULL;
    }
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[player_plate->get_instance()],
                                    BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->next_state = MULTI_PLY_CHR_SELECT_STATE_BACK;
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_PLATE_ANIMATION;
        return;
    }
    if (this->b_slot->get_state() < CHR_SEL_B_SLOT_STATE_READY) {
        if (this->a_slot->get_state() < CHR_SEL_A_SLOT_STATE_READY) {
            this->swap_search = 0U;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS;
        return;
    }
    for (i = this->swap_search; i < 3; i++) {
        k = i + 4;
        this->swap_slot = k;
        load_tables(k);
        if (TAdSinglePlyChrSelectGC::is_slot_active(k)) {
            player_preview->request_state(CHR_SEL_PLAYER_STATE_LOAD + 1);
            if (this->select_cursor != NULL) {
                this->select_cursor->allow_rendering();
            }
            this->select_cursor->reset_entries();
            this->select_cursor->append_entry(&multi_chr_select_character_slot_positions[i]);
            this->select_cursor->lock_navigation();
            this->swap_search = i;
            this->yes_no_dialog = create_yes_no_dialog();
            this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_RETURN_PROMPT;
            return;
        }
    }
    this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_LEAVE;
}

void TAdMultiPlyChrSelectGC::update_input_state() {
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        if (this->yes_no_dialog != NULL) {
            this->yes_no_dialog->close();
            this->yes_no_dialog = NULL;
        }
        this->swap_search++;
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_FIND_CHARACTER;
        return;
    }
    if (this->b_slot->get_state() < CHR_SEL_B_SLOT_STATE_READY) {
        if (this->a_slot->get_state() < CHR_SEL_A_SLOT_STATE_READY) {
            this->swap_search = 0;
        }
        if (this->yes_no_dialog != NULL) {
            this->yes_no_dialog->close();
            this->yes_no_dialog = NULL;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS;
        return;
    }
    if (this->yes_no_dialog->is_child_visible()) {
        switch (this->yes_no_dialog->get_selected_value()) {
        case 0:
            this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_FIND_SLOT;
            return;
        case 1:
            if (this->yes_no_dialog != NULL) {
                this->yes_no_dialog->close();
                this->yes_no_dialog = NULL;
            }
            this->swap_search++;
            this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_FIND_CHARACTER;
            break;
        }
    }
}

void TAdMultiPlyChrSelectGC::run_state_33() {
    static const NJS_POINT2 moving_notice_position = { 225.0f, 132.0f };
    static const NJS_POINT2 full_notice_position = { 225.0f, 132.0f };
    u32 slot_index;
    TAdChrMoveEffectGC *effect;
    if (this->yes_no_dialog != NULL) {
        this->yes_no_dialog->close();
        this->yes_no_dialog = NULL;
    }
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->next_state = MULTI_PLY_CHR_SELECT_STATE_BACK;
        this->state = MULTI_PLY_CHR_SELECT_STATE_WAIT_PLATE_ANIMATION;
        return;
    }
    if (this->b_slot->get_state() < CHR_SEL_B_SLOT_STATE_READY) {
        if (this->a_slot->get_state() < CHR_SEL_A_SLOT_STATE_READY) {
            this->swap_search = 0;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS;
        return;
    }
    for (slot_index = 0U; slot_index < 4U; slot_index++) {
        if (TAdSinglePlyChrSelectGC::swap_characters(slot_index, this->swap_slot) != 0) {
            if (this->full_notice != NULL) {
                this->full_notice->close();
                this->full_notice = NULL;
            }
            effect = TAdMultiPlyChrSelectGC::get_global_state();
            if (effect != NULL) {
                effect->setup_move_effect_params(this->swap_slot - 4, slot_index + 3);
            }
            load_tables(this->swap_slot);
            player_preview->set_status_value(slot_index);
            this->moving_notice = create_moving_notice(&moving_notice_position);
            player_preview->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
            this->a_slot->set_state(CHR_SEL_A_SLOT_STATE_START_CHECKED_SAVE);
            this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_A_SAVE;
            return;
        }
    }
    player_preview->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
    if (this->full_notice == NULL) {
        this->full_notice = create_full_notice(&full_notice_position);
    }
    this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_ORIGINAL_MISSING_NOTICE;
}

void TAdMultiPlyChrSelectGC::handle_input() {
    ControllerInputContext *context;

    if (this->yes_no_dialog != NULL) {
        this->yes_no_dialog->close();
        this->yes_no_dialog = NULL;
    }
    if (this->b_slot->get_state() < CHR_SEL_B_SLOT_STATE_READY) {
        if (this->a_slot->get_state() < CHR_SEL_A_SLOT_STATE_READY) {
            this->swap_search = 0;
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS;
        return;
    }
    context = &controller_physical_port_bank.controllers[0];
    if (test_pressed_buttons_packed(context, BUTTON_A) || test_pressed_buttons_packed(context, BUTTON_B)) {
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_FIND_CHARACTER;
    }
}

void TAdMultiPlyChrSelectGC::run_state_35() {
    if (this->b_slot->get_state() < CHR_SEL_B_SLOT_STATE_READY) {
        if (this->a_slot->get_state() < CHR_SEL_A_SLOT_STATE_READY) {
            this->swap_search = 0;
        }
        {
            TAdChrMoveEffectGC *effect = TAdMultiPlyChrSelectGC::get_global_state();
            if (effect != NULL) {
                effect->clear_entries();
            }
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS;
        return;
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_SAVE_DONE) {
        this->b_slot->set_state(CHR_SEL_B_SLOT_STATE_START_SAVE);
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_B_SAVE;
        return;
    }
    if (this->a_slot->get_state() == CHR_SEL_A_SLOT_STATE_SAVE_FAILED) {
        if (this->moving_notice != NULL) {
            this->moving_notice->queue_destruction();
            this->moving_notice = NULL;
        }
        {
            TAdChrMoveEffectGC *effect = TAdMultiPlyChrSelectGC::get_global_state();
            if (effect != NULL) {
                effect->clear_entries();
            }
        }
        player_plate->reset_cursor_state();
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_SLOT_A_SAVE_FAILED;
    }
}

void TAdMultiPlyChrSelectGC::check_cancel_input() {
    if ((this->b_slot->get_state() < CHR_SEL_B_SLOT_STATE_READY) ||
        test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B)) {
        TAdPlayerLoadGC::set_state(1);
        this->swap_search = 0;
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS;
    }
}

void TAdMultiPlyChrSelectGC::run_state_37() {
    if (this->confirm_window != NULL) {
        this->confirm_window->queue_destruction();
        this->confirm_window = NULL;
    }
    if (this->b_slot->get_state() < CHR_SEL_B_SLOT_STATE_READY) {
        if (this->a_slot->get_state() < CHR_SEL_A_SLOT_STATE_READY) {
            this->swap_search = 0;
        }
        {
            TAdChrMoveEffectGC *effect = TAdMultiPlyChrSelectGC::get_global_state();
            if (effect != NULL) {
                effect->clear_entries();
            }
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS;
        return;
    }
    if (this->b_slot->get_state() == CHR_SEL_B_SLOT_STATE_SAVE_FINISHED) {
        {
            TAdChrMoveEffectGC *effect = TAdMultiPlyChrSelectGC::get_global_state();
            if (effect != NULL) {
                effect->clear_entries();
            }
        }
        this->state = MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS;
        this->a_slot->set_state(CHR_SEL_A_SLOT_STATE_NO_CARD);
        this->b_slot->set_state(CHR_SEL_B_SLOT_STATE_NO_CARD);
    }
}

void TAdMultiPlyChrSelectGC::request_scene_change() {
    TAdMultiChgGameModeGC::open_time_set_scene();
}

s32 TAdMultiPlyChrSelectGC::cursor_to_card_index(s32 cursor) {
    switch (cursor) {
    case 0:
    case 2:
        return this->player_plate->get_active_card_slot();
    case 1:
        return this->player_plate->get_active_card_slot() + 4;
    default:
        return -1;
    }
}

u8 *TAdMultiPlyChrSelectGC::format_player_number_text(s32 player_number) {
    memset(player_number_text_buffer, 0, sizeof(player_number_text_buffer));
    sprintf((char *)player_number_text_buffer,
            get_localized_text_entry(TEXT_GROUP_MULTI_CHARACTER_SELECT,
                                     TEXT_MULTI_CHARACTER_SELECT_SELECT_PLAYER_CHARACTER),
            player_number + 1);
    return player_number_text_buffer;
}

void TAdMultiPlyChrSelectGC::update_guide_text(s32 cursor) {
    if (guide != NULL) {
        switch (cursor) {
        case -1:
            if (TAdMultiPlyChrSelectGC::count_selected_slots() == TAdMultiPlyChrSelectGC::count_ready()) {
                guide->set_line(0, "");
                guide->set_line(1, "");
                return;
            }
            guide->set_line(0, reinterpret_cast<const char *>(
                                   this->format_player_number_text(TAdMultiPlyChrSelectGC::get_clamped_cursor())));
            guide->set_line(1, "");
            break;
        default:
            if (TAdMultiPlyChrSelectGC::count_selected_slots() == TAdMultiPlyChrSelectGC::count_ready()) {
                guide->set_line(0, "");
                guide->set_line(1, "");
                return;
            }
            guide->set_line(0, reinterpret_cast<const char *>(this->format_player_number_text(cursor)));
            guide->set_line(1, "");
            break;
        }
    }
}

s32 TAdMultiPlyChrSelectGC::get_state_result() {
    s32 instance;

    instance = -1;
    switch (this->state) {
    case MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW:
        instance = 0;
        break;
    case MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW:
        instance = player_plate->get_instance();
        break;
    case MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS:
        instance = 0;
        break;
    }
    return instance;
}

void TAdMultiPlyChrSelectGC::collect_player_slots() {
    CharacterSelectionRequest request;
    u32 i;
    request.count = TAdMultiPlyChrSelectGC::count_selected_slots();
    for (i = 0; i < ARRAY_COUNT(request.card_slots); i++) {
        if (is_multiplayer_character_slot_selected(i)) {
            request.card_slots[i] = TAdMultiPlyChrSelectGC::get_multiplayer_character_slot(i);
            request.player_ids[i] = i;
        } else {
            request.card_slots[i] = -1;
            request.player_ids[i] = -1;
        }
    }
    copy_selected_characters(&request);
}

TWindowMenu *TAdMultiPlyChrSelectGC::create_choice_menu() {
    static const NJS_POINT2 choice_menu_position = { 397.0f, 132.0f };
    TWindowMenu *menu = create_window_menu(&choice_menu_position, 4, TAdMultiPlyChrSelectGC::get_clamped_cursor());
    menu->add_text_entry(
        get_localized_text_entry(TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_PLAY_WITH_THIS), 6,
        MULTI_CHR_MENU_CHOICE_PLAY);
    menu->add_text_entry(
        get_localized_text_entry(TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_RETURN_TO_SLOT_B), 6,
        MULTI_CHR_MENU_CHOICE_RETURN_TO_SLOT_B);
    menu->add_text_entry(
        get_localized_text_entry(TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_DELETE), 6,
        MULTI_CHR_MENU_CHOICE_DELETE);
    menu->add_text_entry(
        get_localized_text_entry(TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_CANCEL), 6,
        MULTI_CHR_MENU_CHOICE_CANCEL);
    menu->update_layout_height(224.0f);
    menu->set_selected_index(0);
    menu->align_menu_entry_positions();
    return menu;
}

TWindowMenu *TAdMultiPlyChrSelectGC::create_moving_notice(const NJS_POINT2 *desc) {
    TWindowMenu *menu = create_window_menu_default(desc, 1);
    menu->add_text_entry(
        get_localized_text_entry(TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_TRANSFERRING_DATA),
        0x21, 0);
    menu->disable_input();
    menu->set_status_flag_80();
    menu->calc_layout_height(190.0f);
    return menu;
}

TWindowMenu *TAdMultiPlyChrSelectGC::create_full_notice(const NJS_POINT2 *desc) {
    TWindowMenu *menu = create_window_menu_default(desc, 1);
    menu->add_text_entry(
        get_localized_text_entry(TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_ORIGINAL_NOT_IN_SLOT_B),
        0x21, 0);
    menu->disable_input();
    menu->set_status_flag_80();
    menu->calc_layout_height(190.0f);
    return menu;
}

TWindowMessageYesNo *TAdMultiPlyChrSelectGC::create_confirm_window(s32 slot) {
    static const NJS_POINT2 confirm_window_position = { 225.0f, 132.0f };
    TWindowMessageYesNo *window = TWindowMessageYesNo::create(this, slot, 0, 0);
    window->open_yes_no_prompt_with_text(
        get_localized_text_entry(TEXT_GROUP_MULTI_CHARACTER_SELECT, TEXT_MULTI_CHARACTER_SELECT_MOVE_CHARACTER_PROMPT),
        &confirm_window_position, 196.0f);
    window->set_menu_selected_index(1);
    return window;
}

TWindowMessageYesNo *TAdMultiPlyChrSelectGC::create_yes_no_dialog() {
    static const NJS_POINT2 yes_no_dialog_position = { 225.0f, 132.0f };
    TWindowMessageYesNo *window = TWindowMessageYesNo::create(this, TAdMultiPlyChrSelectGC::get_clamped_cursor(), 0, 0);
    window->open_yes_no_prompt_with_text(
        get_localized_text_entry(TEXT_GROUP_MULTI_CHARACTER_SELECT,
                                 TEXT_MULTI_CHARACTER_SELECT_MOVE_TO_ORIGINAL_CARD_PROMPT),
        &yes_no_dialog_position, 196.0f);
    window->set_menu_selected_index(1);
    return window;
}

TWindowMessageYesNo *TAdMultiPlyChrSelectGC::create_delete_prompt() {
    static const NJS_POINT2 delete_prompt_position = { 407.0f, 172.0f };
    TWindowMessageYesNo *window = TWindowMessageYesNo::create(this, TAdMultiPlyChrSelectGC::get_clamped_cursor(), 0, 0);
    window->open_yes_no_prompt_with_text(get_localized_text_entry(TEXT_GROUP_MULTI_CHARACTER_SELECT,
                                                                  TEXT_MULTI_CHARACTER_SELECT_TEMPORARY_DELETE_PROMPT),
                                         &delete_prompt_position, 209.0f);
    window->set_menu_selected_index(1);
    return window;
}

void TAdMultiPlyChrSelectGC::render() {
    if (TMainTask::get_render_pass() == 1)
        return;
}
