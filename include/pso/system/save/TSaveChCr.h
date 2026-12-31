#ifndef PSO_SYSTEM_SAVE_TSAVECHCR_H
#define PSO_SYSTEM_SAVE_TSAVECHCR_H

#include "pso/system/task/TObject.h"
#include "types.h"

struct TWindowMessage;
class TAdBackGC;
class TAdBackTxtGC;

class TSaveChCr : public TObject {
public:
    // state_index, the row of save_chcr_state_actions. Named after the message each state opens on entry and
    // what its task waits for.
    enum state_id {
        STATE_CHECK_CARD = 0,
        STATE_SAVE_FILE_MISSING = 1,
        STATE_SAVING = 2,
        STATE_SAVE_FAILED_UNUSED = 3,
        STATE_CLOSE = 4,
        STATE_COUNT = 5,
    };

    // The messages of set_message_by_index: "No Memory Card detected in Slot A", the save file missing text,
    // "Saving." and the save failed text.
    enum message_id {
        MESSAGE_NO_CARD = 0,
        MESSAGE_SAVE_FILE_MISSING = 1,
        MESSAGE_SAVING = 2,
        MESSAGE_SAVE_FAILED = 3,
        MESSAGE_COUNT = 4,
    };

    // The bits of card_status, from poll_memcard_status: no card in the slot, the card is still busy, or a
    // card check failed. The low bits of TCheckMemoryCard::status_id, but here CHECK_FAILED also covers what
    // TCheckMemoryCard::check_card reports apart (card status error, save files missing or corrupt).
    enum card_status_id {
        CARD_STATUS_NO_CARD = 0x1,
        CARD_STATUS_BUSY = 0x2,
        CARD_STATUS_CHECK_FAILED = 0x4,
    };

    static const char *class_name;
    TSaveChCr(TObject *parent, s32 mode);
    virtual ~TSaveChCr();
    s32 poll_memcard_status();
    virtual void run_task();
    state_id state_index;
    // 0 saves the character; otherwise it is loaded back from the card.
    s32 mode;
    s32 read_fail_count;
    s32 status_checked;
    s32 card_status;
    TAdBackGC *backdrop;
    TAdBackTxtGC *backdrop_text;
    s32 timer;
    TWindowMessage *owned_window;

public:
    void show_message(message_id message);
    void set_message_by_index(message_id message);
    void open_message_window(const char *text);
    void update_close();
    void update_save_failed();
    void enter_save_failed();
    void update_saving();
    void enter_saving();
    void enter_save_file_missing();
    void update_check_card();
    void enter_check_card();
    void update_save_file_missing();
    void enter_close();
    s32 has_save_files();
    s32 is_confirm_pressed();
    s32 load_card_character();
    void close_window();
    void create_backgrounds();
    s32 save_character();
    void set_state(state_id next_state);
    static TSaveChCr *create(s32 mode);
};

typedef void (TSaveChCr::*TSaveChCrStateAction)();

struct TSaveChCrStateActions {
    TSaveChCrStateAction first;
    TSaveChCrStateAction task;
};

#include <stddef.h>
LAYOUT_ASSERT(SaveChCrSize, sizeof(TSaveChCr) == 0x40);
LAYOUT_ASSERT(TSaveChCr_owned_window_offset, offsetof(TSaveChCr, owned_window) == 0x3c);
LAYOUT_ASSERT(TSaveChCr_state_index_offset, offsetof(TSaveChCr, state_index) == 0x1c);
LAYOUT_ASSERT(TSaveChCr_card_status_offset, offsetof(TSaveChCr, card_status) == 0x2c);
LAYOUT_ASSERT(TSaveChCr_timer_offset, offsetof(TSaveChCr, timer) == 0x38);
LAYOUT_ASSERT(TSaveChCrActionSize, sizeof(TSaveChCrStateAction) == 12);
LAYOUT_ASSERT(TSaveChCrEntrySize, sizeof(TSaveChCrStateActions) == 24);
LAYOUT_ASSERT(TSaveChCrStateTaskOffset, offsetof(TSaveChCrStateActions, task) == 12);

// Text group and entry of each message set_message_by_index shows.
struct SaveChCrMessageText {
    s32 group;
    s32 entry;
};

extern TSaveChCrStateActions save_chcr_state_actions[];

#endif
