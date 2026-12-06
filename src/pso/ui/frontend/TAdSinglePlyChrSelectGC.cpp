#include "pso/system/vector.h"
#include "pso/ui/frontend/TAdTitleTexGC.h"
#include "pso/ui/frontend/TAdTitleGC.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdGuideTxtGC.h"
#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "types.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/frontend/TAdFadeGC.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/OpeningMovie.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/system/SoundEffect.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/frontend/TAdChrSelPlayerGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/player/TPlyCharData.h"
#include "pso/system/task/TObject.h"
#include "pso/math/TMath.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/frontend/TAdMultiSelGameModeGC.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "pso/system/TextGroup.h"

const vec2f single_chr_select_item_rect_table[4] = {
    { 131.0f, 182.0f },
    { 131.0f, 225.0f },
    { 131.0f, 268.0f },
    { 131.0f, 311.0f },
};
const vec2f single_chr_select_cursor_size = { 180.0f, 38.0f };
const NJS_POINT2 single_chr_select_message_pos = { 432.0f, 172.0f };
const NJS_POINT2 single_chr_select_yes_no_pos = { 91.0f, 160.0f };
const NJS_POINT2 single_chr_select_menu_pos = { 428.0f, 132.0f };
const NJS_POINT2 single_chr_select_slot_message_pos = { 428.0f, 132.0f };

const char *TAdSinglePlyChrSelectGC::class_name = "TAdSinglePlyChrSelectGC";
const TitleTexPositions single_chr_select_position_table = {
    { { 156.0f, 421.0f }, { 299.0f, 421.0f }, { 432.0f, 421.0f } }
};

typedef void (TAdSinglePlyChrSelectGC::*StateHandler)();

void set_title_tex_positions(TAdTitleTexGC *title, const NJS_POINT2 *first, const NJS_POINT2 *second,
                             const NJS_POINT2 *third) {
    copy_vec2(&title->rest_pos[0], const_cast<NJS_POINT2 *>(first));
    copy_vec2(&title->rest_pos[1], const_cast<NJS_POINT2 *>(second));
    copy_vec2(&title->rest_pos[2], const_cast<NJS_POINT2 *>(third));
}

void TAdChrSelPlayerGC::request_state(s32 value) {
    pending_state = value;
}

void TAdChrSelASlotGC::set_state(TAdChrSelASlotGC_state value) {
    state = value;
}

TAdChrSelASlotGC_state TAdChrSelASlotGC::get_state() {
    return state;
}

void TAdSelectCurGC::set_selection_state(TAdSelectCurGC_command v) {
    pending_command = v;
}

#pragma push
// pool_data off: the cursor rects and the title positions are each reached with their own lis/addi.
#pragma pool_data off

TAdSinglePlyChrSelectGC::TAdSinglePlyChrSelectGC(TObject *parent) : TObject(parent) {
    m_name = TAdSinglePlyChrSelectGC::class_name;
    clear_members();
    new TAdBackGC(this);
    new TAdBackTxtGC(this);
    new TAdTitleGC(this, 0);
    slot_window = TAdMultiPlyChrSelectGC::get_or_create_slot_window(this, CHR_SEL_A_SLOT_MODE_PLATE_A);
    player = TAdMultiPlyChrSelectGC::get_or_create_player(this, CHR_SEL_PLAYER_LAYOUT_LOADED_SIDE, -1, 0);
    guide = new TAdGuideTxtGC(this);
    cursor = new TAdSelectCurGC(this, reinterpret_cast<const NJS_POINT2 *>(single_chr_select_item_rect_table),
                                reinterpret_cast<const NJS_POINT2 *>(&single_chr_select_cursor_size));
    TAdTitleTexGC *title_tex = new TAdTitleTexGC(this);
    TitleTexPositions t = single_chr_select_position_table;
    set_title_tex_positions(title_tex, &t.p[0], &t.p[1], &t.p[2]);
}

#pragma pop

