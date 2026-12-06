#include "pso/system/save/CardFileInfo.h"
#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/system/save/CardSaveFile.h"
#include "pso/system/save/TCheckMemoryCard.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/system/TextGroup.h"

LAYOUT_ASSERT(CheckMemoryCardState_size, sizeof(CheckMemoryCardState) == 0x18);
LAYOUT_ASSERT(CheckMemoryCardState_run_offset, offsetof(CheckMemoryCardState, run) == 0xC);

const char *TCheckMemoryCard::class_name = "TCheckMemoryCard";

static const NJS_POINT2 check_memory_card_message_pos = { 46.0f, 131.0f };
static const f32 check_memory_card_message_size[2] = { 548.0f, 220.0f };
static const CheckMemoryCardText check_memory_card_text[1] = {
    { TEXT_GROUP_GAME_MESSAGES, TEXT_GAME_MESSAGES_SAVE_FILE_MISSING, TEXT_GAME_MESSAGES_SAVE_FILE_MISSING_ONLINE },
};
static const NJS_POINT2 check_memory_card_menu_pos = {
    20.0f + check_memory_card_message_pos.x,
    10.0f + (check_memory_card_message_pos.y + check_memory_card_message_size[1]),
};
static const f32 check_memory_card_menu_width = check_memory_card_message_size[0] - 40.0f;
static CheckMemoryCardState check_memory_card_state_table[4] = {
    { &TCheckMemoryCard::close_and_update_display, &TCheckMemoryCard::update_display_state },
    { &TCheckMemoryCard::enter_message_state, &TCheckMemoryCard::run_message_state },
    { &TCheckMemoryCard::enter_poll_state, &TCheckMemoryCard::poll_card_status },
    { &TCheckMemoryCard::enter_prompt_state, &TCheckMemoryCard::handle_menu_selection },
};

TCheckMemoryCard *TCheckMemoryCard::create(TObject *parent, void *context, s32 main_ctrl) {
    return new TCheckMemoryCard(parent, context, main_ctrl, 0);
}

TCheckMemoryCard *TCheckMemoryCard::create_system_file_check(TObject *parent, void *context, s32 main_ctrl) {
    return new TCheckMemoryCard(parent, context, main_ctrl, 1);
}

TCheckMemoryCard::TCheckMemoryCard(TObject *parent, void *context, s32 main_ctrl, s32 system_only) : TObject(parent) {
    m_name = TCheckMemoryCard::class_name;
    pad_48 = context;
    system_file_only = system_only;
    use_main_ctrl = main_ctrl;
    reset();
}

TCheckMemoryCard::~TCheckMemoryCard() {
    if (message_window != NULL) {
        delete message_window;
        message_window = NULL;
    }
    if (menu_window != NULL) {
        menu_window->close();
        menu_window = NULL;
    }
}

void TCheckMemoryCard::run_task() {
    card_ready = 0;
    status = check_card();
    if (status & CHECK_MEMORY_CARD_STATUS_NO_CARD) {
        set_state(CHECK_MEMORY_CARD_STATE_DISPLAY);
    }
    CheckMemoryCardState *entry = &check_memory_card_state_table[state];
    void (TCheckMemoryCard::*run)() = entry->run;
    if (run != NULL) {
        (this->*run)();
    }
    close_wait--;
    if (close_wait < 0) {
        close_wait = 0;
    }
}

void TCheckMemoryCard::render() {}

void TCheckMemoryCard::close_and_update_display() {
    close_windows();
    if (status & CHECK_MEMORY_CARD_STATUS_NO_CARD) {
        update_card_display(0, -1, -1, -1);
    }
}

void TCheckMemoryCard::update_display_state() {
    s32 flags = status;

    if (!(flags & CHECK_MEMORY_CARD_STATUS_BUSY)) {
        if (flags & CHECK_MEMORY_CARD_STATUS_NO_CARD) {
            if (message_window == NULL) {
                update_card_display(0, -1, -1, -1);
            }
        } else {
            if (flags & CHECK_MEMORY_CARD_STATUS_CHECK_FAILED) {
                if (prompt != 0) {
                    set_state(CHECK_MEMORY_CARD_STATE_PROMPT);
                    return;
                }
                set_state(CHECK_MEMORY_CARD_STATE_MESSAGE);
                return;
            }
            if (flags & CHECK_MEMORY_CARD_STATUS_MEMCARD_ERROR) {
                if (prompt != 0) {
                    set_state(CHECK_MEMORY_CARD_STATE_PROMPT);
                    return;
                }
                set_state(CHECK_MEMORY_CARD_STATE_MESSAGE);
                return;
            }
            if (flags & CHECK_MEMORY_CARD_STATUS_SAVE_FILE_MISSING) {
                if (prompt != 0) {
                    set_state(CHECK_MEMORY_CARD_STATE_PROMPT);
                    return;
                }
                set_state(CHECK_MEMORY_CARD_STATE_MESSAGE);
                return;
            }
            if (flags == 0) {
                set_state(CHECK_MEMORY_CARD_STATE_POLL);
            }
        }
    }
}

