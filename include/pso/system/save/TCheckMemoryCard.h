#ifndef PSO_SYSTEM_SAVE_TCHECKMEMORYCARD_H
#define PSO_SYSTEM_SAVE_TCHECKMEMORYCARD_H

#include "types.h"
#include "pso/system/task/TObject.h"

struct TWindowMenu;
struct TWindowMessage;

// TCheckMemoryCard::state: index into the state table (enter / run handlers).
enum TCheckMemoryCard_state {
    CHECK_MEMORY_CARD_STATE_DISPLAY = 0, // close_and_update_display / update_display_state
    CHECK_MEMORY_CARD_STATE_MESSAGE = 1, // enter_message_state / run_message_state
    CHECK_MEMORY_CARD_STATE_POLL = 2,    // enter_poll_state / poll_card_status
    CHECK_MEMORY_CARD_STATE_PROMPT = 3,  // enter_prompt_state / handle_menu_selection
};

// check_card() result bits.
enum TCheckMemoryCard_status {
    CHECK_MEMORY_CARD_STATUS_NO_CARD = 0x01,       // TAdPlayerLoadGC::probe_card_slot failed
    CHECK_MEMORY_CARD_STATUS_BUSY = 0x02,          // poll_memcard_result: still busy
    CHECK_MEMORY_CARD_STATUS_CHECK_FAILED = 0x04,  // TAdPlayerLoadGC::probe_and_check_card failed
    CHECK_MEMORY_CARD_STATUS_MEMCARD_ERROR = 0x08, // TAdPlayerLoadGC::check_memcard_status failed
    // The save files are missing or the player data doesn't verify (TEXT_GAME_MESSAGES_SAVE_FILE_MISSING).
    CHECK_MEMORY_CARD_STATUS_SAVE_FILE_MISSING = 0x10,
    CHECK_MEMORY_CARD_STATUS_SAVE_FILES_CORRUPT = 0x20, // TEXT_GAME_MESSAGES_SAVE_FILES_CORRUPT
};

// Task that keeps checking the memory card in slot A and shows a message window while a check fails.
struct TCheckMemoryCard : public TObject {
    static const char *class_name;
    TCheckMemoryCard(TObject *parent, void *context, s32 main_ctrl, s32 system_only);
    virtual ~TCheckMemoryCard();
    virtual void render();
    virtual void run_task();

    static TCheckMemoryCard *create_system_file_check(TObject *parent, void *context, s32 main_ctrl);
    static TCheckMemoryCard *create(TObject *parent, void *context, s32 main_ctrl);

    s32 prompt_was_accepted();
    void enable_prompt();
    void select_main_window_controller();
    s32 is_card_ready();
    static s32 has_no_save_files(s32 chan);
    static s32 has_no_system_file(s32 chan);

    s32 check_player_data();
    s32 check_card();
    void update_card_display(s32 kind, s32 sel, s32 sub_entry, s32 alt_sub_entry);
    void recreate_message_and_menu(const char *text, s32 sel, const char *first_entry, const char *second_entry);
    void create_card_message(s32 kind, s32 sel, s32 sub_entry, s32 alt_sub_entry);
    void create_message_and_menu(const char *text, s32 sel, const char *first_entry, const char *second_entry);
    void close_windows();
    void set_state(TCheckMemoryCard_state new_state);
    void reset();
    void poll_card_status();
    void enter_poll_state();
    void run_message_state();
    void enter_message_state();
    void handle_menu_selection();
    void enter_prompt_state();
    void update_display_state();
    void close_and_update_display();

    s32 system_file_only;           // 0x1C: check_card() looks for the system file only, not for all three save files
    TCheckMemoryCard_state state;   // 0x20: index into the state table
    s32 busy_count;                 // 0x24: consecutive check_card() calls that found the card busy
    s32 status;                     // 0x28: check_card() result bits; 0 when every check passed
    s32 status_checked;             // 0x2C: the save files of the inserted card were already checked
    TWindowMessage *message_window; // 0x30
    TWindowMenu *menu_window;       // 0x34
    s32 close_wait;                 // 0x38: set to 7 when a window closes, counted down by run_task
    s32 card_ready;                 // 0x3C: 1 while the poll state sees a card that passes every check
    s32 prompt;                     // 0x40: failed checks go to the menu state instead of the message state
    s32 prompt_accepted;            // 0x44: menu entry 0 was chosen
    void *pad_48;
    s32 use_main_ctrl; // 0x4C: windows are created under the main window control
    u8 pad_50[0x200];
};

LAYOUT_ASSERT(TCheckMemoryCard_size, sizeof(TCheckMemoryCard) == 0x250);

#include <stddef.h>
LAYOUT_ASSERT(TCheckMemoryCard_system_file_only_offset, offsetof(TCheckMemoryCard, system_file_only) == 0x1C);
LAYOUT_ASSERT(TCheckMemoryCard_state_offset, offsetof(TCheckMemoryCard, state) == 0x20);
LAYOUT_ASSERT(TCheckMemoryCard_busy_count_offset, offsetof(TCheckMemoryCard, busy_count) == 0x24);
LAYOUT_ASSERT(TCheckMemoryCard_status_offset, offsetof(TCheckMemoryCard, status) == 0x28);
LAYOUT_ASSERT(TCheckMemoryCard_status_checked_offset, offsetof(TCheckMemoryCard, status_checked) == 0x2C);
LAYOUT_ASSERT(TCheckMemoryCard_message_window_offset, offsetof(TCheckMemoryCard, message_window) == 0x30);
LAYOUT_ASSERT(TCheckMemoryCard_menu_window_offset, offsetof(TCheckMemoryCard, menu_window) == 0x34);
LAYOUT_ASSERT(TCheckMemoryCard_close_wait_offset, offsetof(TCheckMemoryCard, close_wait) == 0x38);
LAYOUT_ASSERT(TCheckMemoryCard_card_ready_offset, offsetof(TCheckMemoryCard, card_ready) == 0x3C);
LAYOUT_ASSERT(TCheckMemoryCard_prompt_offset, offsetof(TCheckMemoryCard, prompt) == 0x40);
LAYOUT_ASSERT(TCheckMemoryCard_prompt_accepted_offset, offsetof(TCheckMemoryCard, prompt_accepted) == 0x44);
LAYOUT_ASSERT(TCheckMemoryCard_use_main_ctrl_offset, offsetof(TCheckMemoryCard, use_main_ctrl) == 0x4C);

// Text of one card message: the entry is replaced by keyboard_entry while the keyboard controller is in use.
struct CheckMemoryCardText {
    s32 group;
    s32 entry;
    s32 keyboard_entry;
};

// One entry per state: enter is called by set_state, run by run_task every frame.
struct CheckMemoryCardState {
    void (TCheckMemoryCard::*enter)();
    void (TCheckMemoryCard::*run)();
};

#endif
