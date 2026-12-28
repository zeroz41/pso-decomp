#include "pso/system/save/CardFileInfo.h"
#include "pso/ui/frontend/TAdDrawLineCtrl.h"
#include "types.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/ui/frontend/TAdChrSelBSlotGC.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/frontend/TAdPlyChrSelPlateGC.h"
#include "pso/ui/frontend/TAdChrSelSlotGC.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/frontend/TAdChrSelMovePlateGC.h"
#include "pso/ui/frontend/TAdMcSelectGC.h"
#include "pso/ui/frontend/TAdSubPlyItemGC.h"
#include "pso/network/TLobby.h"
#include "pso/system/task/TObject.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/vector.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/player/TPlayerBattleCtrl.h"
#include "pso/player/TPlayerBattleCtrl4P.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "ArrayCount.h"
#include "pso/system/TextGroup.h"

static const ChrSelPlateLayout chr_sel_b_slot_plate_layout = { 180.0f, 38.0f, { 0xBC, 0x98, 0x36, 0x00 }, 0 };
// Plate positions of the four entries
static const CharacterSlotPosition chr_sel_b_slot_positions[4] = {
    { 434.0f, 182.0f },
    { 434.0f, 225.0f },
    { 434.0f, 268.0f },
    { 434.0f, 311.0f },
};
static const CharacterSlotPosition chr_sel_b_slot_entry_position = { 429.0f, 156.0f };
static const CharacterSlotPosition chr_sel_b_slot_position = { 441.0f, 117.0f };
const char *TAdChrSelBSlotGC::name = "TAdChrSelBSlotGC";

PlayerSlotLabel chr_select_b_slot_entry;

card_check_state TAdChrSelBSlotGC::published_card_check_state;

s32 get_battle_ctrl_default() {
    return are_split_screen_battle_players_tied() ? 0 : battle_ctrl_default_value;
}

TAdChrSelASlotGC *TAdChrSelBSlotGC::get_global_slot_data() {
    return chr_sel_a_slot_instance;
}

card_check_state TAdChrSelBSlotGC::get_published_card_check_state() {
    return published_card_check_state;
}

TAdChrSelBSlotGC *TAdChrSelBSlotGC::create(TObject *parent) {
    return new TAdChrSelBSlotGC(parent);
}

TAdChrSelBSlotGC::TAdChrSelBSlotGC(TObject *parent) : TObject(parent) {
    m_name = name;
    clear_all_fields();
    create_children();
}

TAdChrSelBSlotGC::~TAdChrSelBSlotGC() {
    if (wait_message[0] != NULL) {
        wait_message[0]->queue_destruction();
        wait_message[0] = NULL;
    }
    if (wait_message[1] != NULL) {
        wait_message[1]->queue_destruction();
        wait_message[1] = NULL;
    }
    if (wait_message[2] != NULL) {
        wait_message[2]->queue_destruction();
        wait_message[2] = NULL;
    }
    if (wait_message[3] != NULL) {
        wait_message[3]->queue_destruction();
        wait_message[3] = NULL;
    }
    if (wait_message[4] != NULL) {
        wait_message[4]->queue_destruction();
        wait_message[4] = NULL;
    }
    if (wait_message[5] != NULL) {
        wait_message[5]->queue_destruction();
        wait_message[5] = NULL;
    }
    if (wait_message[6] != NULL) {
        wait_message[6]->queue_destruction();
        wait_message[6] = NULL;
    }
    if (wait_message[7] != NULL) {
        wait_message[7]->queue_destruction();
        wait_message[7] = NULL;
    }
    if (wait_message[8] != NULL) {
        wait_message[8]->queue_destruction();
        wait_message[8] = NULL;
    }
    if (wait_message[9] != NULL) {
        wait_message[9]->queue_destruction();
        wait_message[9] = NULL;
    }
    if (wait_message[10] != NULL) {
        wait_message[10]->queue_destruction();
        wait_message[10] = NULL;
    }
    if (format_prompt != NULL) {
        format_prompt->queue_destruction();
        format_prompt = NULL;
    }
    if (format_confirm != NULL) {
        format_confirm->queue_destruction();
        format_confirm = NULL;
    }
    if (formatted_message != NULL) {
        formatted_message->queue_destruction();
        formatted_message = NULL;
    }
    if (not_formatted_message != NULL) {
        not_formatted_message->queue_destruction();
        not_formatted_message = NULL;
    }
    if (format_failed_message != NULL) {
        format_failed_message->queue_destruction();
        format_failed_message = NULL;
    }
}

