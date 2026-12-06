#include "pso/system/SoundEffect.h"
#include "pso/system/save/CardFileInfo.h"
#include "types.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/network/client_id.h"
#include "pso/ui/LoadingInfoIcon.h"
#include "pso/ui/window/TSnapshotFileSetup.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/network/InfoBoardRequests.h"
#include "pso/system/TextGroup.h"
#include "pso/system/ControllerInputState.h"

extern "C" {

TSnapshotFileSetup::TSnapshotFileSetup(TObject *parent) : TObject(parent) {
    this->state = SNAPSHOT_FILE_SETUP_STATE_START;
    this->flags = 0;
    this->result = SNAPSHOT_FILE_SETUP_NONE;
    this->shown_message = 14;
    this->message_window = NULL;
}

TSnapshotFileSetup::~TSnapshotFileSetup() {
    if (this->message_window != NULL) {
        this->message_window->close();
        this->message_window = NULL;
    }
}

void TSnapshotFileSetup::run_task() {
    TSnapshotFileSetup_state state;
    TSnapshotFileSetup_state current_state;
    if (!(this->flags & 1)) {
        switch (TObjBoss2Tunnel::save_snapshot()) {
        case SNAPSHOT_FILE_CHECK_FOUND:
            this->flags = (s32)(this->flags | 2);
            this->result = SNAPSHOT_FILE_SETUP_FILE_READY;
            this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
            break;
        case SNAPSHOT_FILE_CHECK_NO_CARD:
            if (this->flags & 2) {
                this->result = SNAPSHOT_FILE_SETUP_NONE;
                this->state = SNAPSHOT_FILE_SETUP_STATE_BEGIN_CARD_CHECK;
            }
            if (this->state == SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK) {
                set_option_and_confirm(TEXT_SNAPSHOT_INSERT_CARD, 0);
            }
            break;
        case SNAPSHOT_FILE_CHECK_CORRUPT:
            if (this->state == SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK) {
                set_option_and_confirm(TEXT_SNAPSHOT_FORMAT_PROMPT, 1);
                this->state = SNAPSHOT_FILE_SETUP_STATE_OPEN_FORMAT_PROMPT;
            }
            break;
        case SNAPSHOT_FILE_CHECK_DAMAGED:
            if (this->state == SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK) {
                set_option_and_confirm(TEXT_SNAPSHOT_CARD_DAMAGED, 0);
            }
            break;
        case SNAPSHOT_FILE_CHECK_FILE_CORRUPT:
            state = this->state;
            if ((state == SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK) || (state == SNAPSHOT_FILE_SETUP_STATE_START)) {
                set_option_and_confirm(TEXT_SNAPSHOT_SNAPSHOT_FILE_CORRUPT, 1);
                this->state = SNAPSHOT_FILE_SETUP_STATE_OPEN_CORRUPT_FILE_PROMPT;
            }
            break;
        case SNAPSHOT_FILE_CHECK_NO_SPACE:
            if (this->state == SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK) {
                set_option_and_confirm(TEXT_SNAPSHOT_NO_SPACE, 1);
                this->state = SNAPSHOT_FILE_SETUP_STATE_OPEN_MANAGE_PROMPT;
            }
            break;
        case SNAPSHOT_FILE_CHECK_NO_FREE_FILE:
            if (this->state == SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK) {
                set_option_and_confirm(TEXT_SNAPSHOT_NO_SPACE_2, 1);
                this->state = SNAPSHOT_FILE_SETUP_STATE_OPEN_MANAGE_PROMPT;
            }
            break;
        case SNAPSHOT_FILE_CHECK_NO_FILE:
            if (this->state == SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK) {
                set_option_and_confirm(TEXT_SNAPSHOT_CREATING_FILE, 0);
                this->state = SNAPSHOT_FILE_SETUP_STATE_BEGIN_CREATE_FILE;
            }
            break;
        case SNAPSHOT_FILE_CHECK_UNSUPPORTED_DEVICE:
            if (this->state == SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK) {
                set_option_and_confirm(TEXT_SNAPSHOT_DEVICE_NOT_SUPPORTED, 0);
            }
            break;
        case SNAPSHOT_FILE_CHECK_INCOMPATIBLE:
            if ((this->state == SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK) && ((s32)this->shown_message != 15)) {
                this->shown_message = 15;
                open_confirm_dialog(get_localized_text_entry(TEXT_GROUP_CHARACTER_CARD_ERRORS,
                                                             TEXT_CHARACTER_CARD_ERRORS_CARD_NOT_COMPATIBLE_SLOT_B),
                                    0);
            }
            break;
        }
    }
    current_state = this->state;
    {
        switch (current_state) {
        case SNAPSHOT_FILE_SETUP_STATE_START:
        case SNAPSHOT_FILE_SETUP_STATE_OPEN_CREATE_PROMPT:
            set_option_and_confirm(TEXT_SNAPSHOT_CREATE_FILE_PROMPT, 1);
            this->state = SNAPSHOT_FILE_SETUP_STATE_CREATE_PROMPT;
        case SNAPSHOT_FILE_SETUP_STATE_CREATE_PROMPT:
            if (this->message_window->is_cancelled()) {
                this->result = SNAPSHOT_FILE_SETUP_CANCELLED;
                this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                return;
            }
            if (this->message_window->is_child_visible()) {
                if (this->message_window->get_selected_value() == 0) {
                    this->state = SNAPSHOT_FILE_SETUP_STATE_BEGIN_CARD_CHECK;
                    return;
                }
                this->result = SNAPSHOT_FILE_SETUP_CANCELLED;
                this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                return;
            }
            break;
        case SNAPSHOT_FILE_SETUP_STATE_BEGIN_CARD_CHECK:
            this->flags = (s32)(this->flags & 0xFFFFFFFD);
            this->state = SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK;
        case SNAPSHOT_FILE_SETUP_STATE_CARD_CHECK:
            if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B | BUTTON_A) ||
                test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B | BUTTON_A)) {
                play_sound_effect(0x52F16, 0, 0, 0);
                this->flags = (s32)(this->flags & 0xFFFFFFFD);
                this->result = SNAPSHOT_FILE_SETUP_CANCELLED;
                this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                return;
            }
            break;
        case SNAPSHOT_FILE_SETUP_STATE_BEGIN_CREATE_FILE:
            this->flags = (s32)(this->flags | 1);
            TObjBoss2Tunnel::save_snapshot_to_card();
            this->state = SNAPSHOT_FILE_SETUP_STATE_CREATING_FILE;
        case SNAPSHOT_FILE_SETUP_STATE_CREATING_FILE:
            if (TObjBoss2Tunnel::load_snapshot() != 0) {
                this->flags = (s32)(this->flags & 0xFFFFFFFE);
                this->state = SNAPSHOT_FILE_SETUP_STATE_BEGIN_CARD_CHECK;
                return;
            }
            break;
        case SNAPSHOT_FILE_SETUP_STATE_OPEN_MANAGE_PROMPT:
            this->flags = (s32)(this->flags | 2);
            this->state = SNAPSHOT_FILE_SETUP_STATE_MANAGE_PROMPT;
        case SNAPSHOT_FILE_SETUP_STATE_MANAGE_PROMPT:
            if (this->message_window->is_cancelled()) {
                this->flags = (s32)(this->flags & 0xFFFFFFFD);
                this->result = SNAPSHOT_FILE_SETUP_CANCELLED;
                this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                return;
            }
            if (this->message_window->is_child_visible()) {
                this->flags = (s32)(this->flags & 0xFFFFFFFD);
                if (this->message_window->get_selected_value() == 0) {
                    this->result = SNAPSHOT_FILE_SETUP_MANAGE_MEMORY_CARD;
                    this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                    return;
                }
                this->result = SNAPSHOT_FILE_SETUP_CANCELLED;
                this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                return;
            }
            break;
        case SNAPSHOT_FILE_SETUP_STATE_OPEN_CORRUPT_FILE_PROMPT:
            this->flags = (s32)(this->flags | 2);
            this->state = SNAPSHOT_FILE_SETUP_STATE_CORRUPT_FILE_PROMPT;
        case SNAPSHOT_FILE_SETUP_STATE_CORRUPT_FILE_PROMPT:
            if (this->message_window->is_cancelled()) {
                this->flags = (s32)(this->flags & 0xFFFFFFFD);
                this->result = SNAPSHOT_FILE_SETUP_CANCELLED;
                this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                return;
            }
            if (this->message_window->is_child_visible()) {
                this->flags = (s32)(this->flags & 0xFFFFFFFD);
                if (this->message_window->get_selected_value() == 0) {
                    TObjBoss2Tunnel::poll_pso_screen_load();
                    this->result = SNAPSHOT_FILE_SETUP_CANCELLED;
                    this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                    return;
                }
                this->result = SNAPSHOT_FILE_SETUP_CANCELLED;
                this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                return;
            }
            break;
        case SNAPSHOT_FILE_SETUP_STATE_OPEN_FORMAT_PROMPT:
            this->flags = (s32)(this->flags | 2);
            this->state = SNAPSHOT_FILE_SETUP_STATE_FORMAT_PROMPT;
        case SNAPSHOT_FILE_SETUP_STATE_FORMAT_PROMPT:
            if (this->message_window->is_cancelled()) {
                this->flags = (s32)(this->flags & 0xFFFFFFFD);
                this->result = SNAPSHOT_FILE_SETUP_CANCELLED;
                this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                return;
            }
            if (this->message_window->is_child_visible()) {
                this->flags = (s32)(this->flags & 0xFFFFFFFD);
                if (this->message_window->get_selected_value() == 0) {
                    this->state = SNAPSHOT_FILE_SETUP_STATE_START_FORMAT;
                    return;
                }
                this->result = SNAPSHOT_FILE_SETUP_CANCELLED;
                this->state = SNAPSHOT_FILE_SETUP_STATE_DONE;
                return;
            }
            break;
        case SNAPSHOT_FILE_SETUP_STATE_START_FORMAT:
            if (start_memcard_format(1, 0, 0, 0, 0) == 0) {
                set_option_and_confirm(TEXT_SNAPSHOT_FORMATTING, 0);
                this->flags = (s32)(this->flags | 1);
                this->state = SNAPSHOT_FILE_SETUP_STATE_FORMATTING;
                return;
            }
            set_option_and_confirm(TEXT_SNAPSHOT_FORMAT_FAILED, 0);
            this->state = SNAPSHOT_FILE_SETUP_STATE_FORMAT_FAILED;
            return;
        case SNAPSHOT_FILE_SETUP_STATE_FORMATTING:
            if (poll_memcard_result(1) == 0) {
                if ((u32)TAdPlayerLoadGC::get_load_result(1) == (u32)MEMCARD_RESULT_DAMAGED) {
                    set_option_and_confirm(TEXT_SNAPSHOT_FORMAT_FAILED, 0);
                    this->state = SNAPSHOT_FILE_SETUP_STATE_FORMAT_FAILED;
                    return;
                }
                this->flags = (s32)(this->flags & 0xFFFFFFFE);
                this->state = SNAPSHOT_FILE_SETUP_STATE_START;
                return;
            }
            break;
        case SNAPSHOT_FILE_SETUP_STATE_FORMAT_FAILED:
            if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B | BUTTON_A) ||
                test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B | BUTTON_A)) {
                play_sound_effect(0x52F16, 0, 0, 0);
                this->state = SNAPSHOT_FILE_SETUP_STATE_BEGIN_CARD_CHECK;
            }
            break;
        case SNAPSHOT_FILE_SETUP_STATE_DONE:
            break;
        }
    }
}