TAdSinglePlyChrSelectGC::~TAdSinglePlyChrSelectGC() {
    if (this->chr_menu != NULL) {
        this->chr_menu->queue_destruction();
        this->chr_menu = NULL;
    }
    if (this->card_check_message != NULL) {
        this->card_check_message->queue_destruction();
        this->card_check_message = NULL;
    }
    if (this->card_load_message != NULL) {
        this->card_load_message->queue_destruction();
        this->card_load_message = NULL;
    }
    if (this->create_character_prompt != NULL) {
        this->create_character_prompt->queue_destruction();
        this->create_character_prompt = NULL;
    }
    if (this->yes_no_prompt != NULL) {
        this->yes_no_prompt->queue_destruction();
        this->yes_no_prompt = NULL;
    }
}

void TAdSinglePlyChrSelectGC::clear_members() {
    this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
    this->prev_state = this->state;
    this->cursor = NULL;
    this->player = NULL;
    this->fade_task = NULL;
    this->guide = NULL;
    this->chr_menu = NULL;
    this->create_character_prompt = NULL;
    this->yes_no_prompt = NULL;
    this->meseta_prompt = NULL;
    this->replace_prompt = NULL;
    this->card_check_message = NULL;
    this->card_load_message = NULL;
    this->state_timer = -1;
    this->last_cursor_index = -1;
    this->menu_choice = -1;
}

s32 TAdSinglePlyChrSelectGC::can_pay_fee() {
    player_stats stats = TAdSinglePlyChrSelectGC::get_char_index(0xFFFF)->m_stats;
    if (stats.meseta >= 10000) {
        return 1;
    }
    return 0;
}

void TAdSinglePlyChrSelectGC::run_task() {
    TAdMultiChgGameModeGC::set_default_camera();
    static StateHandler tbl[SINGLE_CHR_SELECT_STATE_COUNT] = {
        &TAdSinglePlyChrSelectGC::cleanup,
        &TAdSinglePlyChrSelectGC::run_state_1,
        &TAdSinglePlyChrSelectGC::run_state_2,
        &TAdSinglePlyChrSelectGC::run_state_3,
        &TAdSinglePlyChrSelectGC::run_state_4,
        &TAdSinglePlyChrSelectGC::handle_slot_selection,
        &TAdSinglePlyChrSelectGC::handle_menu_selection,
        &TAdSinglePlyChrSelectGC::update,
        &TAdSinglePlyChrSelectGC::update_card_input,
        &TAdSinglePlyChrSelectGC::handle_card_select2,
        &TAdSinglePlyChrSelectGC::handle_card_select,
        &TAdSinglePlyChrSelectGC::close_and_change_scene,
        &TAdSinglePlyChrSelectGC::finish_character_selection_transition,
    };
    (this->*tbl[state])();
    if (state != prev_state) {
        state_timer = 0;
    }
    prev_state = state;
}

void TAdSinglePlyChrSelectGC::cleanup() {
    this->cursor->reset_entries();
    player->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
    this->guide->set_line(0, "");
    this->guide->set_line(1, "");
    this->last_cursor_index = -1;
    if (this->chr_menu != NULL) {
        this->chr_menu->close();
        this->chr_menu = NULL;
    }
    if (this->create_character_prompt != NULL) {
        this->create_character_prompt->close();
        this->create_character_prompt = NULL;
    }
    if (this->yes_no_prompt != NULL) {
        this->yes_no_prompt->close();
        this->yes_no_prompt = NULL;
    }
    if (this->meseta_prompt != NULL) {
        this->meseta_prompt->close();
        this->meseta_prompt = NULL;
    }
    if (this->replace_prompt != NULL) {
        this->replace_prompt->close();
        this->replace_prompt = NULL;
    }
    if (this->card_check_message != NULL) {
        this->card_check_message->close();
        this->card_check_message = NULL;
    }
    if (this->card_load_message != NULL) {
        this->card_load_message->close();
        this->card_load_message = NULL;
    }
    if (this->fade_task != NULL) {
        this->fade_task->queue_destruction();
        this->fade_task = NULL;
    }
    if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state = SINGLE_CHR_SELECT_STATE_BACK;
        return;
    }
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_READY) {
        this->guide->set_line(
            0, reinterpret_cast<const char *>(get_localized_text_entry(TEXT_GROUP_SINGLE_CHARACTER_SELECT,
                                                                       TEXT_SINGLE_CHARACTER_SELECT_SELECT_CHARACTER)));
        this->guide->set_line(1, "");
        this->state = SINGLE_CHR_SELECT_STATE_CHECK_GUILD_CARD_FILE;
    }
}