void TAdChrSelBSlotGC::clear_all_fields() {
    state = STATE_CLOSED;
    prev_state = STATE_CLOSED;
    state_frames = -1;
    slot_gc = NULL;
    plate = NULL;
    player_items = NULL;
    move_plate = NULL;
    draw_line[0] = NULL;
    draw_line[1] = NULL;
    wait_message[0] = NULL;
    wait_message[1] = NULL;
    wait_message[2] = NULL;
    wait_message[3] = NULL;
    wait_message[4] = NULL;
    wait_message[5] = NULL;
    wait_message[6] = NULL;
    wait_message[7] = NULL;
    wait_message[8] = NULL;
    wait_message[9] = NULL;
    wait_message[10] = NULL;
    format_prompt = NULL;
    format_confirm = NULL;
    formatted_message = NULL;
    not_formatted_message = NULL;
    format_failed_message = NULL;
}

void TAdChrSelBSlotGC::create_children() {
    slot_gc = new TAdChrSelSlotGC(this);
    plate = new TAdPlyChrSelPlateGC(this, const_cast<ChrSelPlateLayout *>(&chr_sel_b_slot_plate_layout));
    player_items = new TAdSubPlyItemGC(this);
    move_plate = new TAdChrSelMovePlateGC(this);
}

void TAdChrSelBSlotGC::run_task() {
    if (state < 0 || state >= STATE_COUNT) {
        state = STATE_NO_CARD;
    }
    prev_state = state;
    if (get_published_card_check_state() <= CARD_CHECK_STATE_B_NO_CARD && state > STATE_NO_CARD) {
        state = STATE_NO_CARD;
    }
    static void (TAdChrSelBSlotGC::*handlers[STATE_COUNT])() = {
        &TAdChrSelBSlotGC::close_windows,
        &TAdChrSelBSlotGC::show_no_card_message,
        &TAdChrSelBSlotGC::update_unsupported_device,
        &TAdChrSelBSlotGC::update_incompatible,
        &TAdChrSelBSlotGC::update_damaged,
        &TAdChrSelBSlotGC::update_corrupt,
        &TAdChrSelBSlotGC::update_format_prompt,
        &TAdChrSelBSlotGC::update_not_formatted,
        &TAdChrSelBSlotGC::update_format_confirm,
        &TAdChrSelBSlotGC::update_formatting,
        &TAdChrSelBSlotGC::update_formatted,
        &TAdChrSelBSlotGC::update_format_failed,
        &TAdChrSelBSlotGC::update_character_file_corrupt,
        &TAdChrSelBSlotGC::update_no_character_file,
        &TAdChrSelBSlotGC::update_system_file_corrupt,
        &TAdChrSelBSlotGC::update_no_system_file,
        &TAdChrSelBSlotGC::update_character_data_corrupt,
        &TAdChrSelBSlotGC::update_pso12_character_file,
        &TAdChrSelBSlotGC::reset_plate_positions,
        &TAdChrSelBSlotGC::populate_slot_entries,
        &TAdChrSelBSlotGC::update_ready,
        &TAdChrSelBSlotGC::start_checked_save,
        &TAdChrSelBSlotGC::start_closing_save,
        &TAdChrSelBSlotGC::update_wait_checked_save,
        &TAdChrSelBSlotGC::update_save_failed,
        &TAdChrSelBSlotGC::update_save_done,
        &TAdChrSelBSlotGC::update_wait_closing_save,
        &TAdChrSelBSlotGC::start_save,
        &TAdChrSelBSlotGC::update_wait_save,
        &TAdChrSelBSlotGC::update_save_finished,
    };
    (this->*handlers[state])();
    if (state != prev_state) {
        state_frames = 0;
    }
    state_frames++;
}