void TCheckMemoryCard::enter_prompt_state() {
    const char *text;
    const char *first_entry;

    if (get_previous_main_phase() == MAIN_PHASE_ONLINE) {
        text = get_message_text(TEXT_GAME_MESSAGES_SAVE_FILE_MISSING_ONLINE);
        first_entry = get_message_text(TEXT_GAME_MESSAGES_EXIT_WITHOUT_SAVING);
        recreate_message_and_menu(text, -2, first_entry, 0);
        return;
    }
    text = get_message_text(TEXT_GAME_MESSAGES_SAVE_FILE_MISSING);
    first_entry = get_message_text(TEXT_GAME_MESSAGES_EXIT_WITHOUT_SAVING);
    if (status & CHECK_MEMORY_CARD_STATUS_SAVE_FILES_CORRUPT) {
        text = get_message_text(TEXT_GAME_MESSAGES_SAVE_FILES_CORRUPT);
        first_entry = get_message_text(TEXT_GAME_MESSAGES_EXIT_WITHOUT_SAVING);
    }
    recreate_message_and_menu(text, -2, first_entry, 0);
}

void TCheckMemoryCard::handle_menu_selection() {
    if (menu_window == NULL || !menu_window->is_decided()) {
        return;
    }
    switch (menu_window->get_selected_value()) {
    case 0:
        prompt_accepted = 1;
        break;
    }
}

void TCheckMemoryCard::enter_message_state() {
    update_card_display(0, -1, -1, -1);
}

void TCheckMemoryCard::run_message_state() {}

void TCheckMemoryCard::enter_poll_state() {
    close_windows();
}

void TCheckMemoryCard::poll_card_status() {
    card_ready = 0;
    if (close_wait <= 0) {
        status_checked = 0;
        status = check_card();
        if (status != 0) {
            set_state(CHECK_MEMORY_CARD_STATE_MESSAGE);
            return;
        }
        card_ready = 1;
    }
}

void TCheckMemoryCard::reset() {
    message_window = NULL;
    menu_window = NULL;
    close_wait = 0;
    status_checked = 0;
    busy_count = 0;
    status = check_card();
    card_ready = 0;
    prompt = 0;
    prompt_accepted = 0;
    set_state(CHECK_MEMORY_CARD_STATE_DISPLAY);
}

void TCheckMemoryCard::set_state(TCheckMemoryCard_state new_state) {
    if (state != new_state) {
        state = new_state;
        CheckMemoryCardState *entry = &check_memory_card_state_table[state];
        void (TCheckMemoryCard::*enter)() = entry->enter;
        if (enter != NULL) {
            (this->*enter)();
        }
    }
}

void TCheckMemoryCard::close_windows() {
    if (message_window != NULL) {
        if (use_main_ctrl != 0) {
            delete message_window;
        } else {
            message_window->close();
        }
        message_window = NULL;
        close_wait = 7;
    }
    if (menu_window != NULL) {
        menu_window->close();
        menu_window = NULL;
        close_wait = 7;
    }
}

// sel -1: message only; -2: one menu entry; otherwise two entries with entry sel selected.
void TCheckMemoryCard::create_message_and_menu(const char *text, s32 sel, const char *first_entry,
                                               const char *second_entry) {
    const char *entry_text;

    if (message_window != NULL || menu_window != NULL) {
        return;
    }
    if (use_main_ctrl != 0) {
        message_window = TWindowMessage::create(&check_memory_card_message_pos, check_memory_card_message_size, 1, 4);
    } else {
        message_window = create_message_window_for_size((NJS_POINT2 *)&check_memory_card_message_pos,
                                                        (NJS_POINT2 *)check_memory_card_message_size);
    }
    if (message_window == NULL) {
        return;
    }
    if (message_window != NULL && use_main_ctrl != 0) {
        message_window->reparent_to_main_ctrl();
    }
    if (text != 0) {
        message_window->append_line(text, 3);
    }
    message_window->complete_reveal();
    if (sel == -1) {
        return;
    }
    if (use_main_ctrl != 0) {
        menu_window = create_window_menu(&check_memory_card_menu_pos, 2, 4);
    } else {
        menu_window = create_window_menu_default(&check_memory_card_menu_pos, 2);
    }
    if (message_window == NULL) {
        return;
    }
    if (menu_window != NULL && use_main_ctrl != 0) {
        menu_window->reparent_to_main_ctrl();
    }
    entry_text = first_entry;
    if (first_entry == 0) {
        entry_text = TWindowSubStatusDisp::get_message_10(TEXT_MENU_YES);
    }
    menu_window->add_text_entry(entry_text, 5, 0);
    if (sel != -2) {
        entry_text = second_entry;
        if (second_entry == 0) {
            entry_text = TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO);
        }
        menu_window->add_text_entry(entry_text, 5, 1);
    }
    menu_window->update_layout_height(check_memory_card_menu_width);
    menu_window->align_menu_entry_positions();
    if (sel != -2) {
        menu_window->set_selected_index(sel);
    } else {
        menu_window->set_selected_index(0);
    }
    menu_window->clear_cancelled();
}