void TAdSinglePlyChrSelectGC::run_state_1() {
    s32 frames;
    if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state = SINGLE_CHR_SELECT_STATE_BACK;
        return;
    }
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        if (this->card_check_message != NULL) {
            this->card_check_message->close();
            this->card_check_message = NULL;
        }
        this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
        return;
    }
    if (poll_memcard_result(0) == 0) {
        if ((u32)TAdPlayerLoadGC::find_card_file(0, pso_guildcard_card_filename.filename) !=
            (u32)MEMCARD_RESULT_FILE_CORRUPT) {
            if (this->card_check_message != NULL) {
                this->card_check_message->close();
                this->card_check_message = NULL;
            }
            this->state = SINGLE_CHR_SELECT_STATE_LOAD_GUILD_CARD_FILE;
            return;
        }
        frames = this->state_timer + 1;
        this->state_timer = frames;
        if ((frames > 10) && (this->card_check_message == NULL)) {
            this->card_check_message = this->slot_window->create_slot_message_window(
                0, TEXT_CHARACTER_CARD_ERRORS_GUILD_CARD_FILE_CORRUPT_SLOT_A);
        }
    }
}

void TAdSinglePlyChrSelectGC::run_state_2() {
    s32 frames;
    if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state = SINGLE_CHR_SELECT_STATE_BACK;
        return;
    }
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        if (this->card_load_message != NULL) {
            this->card_load_message->close();
            this->card_load_message = NULL;
        }
        this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
        return;
    }
    if (poll_memcard_result(0) == 0) {
        if (TAdPlayerLoadGC::find_card_file(0, pso_guildcard_card_filename.filename) == MEMCARD_RESULT_OK) {
            if (this->card_load_message != NULL) {
                this->card_load_message->close();
                this->card_load_message = NULL;
            }
            load_guild_card_save();
            this->state = SINGLE_CHR_SELECT_STATE_WAIT_GUILD_CARD_LOAD;
            return;
        }
        frames = this->state_timer + 1;
        this->state_timer = frames;
        if ((frames > 10) && (this->card_load_message == NULL)) {
            this->card_load_message =
                this->slot_window->create_slot_message_window(0, TEXT_CHARACTER_CARD_ERRORS_NO_GUILD_CARD_FILE_SLOT_A);
        }
    }
}

void TAdSinglePlyChrSelectGC::run_state_3() {
    if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state = SINGLE_CHR_SELECT_STATE_BACK;
        return;
    }
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        if (this->card_load_message != NULL) {
            this->card_load_message->close();
            this->card_load_message = NULL;
        }
        this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
        return;
    }
    if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        this->state = SINGLE_CHR_SELECT_STATE_ADD_CURSOR_ENTRIES;
    }
}

void TAdSinglePlyChrSelectGC::run_state_4() {
    if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state = SINGLE_CHR_SELECT_STATE_BACK;
        return;
    }
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
        return;
    }
    this->cursor->append_entry(&single_chr_select_item_rect_table[0]);
    this->cursor->append_entry(&single_chr_select_item_rect_table[1]);
    this->cursor->append_entry(&single_chr_select_item_rect_table[2]);
    this->cursor->append_entry(&single_chr_select_item_rect_table[3]);
    this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
}

#pragma push
// pool_data off: each window position is reached with its own lis/addi.
#pragma pool_data off