void TAdChrSelBSlotGC::close_windows() {
    slot_gc->reset_all_slots();
    if (draw_line[0] != NULL) {
        draw_line[0]->queue_destruction();
        draw_line[0] = NULL;
    }
    if (draw_line[1] != NULL) {
        draw_line[1]->queue_destruction();
        draw_line[1] = NULL;
    }
    if (wait_message[0] != NULL) {
        wait_message[0]->close();
        wait_message[0] = NULL;
    }
    if (wait_message[1] != NULL) {
        wait_message[1]->close();
        wait_message[1] = NULL;
    }
    if (wait_message[2] != NULL) {
        wait_message[2]->close();
        wait_message[2] = NULL;
    }
    if (wait_message[3] != NULL) {
        wait_message[3]->close();
        wait_message[3] = NULL;
    }
    if (wait_message[4] != NULL) {
        wait_message[4]->close();
        wait_message[4] = NULL;
    }
    if (wait_message[5] != NULL) {
        wait_message[5]->close();
        wait_message[5] = NULL;
    }
    if (wait_message[6] != NULL) {
        wait_message[6]->close();
        wait_message[6] = NULL;
    }
    if (wait_message[7] != NULL) {
        wait_message[7]->close();
        wait_message[7] = NULL;
    }
    if (wait_message[8] != NULL) {
        wait_message[8]->close();
        wait_message[8] = NULL;
    }
    if (wait_message[9] != NULL) {
        wait_message[9]->close();
        wait_message[9] = NULL;
    }
    if (wait_message[10] != NULL) {
        wait_message[10]->close();
        wait_message[10] = NULL;
    }
    plate->reset_selection_slots();
    player_items->hide_all_entries();
    slot_gc->init_slot(1, &chr_sel_b_slot_position);
    draw_line[0] = create_draw_line_ctrl(this, 14, 0.0f);
    draw_line[1] = create_draw_line_ctrl(this, 21, 0.0f);
    state_frames = -1;
    state = STATE_NO_CARD;
}

void TAdChrSelBSlotGC::show_no_card_message() {
    if (wait_message[1] != NULL) {
        wait_message[1]->close();
        wait_message[1] = NULL;
    }
    if (wait_message[2] != NULL) {
        wait_message[2]->close();
        wait_message[2] = NULL;
    }
    if (wait_message[3] != NULL) {
        wait_message[3]->close();
        wait_message[3] = NULL;
    }
    if (format_prompt != NULL) {
        format_prompt->close();
        format_prompt = NULL;
    }
    if (format_confirm != NULL) {
        format_confirm->close();
        format_confirm = NULL;
    }
    if (formatted_message != NULL) {
        formatted_message->close();
        formatted_message = NULL;
    }
    if (not_formatted_message != NULL) {
        not_formatted_message->close();
        not_formatted_message = NULL;
    }
    if (format_failed_message != NULL) {
        format_failed_message->close();
        format_failed_message = NULL;
    }
    if (wait_message[4] != NULL) {
        wait_message[4]->close();
        wait_message[4] = NULL;
    }
    if (wait_message[5] != NULL) {
        wait_message[5]->close();
        wait_message[5] = NULL;
    }
    if (wait_message[6] != NULL) {
        wait_message[6]->close();
        wait_message[6] = NULL;
    }
    if (wait_message[7] != NULL) {
        wait_message[7]->close();
        wait_message[7] = NULL;
    }
    if (wait_message[8] != NULL) {
        wait_message[8]->close();
        wait_message[8] = NULL;
    }
    if (wait_message[9] != NULL) {
        wait_message[9]->close();
        wait_message[9] = NULL;
    }
    if (wait_message[10] != NULL) {
        wait_message[10]->close();
        wait_message[10] = NULL;
    }
    plate->reset_selection_slots();
    player_items->hide_all_entries();
    move_plate->clear_entries();
    slot_gc->hide_slot_entry(2);
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_NO_CARD) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_UNSUPPORTED_DEVICE;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state_frames = 0;
        state = STATE_NO_CARD;
        return;
    }
    if ((state_frames > 10) && (wait_message[0] == NULL)) {
        get_global_slot_data();
        wait_message[0] =
            get_global_slot_data()->create_slot_message_window(1, TEXT_CHARACTER_CARD_ERRORS_NO_CARD_SLOT_B);
    }
}