void TSnapshotFileSetup::render() {
    if (this->state == SNAPSHOT_FILE_SETUP_STATE_CREATING_FILE) {
        update_pulse_colors(1);
        draw_loading_overlay();
    }
}

void TSnapshotFileSetup::set_option_and_confirm(s32 option, s32 yes_no) {
    if (option != (s32)this->shown_message) {
        this->shown_message = option;
        open_confirm_dialog(get_localized_text_entry(TEXT_GROUP_SNAPSHOT, option), yes_no);
    }
}

void TSnapshotFileSetup::open_confirm_dialog(const char *message, s32 yes_no) {
    if (this->message_window != NULL) {
        this->message_window->close();
        this->message_window = NULL;
    }
    this->message_window = TWindowMessageYesNo::create((TObject *)tl_01, local_client_id, 0, 0);
    if (yes_no != 0) {
        this->message_window->open_yes_no_prompt_with_text(message, TWindowOptionCtrl::get_option_entry(207), 470.0f);
        return;
    }
    initialize_option_dialog(this->message_window, message, TWindowOptionCtrl::get_option_entry(207), 470.0f);
}

TSnapshotFileSetup_result TSnapshotFileSetup::get_result() {
    return this->result;
}
}

void reset_info_board_on_load() {
    reset_info_board();
}

void reset_info_board_on_unload() {
    reset_info_board();
}