void TAdSinglePlyChrSelectGC::handle_slot_selection() {
    s32 flag_notice_shown;
    if (this->chr_menu != NULL) {
        ((TWindowBase *)(*(void **)&this->chr_menu))->close();
        this->chr_menu = NULL;
    }
    if (this->create_character_prompt != NULL) {
        ((TWindowMessageYesNo *)(*(void **)&this->create_character_prompt))->close();
        this->create_character_prompt = NULL;
    }
    if (this->yes_no_prompt != NULL) {
        ((TWindowMessageYesNo *)(*(void **)&this->yes_no_prompt))->close();
        this->yes_no_prompt = NULL;
    }
    if (this->replace_prompt != NULL) {
        ((TWindowMessageYesNo *)(*(void **)&this->replace_prompt))->close();
        this->replace_prompt = NULL;
    }
    if (this->meseta_prompt != NULL) {
        ((TWindowMessageYesNo *)(*(void **)&this->meseta_prompt))->close();
        this->meseta_prompt = NULL;
    }
    if (this->fade_task != NULL) {
        this->fade_task->queue_destruction();
        this->fade_task = NULL;
    }
    if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B) ||
        test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state = SINGLE_CHR_SELECT_STATE_BACK;
        return;
    }
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
        return;
    }
    flag_notice_shown = 0;
    if (this->last_cursor_index != this->cursor->selection_index()) {
        player->request_state(CHR_SEL_PLAYER_STATE_NONE + 1);
        if (get_card_slot_summary(this->cursor->selection_index()) != NULL) {
            load_tables(cursor->selection_index());
            player->request_state(CHR_SEL_PLAYER_STATE_LOAD + 1);
            if (TAdSinglePlyChrSelectGC::check_flag(1) != 0U) {
                flag_notice_shown = 1;
                this->guide->set_line(
                    0, reinterpret_cast<const char *>(get_localized_text_entry(
                           TEXT_GROUP_SINGLE_CHARACTER_SELECT, TEXT_SINGLE_CHARACTER_SELECT_NOT_CLOSED_NORMALLY)));
                this->guide->set_line(
                    1, reinterpret_cast<const char *>(get_localized_text_entry(
                           TEXT_GROUP_SINGLE_CHARACTER_SELECT, TEXT_SINGLE_CHARACTER_SELECT_ITEM_DATA_ELIMINATED)));
            }
        }
        if (flag_notice_shown == 0) {
            this->guide->set_line(
                0, reinterpret_cast<const char *>(get_localized_text_entry(
                       TEXT_GROUP_SINGLE_CHARACTER_SELECT, TEXT_SINGLE_CHARACTER_SELECT_SELECT_CHARACTER)));
            this->guide->set_line(1, "");
        }
        this->last_cursor_index = cursor->selection_index();
    }
    if (cursor->confirmation_result() == 1) {
        load_tables(cursor->selection_index());
        if (TAdSinglePlyChrSelectGC::is_slot_active(cursor->selection_index())) {
            if (this->slot_window->is_character_transferred((u32)(this->cursor->selection_index())) != 0) {
                this->fade_task = new TAdFadeGC(tl_fade, TAD_FADE_MODE_WIPE);
                this->yes_no_prompt =
                    this->slot_window->open_yes_no_window((NJS_POINT2 *)&single_chr_select_yes_no_pos, 0);
                this->state = SINGLE_CHR_SELECT_STATE_TRANSFERRED_PROMPT;
                return;
            }
            this->chr_menu = create_chr_warp((NJS_POINT2 *)&single_chr_select_menu_pos);
            this->state = SINGLE_CHR_SELECT_STATE_CHARACTER_MENU;
            return;
        }
        this->create_character_prompt =
            this->slot_window->open_create_character_prompt((NJS_POINT2 *)&single_chr_select_slot_message_pos);
        this->state = SINGLE_CHR_SELECT_STATE_CREATE_CHARACTER_PROMPT;
    }
}

#pragma pop

void TAdSinglePlyChrSelectGC::handle_menu_selection() {
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
        return;
    }
    if (this->chr_menu->is_decided()) {
        this->menu_choice = this->chr_menu->get_selected_value();
        switch (this->menu_choice) {
        case SINGLE_CHR_MENU_CHOICE_CONFIRM:
            this->state = SINGLE_CHR_SELECT_STATE_LEAVE;
            return;
        case SINGLE_CHR_MENU_CHOICE_DRESSING_ROOM:
            this->chr_menu->open();
            this->meseta_prompt =
                this->slot_window->create_format_message_window((NJS_POINT2 *)&single_chr_select_message_pos, 0);
            this->state = SINGLE_CHR_SELECT_STATE_MESETA_PROMPT;
            return;
        case SINGLE_CHR_MENU_CHOICE_CANCEL:
            this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
            return;
        case SINGLE_CHR_MENU_CHOICE_RECREATE:
            this->chr_menu->open();
            this->replace_prompt =
                this->slot_window->open_replace_character_prompt((NJS_POINT2 *)&single_chr_select_message_pos, 0);
            this->state = SINGLE_CHR_SELECT_STATE_REPLACE_PROMPT;
            return;
        }
    } else if (this->chr_menu->is_cancelled()) {
        this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
        this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
    }
}