void TAdChrSelBSlotGC::update_unsupported_device() {
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_UNSUPPORTED_DEVICE) {
        if (wait_message[1] != NULL) {
            wait_message[1]->close();
            wait_message[1] = NULL;
        }
        state = STATE_INCOMPATIBLE;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
        return;
    }
    if ((state_frames > 10) && (wait_message[1] == NULL)) {
        get_global_slot_data();
        wait_message[1] = get_global_slot_data()->create_slot_message_window(
            1, TEXT_CHARACTER_CARD_ERRORS_DEVICE_NOT_SUPPORTED_SLOT_B);
    }
}

void TAdChrSelBSlotGC::update_incompatible() {
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_INCOMPATIBLE) {
        if (wait_message[2] != NULL) {
            wait_message[2]->close();
            wait_message[2] = NULL;
        }
        state = STATE_DAMAGED;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
        return;
    }
    if ((state_frames > 10) && (wait_message[2] == NULL)) {
        get_global_slot_data();
        wait_message[2] = get_global_slot_data()->create_slot_message_window(
            1, TEXT_CHARACTER_CARD_ERRORS_CARD_NOT_COMPATIBLE_SLOT_B);
    }
}

void TAdChrSelBSlotGC::update_damaged() {
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_DAMAGED) {
        if (wait_message[3] != NULL) {
            wait_message[3]->close();
            wait_message[3] = NULL;
        }
        state = STATE_CORRUPT;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
        return;
    }
    if ((state_frames > 10) && (wait_message[3] == NULL)) {
        get_global_slot_data();
        wait_message[3] =
            get_global_slot_data()->create_slot_message_window(1, TEXT_CHARACTER_CARD_ERRORS_CARD_DAMAGED_SLOT_B);
    }
}

void TAdChrSelBSlotGC::update_corrupt() {
    s32 port;
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_CORRUPT) {
        if (wait_message[4] != NULL) {
            wait_message[4]->close();
            wait_message[4] = NULL;
        }
        state = STATE_CHARACTER_FILE_CORRUPT;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
        return;
    }
    if (state_frames <= 10) {
        return;
    }
    if (format_prompt != NULL) {
        return;
    }
    if (get_global_slot_data() == 0) {
        return;
    }
    if (TAdMultiPlyChrSelectGC::get_instance() != NULL) {
        port = TAdMultiPlyChrSelectGC::get_instance()->get_slot_window_port();
    } else {
        port = 0;
    }
    format_prompt = get_global_slot_data()->create_message_window(1, port);
    state = STATE_FORMAT_PROMPT;
}

void TAdChrSelBSlotGC::update_format_prompt() {
    s32 port;

    if (format_prompt->is_child_visible()) {
        switch (format_prompt->get_selected_value()) {
        case 1:
            state = STATE_NOT_FORMATTED;
            return;
        case 0:
            if ((format_confirm == NULL) && (get_global_slot_data() != 0)) {
                if (TAdMultiPlyChrSelectGC::get_instance() != NULL) {
                    port = TAdMultiPlyChrSelectGC::get_instance()->get_slot_window_port();
                } else {
                    port = 0;
                }
                format_confirm = get_global_slot_data()->open_confirm_message(1, port);
                state = STATE_FORMAT_CONFIRM;
                return;
            }
            break;
        }
    } else {
        if (format_prompt->is_cancelled()) {
            state = STATE_NOT_FORMATTED;
            return;
        }
        if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
            if (wait_message[0] != NULL) {
                wait_message[0]->close();
                wait_message[0] = NULL;
            }
            state = STATE_NO_CARD;
        }
    }
}

