#ifndef PSO_UI_FRONTEND_TADCHRSELBSLOTGC_H
#define PSO_UI_FRONTEND_TADCHRSELBSLOTGC_H

#include <stddef.h>
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/CardCheckState.h"

struct CharacterSlotPosition;

class TAdSubPlyItemGC;
class TAdChrSelSlotGC;
class TAdChrSelMovePlateGC;
class TAdPlyChrSelPlateGC;
class TAdChrSelSlotGC;
class TAdChrSelASlotGC;
class TAdDrawLineCtrl;
class TWindowBase;
struct TWindowMessageYesNo;
struct PlayerSlotLabel;

struct TAdChrSelBSlotGC : public TObject {
    // state: the index into run_task's handler table.
    enum state_id {
        STATE_CLOSED = 0, // close_windows: everything closed
        // The slot B card checks: each shows its slot message while the card check state stays there.
        STATE_NO_CARD = 1,
        STATE_UNSUPPORTED_DEVICE = 2,
        STATE_INCOMPATIBLE = 3,
        STATE_DAMAGED = 4,
        STATE_CORRUPT = 5,        // the card needs formatting: opens the format prompt
        STATE_FORMAT_PROMPT = 6,  // yes opens the confirmation, no or cancel goes to NOT_FORMATTED
        STATE_NOT_FORMATTED = 7,  // shows the "not formatted" message
        STATE_FORMAT_CONFIRM = 8, // yes starts the format, no or cancel goes to NOT_FORMATTED
        STATE_FORMATTING = 9,     // until the format ends
        STATE_FORMATTED = 10,     // until a button press
        STATE_FORMAT_FAILED = 11, // until a button press
        // The slot B file checks.
        STATE_CHARACTER_FILE_CORRUPT = 12,
        STATE_NO_CHARACTER_FILE = 13,
        STATE_SYSTEM_FILE_CORRUPT = 14,
        STATE_NO_SYSTEM_FILE = 15,
        STATE_CHARACTER_DATA_CORRUPT = 16,
        STATE_PSO12_CHARACTER_FILE = 17,
        // Until the card check reaches CARD_CHECK_STATE_B_READY; then places the plates.
        STATE_WAIT_CARD_READY = 18,
        // Until the plate is ready; then fills in the character entries.
        STATE_FILL_SLOT_ENTRIES = 19,
        STATE_READY = 20,              // the creator polls for this
        STATE_START_CHECKED_SAVE = 21, // set by the creator: saves ...
        STATE_START_CLOSING_SAVE = 22, // set by the creator: saves ...
        STATE_WAIT_CHECKED_SAVE = 23,  // ... and waits for the card
        STATE_SAVE_FAILED = 24,        // the save got MEMCARD_RESULT_UNSUPPORTED_DEVICE
        STATE_SAVE_DONE = 25,          // back to NO_CARD once the card check restarts
        STATE_WAIT_CLOSING_SAVE = 26,  // ... and goes to CLOSED when the card is idle
        STATE_START_SAVE = 27,         // set by the creator: saves ...
        STATE_WAIT_SAVE = 28,          // ... and waits for the card
        STATE_SAVE_FINISHED = 29,      // the creator polls for this
        STATE_COUNT = 30,
    };

    static card_check_state published_card_check_state;
    static const char *name;
    TAdChrSelBSlotGC(TObject *parent);
    virtual ~TAdChrSelBSlotGC();
    void clear_all_fields();
    virtual void render();
    virtual void run_task();
    // state, prev_state, state_frames: names inferred from run_task (same layout as TAdChrSelASlotGC)
    state_id state;      // 0x1C
    state_id prev_state; // 0x20
    s32 state_frames;    // 0x24
    void create_children();
    static void render(void *self);
    s32 is_character_transferred(u32 i);
    PlayerSlotLabel *build_slot_entry(s32 index, s32 slot, const CharacterSlotPosition *pos);
    void update_save_finished();
    void update_wait_save();
    void start_save();
    void update_wait_closing_save();
    void update_save_done();
    void update_save_failed();
    void update_wait_checked_save();
    void start_closing_save();
    void set_state(state_id value);
    state_id get_state();
    s32 is_in_format_dialog();
    void start_checked_save();
    void update_ready();
    void populate_slot_entries();
    void reset_plate_positions();
    void update_pso12_character_file();
    void update_character_data_corrupt();
    void update_no_system_file();
    void update_system_file_corrupt();
    void update_no_character_file();
    void update_character_file_corrupt();
    void update_format_failed();
    void update_formatted();
    void update_formatting();
    void update_format_confirm();
    void update_not_formatted();
    void update_format_prompt();
    void update_corrupt();
    void update_damaged();
    void update_incompatible();
    void update_unsupported_device();
    void show_no_card_message();
    void close_windows();
    static TAdChrSelBSlotGC *create(TObject *parent);
    card_check_state get_published_card_check_state();
    static TAdChrSelASlotGC *get_global_slot_data();
    TAdChrSelSlotGC *slot_gc;   // 0x28
    TAdPlyChrSelPlateGC *plate; // 0x2C
    TAdSubPlyItemGC *player_items;
    TAdChrSelMovePlateGC *move_plate;    // 0x34
    TAdDrawLineCtrl *draw_line[2];       // 0x38
    TWindowBase *wait_message[11];       // 0x40  message i shows text 2 * i + 1 while the card load waits on step i
    TWindowMessageYesNo *format_prompt;  // 0x6C  update_corrupt
    TWindowMessageYesNo *format_confirm; // 0x70  opened when format_prompt is accepted
    TWindowBase *formatted_message;      // 0x74
    TWindowBase *not_formatted_message;  // 0x78
    TWindowBase *format_failed_message;  // 0x7C
};

LAYOUT_ASSERT(TAdChrSelBSlotGC_size, sizeof(TAdChrSelBSlotGC) == 0x80);
LAYOUT_ASSERT(TAdChrSelBSlotGC_state_offset, offsetof(TAdChrSelBSlotGC, state) == 0x1C);
LAYOUT_ASSERT(TAdChrSelBSlotGC_wait_message_offset, offsetof(TAdChrSelBSlotGC, wait_message) == 0x40);
#endif