void TAdSinglePlyChrSelectGC::update() {
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
        return;
    }
    if (this->yes_no_prompt->is_child_visible()) {
        switch (this->yes_no_prompt->get_selected_value()) {
        case 0:
            TAdSinglePlyChrSelectGC::clear_entry(cursor->selection_index());
            this->slot_window->get_state();
            this->slot_window->set_state(CHR_SEL_A_SLOT_STATE_START_SAVE);
            this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
            return;
        case 1:
            this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
            return;
        }
    } else if (this->yes_no_prompt->is_cancelled()) {
        this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
        this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
    }
}

void TAdSinglePlyChrSelectGC::update_card_input() {
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
        return;
    }
    if (this->create_character_prompt->is_child_visible()) {
        switch (this->create_character_prompt->get_selected_value()) {
        case 0:
            this->menu_choice = SINGLE_CHR_MENU_CHOICE_RECREATE;
            this->state = SINGLE_CHR_SELECT_STATE_LEAVE;
            return;
        case 1:
            this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
            return;
        }
    } else if (this->create_character_prompt->is_cancelled()) {
        this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
        this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
    }
}

void TAdSinglePlyChrSelectGC::handle_card_select2() {
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
        return;
    }
    if (this->meseta_prompt->is_child_visible()) {
        switch (this->meseta_prompt->get_selected_value()) {
        case 0:
            this->menu_choice = SINGLE_CHR_MENU_CHOICE_DRESSING_ROOM;
            this->state = SINGLE_CHR_SELECT_STATE_LEAVE;
            return;
        case 1:
            this->chr_menu->clear_transition_flag();
            this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
            return;
        }
    } else if (this->meseta_prompt->is_cancelled()) {
        this->chr_menu->clear_transition_flag();
        this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
        this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
    }
}

void TAdSinglePlyChrSelectGC::handle_card_select() {
    if (this->slot_window->get_state() == CHR_SEL_A_SLOT_STATE_NO_CARD) {
        this->state = SINGLE_CHR_SELECT_STATE_WAIT_SLOT_WINDOW;
        return;
    }
    if (this->replace_prompt->is_child_visible()) {
        switch (this->replace_prompt->get_selected_value()) {
        case 0:
            this->menu_choice = SINGLE_CHR_MENU_CHOICE_RECREATE;
            this->state = SINGLE_CHR_SELECT_STATE_LEAVE;
            return;
        case 1:
            this->chr_menu->clear_transition_flag();
            this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
            this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
            return;
        }
    } else if (this->replace_prompt->is_cancelled()) {
        this->chr_menu->clear_transition_flag();
        this->cursor->set_selection_state(SELECT_CUR_COMMAND_CLEAR_CONFIRMATION);
        this->state = SINGLE_CHR_SELECT_STATE_SELECT_SLOT;
    }
}

void TAdSinglePlyChrSelectGC::close_and_change_scene() {
    s32 frames;
    TWindowMenu *menu;
    TWindowMessageYesNo *prompt;
    menu = this->chr_menu;
    if (menu != NULL) {
        menu->close();
        this->chr_menu = NULL;
    }
    prompt = this->create_character_prompt;
    if (prompt != NULL) {
        prompt->close();
        this->create_character_prompt = NULL;
    }
    frames = this->state_timer + 1;
    this->state_timer = frames;
    if ((f32)frames > 4.5f) {
        switch (TAdSinglePlyChrSelectGC::get_data()) {
        case 0:
            TAdMultiChgGameModeGC::open_time_set_scene();
            return;
        case 1:
            TAdMultiChgGameModeGC::open_select_game_mode_scene();
            break;
        }
    }
}