void TCheckMemoryCard::create_card_message(s32 kind, s32 sel, s32 sub_entry, s32 alt_sub_entry) {
    const char *text;
    const char *sub_text;
    s32 group;
    s32 entry;

    group = check_memory_card_text[kind].group;
    entry = check_memory_card_text[kind].entry;
    sub_text = 0;

    if (use_main_ctrl != 0) {
        entry = TEXT_GAME_MESSAGES_SAVE_FILE_MISSING_PRESS_START;
    }
    if (get_previous_main_phase() == MAIN_PHASE_ONLINE) {
        entry = check_memory_card_text[kind].keyboard_entry;
    }
    text = get_localized_text_entry(group, entry);
    if (sub_entry >= 0) {
        sub_text = get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, sub_entry);
    }
    if (alt_sub_entry >= 0) {
        sub_text = get_localized_text_entry(TEXT_GROUP_SYSTEM_CARD_CHECK, alt_sub_entry);
    }
    create_message_and_menu(text, sel, sub_text, 0);
}

void TCheckMemoryCard::recreate_message_and_menu(const char *text, s32 sel, const char *first_entry,
                                                 const char *second_entry) {
    close_windows();
    create_message_and_menu(text, sel, first_entry, second_entry);
}

void TCheckMemoryCard::update_card_display(s32 kind, s32 sel, s32 sub_entry, s32 alt_sub_entry) {
    close_windows();
    create_card_message(kind, sel, sub_entry, alt_sub_entry);
}

s32 TCheckMemoryCard::check_card() {
    s32 flags;

    if (TAdPlayerLoadGC::probe_card_slot(0) == 0) {
        status_checked = 0;
        return CHECK_MEMORY_CARD_STATUS_NO_CARD;
    }
    if (TAdPlayerLoadGC::probe_and_check_card(0) == 0) {
        status_checked = 0;
        return CHECK_MEMORY_CARD_STATUS_CHECK_FAILED;
    }
    if (poll_memcard_result(0) != 0) {
        busy_count++;
        status_checked = 0;
        return CHECK_MEMORY_CARD_STATUS_BUSY;
    }
    busy_count = 0;
    if (TAdPlayerLoadGC::check_memcard_status(0) != MEMCARD_RESULT_OK) {
        status_checked = 0;
        return CHECK_MEMORY_CARD_STATUS_MEMCARD_ERROR;
    }
    if (status_checked != 0) {
        return status;
    }
    status_checked = 1;
    flags = check_player_data();
    if (system_file_only != 0) {
        if (has_no_system_file(0) == 0) {
            flags |= CHECK_MEMORY_CARD_STATUS_SAVE_FILE_MISSING;
        }
    } else if (has_no_save_files(0) == 0) {
        flags |= CHECK_MEMORY_CARD_STATUS_SAVE_FILE_MISSING;
    }
    return flags;
}

s32 TCheckMemoryCard::check_player_data() {
    s32 flags = 0;
    switch (TAdSinglePlyChrSelectGC::verify_card_player_data()) {
    case -2:
        flags |= CHECK_MEMORY_CARD_STATUS_SAVE_FILE_MISSING | CHECK_MEMORY_CARD_STATUS_SAVE_FILES_CORRUPT;
        break;
    case -3:
    case -1:
        flags |= CHECK_MEMORY_CARD_STATUS_SAVE_FILE_MISSING;
        break;
    }
    return flags;
}

s32 TCheckMemoryCard::has_no_system_file(s32 chan) {
    if (TAdPlayerLoadGC::find_card_file(chan, pso_system_card_filename) != MEMCARD_RESULT_OK) {
        return 0;
    }
    return 1;
}

s32 TCheckMemoryCard::has_no_save_files(s32 chan) {
    if (TAdPlayerLoadGC::find_card_file(chan, pso_system_card_filename) != MEMCARD_RESULT_OK ||
        TAdPlayerLoadGC::find_card_file(chan, pso_character_card_filename.filename) != MEMCARD_RESULT_OK ||
        TAdPlayerLoadGC::find_card_file(chan, pso_guildcard_card_filename.filename) != MEMCARD_RESULT_OK) {
        return 0;
    }
    return 1;
}

s32 TCheckMemoryCard::is_card_ready() {
    return card_ready == 1;
}

void TCheckMemoryCard::select_main_window_controller() {
    use_main_ctrl = 1;
}

void TCheckMemoryCard::enable_prompt() {
    prompt = 1;
}

s32 TCheckMemoryCard::prompt_was_accepted() {
    return prompt_accepted;
}