void TAdChrSelBSlotGC::update_not_formatted() {
    if (format_prompt != NULL) {
        format_prompt->close();
        format_prompt = NULL;
    }
    if (format_confirm != NULL) {
        format_confirm->close();
        format_confirm = NULL;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
        return;
    }
    if (state_frames <= 10) {
        return;
    }
    if (not_formatted_message != NULL) {
        return;
    }
    if (get_global_slot_data() == 0) {
        return;
    }
    not_formatted_message = get_global_slot_data()->create_not_formatted_window(1);
}

void TAdChrSelBSlotGC::update_format_confirm() {
    if (format_prompt != NULL) {
        format_prompt->close();
        format_prompt = NULL;
    }
    if (format_confirm->is_child_visible()) {
        switch (format_confirm->get_selected_value()) {
        case 1:
            state = STATE_NOT_FORMATTED;
            return;
        case 0:
            if (start_memcard_format(1, 0, 0, 0, 0) == 0) {
                state = STATE_FORMATTING;
                return;
            }
            format_failed_message = get_global_slot_data()->create_format_failed_window(1);
            state = STATE_FORMAT_FAILED;
            return;
        }
    } else {
        if (format_confirm->is_cancelled()) {
            state = STATE_NOT_FORMATTED;
            return;
        }
        if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
            if (wait_message[0] != NULL) {
                wait_message[0]->close();
                wait_message[0] = NULL;
            }
            state = STATE_NO_CARD;
        }
    }
}

void TAdChrSelBSlotGC::update_formatting() {
    if (format_confirm != NULL) {
        format_confirm->close();
        format_confirm = NULL;
    }
    if ((u32)(poll_memcard_result(1) + 0x10000) != 0xFFFFU) {
        if ((TAdPlayerLoadGC::check_card_result_code(1) != 0) && (poll_memcard_result(1) == 0)) {
            formatted_message = get_global_slot_data()->create_formatted_window(1);
            state = STATE_FORMATTED;
            return;
        }
        format_failed_message = get_global_slot_data()->create_format_failed_window(1);
        state = STATE_FORMAT_FAILED;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
    }
}

void TAdChrSelBSlotGC::update_formatted() {
    TWindowBase *window;
    s32 port = TAdMultiPlyChrSelectGC::get_instance()->get_slot_window_port();
    if (test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[port], BUTTON_A) ||
        test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[port], BUTTON_B) ||
        test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[port], BUTTON_X) ||
        test_pressed_buttons_with_cstick(&controller_physical_port_bank.controllers[port], BUTTON_Y)) {
        state = STATE_NO_CARD;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        window = wait_message[0];
        if (window != NULL) {
            window->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
    }
}

void TAdChrSelBSlotGC::update_format_failed() {
    TWindowMessageYesNo *confirm = format_confirm;
    TWindowBase *window;
    ControllerInputContext *context;
    if (confirm != NULL) {
        confirm->close();
        format_confirm = NULL;
    }
    context =
        &controller_physical_port_bank.controllers[TAdMultiPlyChrSelectGC::get_instance()->get_slot_window_port()];
    if (test_pressed_buttons_with_cstick(context, BUTTON_A) || test_pressed_buttons_with_cstick(context, BUTTON_B) ||
        test_pressed_buttons_with_cstick(context, BUTTON_X) || test_pressed_buttons_with_cstick(context, BUTTON_Y)) {
        state = STATE_NO_CARD;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        window = wait_message[0];
        if (window != NULL) {
            window->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
    }
}

void TAdChrSelBSlotGC::update_character_file_corrupt() {
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_CHARACTER_FILE_CORRUPT) {
        if (wait_message[5] != NULL) {
            wait_message[5]->close();
            wait_message[5] = NULL;
        }
        state = STATE_NO_CHARACTER_FILE;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_SYSTEM_FILE;
        return;
    }
    if ((state_frames > 10) && (wait_message[5] == NULL)) {
        get_global_slot_data();
        wait_message[5] = get_global_slot_data()->create_slot_message_window(
            1, TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_CORRUPT_SLOT_B);
    }
}