void TAdSinglePlyChrSelectGC::finish_character_selection_transition() {
    s32 frames;
    if (this->chr_menu != NULL) {
        this->chr_menu->close();
        this->chr_menu = NULL;
    }
    if (this->create_character_prompt != NULL) {
        this->create_character_prompt->close();
        this->create_character_prompt = NULL;
    }
    if (this->meseta_prompt != NULL) {
        this->meseta_prompt->close();
        this->meseta_prompt = NULL;
    }
    if (this->replace_prompt != NULL) {
        this->replace_prompt->close();
        this->replace_prompt = NULL;
    }
    frames = this->state_timer + 1;
    this->state_timer = frames;
    if ((f32)frames > 4.5f) {
        switch (this->menu_choice) {
        case SINGLE_CHR_MENU_CHOICE_CONFIRM:
            if (((s32)TAdSinglePlyChrSelectGC::get_data()) == 0) {
                TAdMultiChgGameModeGC::open_lic_agreement_scene();
                return;
            }
            set_queued_main_phase(MAIN_PHASE_OFFLINE_GAME);
            TAdMultiChgGameModeGC::open_story_select_scene();
            return;
        case SINGLE_CHR_MENU_CHOICE_DRESSING_ROOM:
            request_main_phase(MAIN_PHASE_CHAR_CREATE);
            return;
        case SINGLE_CHR_MENU_CHOICE_CANCEL:
            break;
        case SINGLE_CHR_MENU_CHOICE_RECREATE:
            set_opening_movie_purpose(1);
            request_main_phase(MAIN_PHASE_OPENING_MOVIE);
            break;
        }
    }
}

TWindowMenu *TAdSinglePlyChrSelectGC::create_chr_warp(NJS_POINT2 *pos) {
    TWindowMenu *menu;

    if (can_pay_fee()) {
        menu = create_window_menu_default(pos, 4);
        menu->add_text_entry(
            get_localized_text_entry(TEXT_GROUP_SINGLE_CHARACTER_SELECT, TEXT_SINGLE_CHARACTER_SELECT_CONFIRM), 6,
            SINGLE_CHR_MENU_CHOICE_CONFIRM);
        menu->add_text_entry(
            get_localized_text_entry(TEXT_GROUP_SINGLE_CHARACTER_SELECT, TEXT_SINGLE_CHARACTER_SELECT_DRESSING_ROOM), 6,
            SINGLE_CHR_MENU_CHOICE_DRESSING_ROOM);
        menu->add_text_entry(
            get_localized_text_entry(TEXT_GROUP_SINGLE_CHARACTER_SELECT, TEXT_SINGLE_CHARACTER_SELECT_CANCEL), 6,
            SINGLE_CHR_MENU_CHOICE_CANCEL);
        menu->add_text_entry(
            get_localized_text_entry(TEXT_GROUP_SINGLE_CHARACTER_SELECT, TEXT_SINGLE_CHARACTER_SELECT_RECREATE), 6,
            SINGLE_CHR_MENU_CHOICE_RECREATE);
    } else {
        menu = create_window_menu_default(pos, 3);
        menu->add_text_entry(
            get_localized_text_entry(TEXT_GROUP_SINGLE_CHARACTER_SELECT, TEXT_SINGLE_CHARACTER_SELECT_CONFIRM), 6,
            SINGLE_CHR_MENU_CHOICE_CONFIRM);
        menu->add_text_entry(
            get_localized_text_entry(TEXT_GROUP_SINGLE_CHARACTER_SELECT, TEXT_SINGLE_CHARACTER_SELECT_CANCEL), 6,
            SINGLE_CHR_MENU_CHOICE_CANCEL);
        menu->add_text_entry(
            get_localized_text_entry(TEXT_GROUP_SINGLE_CHARACTER_SELECT, TEXT_SINGLE_CHARACTER_SELECT_RECREATE), 6,
            SINGLE_CHR_MENU_CHOICE_RECREATE);
    }
    menu->calc_window_size();
    menu->align_menu_entry_positions();
    return menu;
}

void TAdSinglePlyChrSelectGC::render() {
    if (TMainTask::get_render_pass() == 1)
        return;
}