void TAdChrSelBSlotGC::update_no_character_file() {
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_NO_CHARACTER_FILE) {
        if (wait_message[6] != NULL) {
            wait_message[6]->close();
            wait_message[6] = NULL;
        }
        state = STATE_SYSTEM_FILE_CORRUPT;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_SYSTEM_FILE;
        return;
    }
    if ((state_frames > 10) && (wait_message[6] == NULL)) {
        get_global_slot_data();
        wait_message[6] =
            get_global_slot_data()->create_slot_message_window(1, TEXT_CHARACTER_CARD_ERRORS_NO_CHARACTER_DATA_SLOT_B);
    }
}

void TAdChrSelBSlotGC::update_system_file_corrupt() {
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_SYSTEM_FILE_CORRUPT) {
        if (wait_message[7] != NULL) {
            wait_message[7]->close();
            wait_message[7] = NULL;
        }
        state = STATE_NO_SYSTEM_FILE;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_SYSTEM_FILE;
        return;
    }
    if ((state_frames > 10) && (wait_message[7] == NULL)) {
        get_global_slot_data();
        wait_message[7] = get_global_slot_data()->create_slot_message_window(
            1, TEXT_CHARACTER_CARD_ERRORS_SYSTEM_FILE_CORRUPT_SLOT_B);
    }
}

void TAdChrSelBSlotGC::update_no_system_file() {
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_NO_SYSTEM_FILE) {
        if (wait_message[8] != NULL) {
            wait_message[8]->close();
            wait_message[8] = NULL;
        }
        state = STATE_CHARACTER_DATA_CORRUPT;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
        return;
    }
    if ((state_frames > 10) && (wait_message[8] == NULL)) {
        get_global_slot_data();
        wait_message[8] =
            get_global_slot_data()->create_slot_message_window(1, TEXT_CHARACTER_CARD_ERRORS_NO_SYSTEM_FILE_SLOT_B);
    }
}

void TAdChrSelBSlotGC::update_character_data_corrupt() {
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_CHARACTER_DATA_CORRUPT) {
        if (wait_message[10] != NULL) {
            wait_message[10]->close();
            wait_message[10] = NULL;
        }
        state = STATE_PSO12_CHARACTER_FILE;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
        return;
    }
    if ((state_frames > 10) && (wait_message[10] == NULL)) {
        get_global_slot_data();
        wait_message[10] = get_global_slot_data()->create_slot_message_window(
            1, TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_CORRUPT_2_SLOT_B);
    }
}

void TAdChrSelBSlotGC::update_pso12_character_file() {
    if (get_published_card_check_state() > CARD_CHECK_STATE_B_PSO12_CHARACTER_FILE) {
        if (wait_message[9] != NULL) {
            wait_message[9]->close();
            wait_message[9] = NULL;
        }
        state = STATE_WAIT_CARD_READY;
        return;
    }
    if (get_published_card_check_state() < CARD_CHECK_STATE_A_READY) {
        if (wait_message[0] != NULL) {
            wait_message[0]->close();
            wait_message[0] = NULL;
        }
        state = STATE_NO_CARD;
        return;
    }
    if ((state_frames > 10) && (wait_message[9] == NULL)) {
        get_global_slot_data();
        wait_message[9] = get_global_slot_data()->create_slot_message_window(
            1, TEXT_CHARACTER_CARD_ERRORS_CHARACTER_FILE_INCOMPATIBLE_SLOT_B);
    }
}

void TAdChrSelBSlotGC::reset_plate_positions() {
    if (get_published_card_check_state() == CARD_CHECK_STATE_B_READY) {
        plate->push_plate_position(&chr_sel_b_slot_positions[0]);
        plate->push_plate_position(&chr_sel_b_slot_positions[1]);
        plate->push_plate_position(&chr_sel_b_slot_positions[2]);
        plate->push_plate_position(&chr_sel_b_slot_positions[3]);
        state = STATE_FILL_SLOT_ENTRIES;
    }
}

void TAdChrSelBSlotGC::populate_slot_entries() {
    u32 i;

    if (plate->is_plate_faded_in(2)) {
        slot_gc->init_slot_entry(2, &chr_sel_b_slot_entry_position);
        for (i = 0; i < ARRAY_COUNT(chr_sel_b_slot_positions); i++) {
            player_items->set_entry_text(build_slot_entry(i, i, &chr_sel_b_slot_positions[i]));
            if (is_character_transferred(i)) {
                move_plate->add_plate_rect(const_cast<CharacterSlotPosition *>(&chr_sel_b_slot_positions[i]));
            }
        }
        state = STATE_READY;
    }
}

void TAdChrSelBSlotGC::update_ready() {}

void TAdChrSelBSlotGC::start_checked_save() {
    TAdSinglePlyChrSelectGC::encrypt_and_save();
    TAdSinglePlyChrSelectGC::open_confirm_window();
    state = STATE_WAIT_CHECKED_SAVE;
}

void TAdChrSelBSlotGC::start_closing_save() {
    TAdSinglePlyChrSelectGC::encrypt_and_save();
    TAdSinglePlyChrSelectGC::open_confirm_window();
    state = STATE_WAIT_CLOSING_SAVE;
}

void TAdChrSelBSlotGC::update_wait_checked_save() {
    if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        if ((u32)(TAdPlayerLoadGC::get_load_result(1) + 0x10000) ==
            (u32)(MEMCARD_RESULT_UNSUPPORTED_DEVICE + 0x10000)) {
            state = STATE_SAVE_FAILED;
            return;
        }
        state = STATE_SAVE_DONE;
    }
}

void TAdChrSelBSlotGC::update_save_failed() {}

void TAdChrSelBSlotGC::update_save_done() {
    if (get_published_card_check_state() <= CARD_CHECK_STATE_B_NO_CARD) {
        state_frames = 0;
        state = STATE_NO_CARD;
    }
}

void TAdChrSelBSlotGC::update_wait_closing_save() {
    if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        state = STATE_CLOSED;
    }
}

void TAdChrSelBSlotGC::start_save() {
    TAdSinglePlyChrSelectGC::encrypt_and_save();
    TAdSinglePlyChrSelectGC::open_confirm_window();
    state = STATE_WAIT_SAVE;
}

void TAdChrSelBSlotGC::update_wait_save() {
    if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
        state = STATE_SAVE_FINISHED;
    }
}

void TAdChrSelBSlotGC::update_save_finished() {}

PlayerSlotLabel *TAdChrSelBSlotGC::build_slot_entry(s32 index, s32 slot, const CharacterSlotPosition *pos) {
    CardSlotSummary *e = get_secondary_slot_summary(slot);
    chr_select_b_slot_entry.slot = index;
    chr_select_b_slot_entry.name =
        e != NULL ? e->name
                  : get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS, TEXT_CHARACTER_CARD_ERRORS_NO_DATA);
    chr_select_b_slot_entry.level = e != NULL ? e->level + 1 : 0;
    copy_vec2(&chr_select_b_slot_entry.position, const_cast<CharacterSlotPosition *>(pos));
    return &chr_select_b_slot_entry;
}

s32 TAdChrSelBSlotGC::is_character_transferred(u32 i) {
    CardSlotSummary *e = get_secondary_slot_summary(i);
    if (e == 0) {
        return 0;
    }
    return e->copied == 1 ? 1 : 0;
}

void TAdChrSelBSlotGC::render() {
    if (TMainTask::get_render_pass() == 1) {
        return;
    }
}
