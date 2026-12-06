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

// TAdChrSelBSlotGC::state: the index into run_task's handler table.
enum TAdChrSelBSlotGC_state {
    CHR_SEL_B_SLOT_STATE_CLOSED = 0, // reset_windows: everything closed
    // The slot B card checks: each shows its slot message while the card check state stays there.
    CHR_SEL_B_SLOT_STATE_NO_CARD = 1,
    CHR_SEL_B_SLOT_STATE_UNSUPPORTED_DEVICE = 2,
    CHR_SEL_B_SLOT_STATE_INCOMPATIBLE = 3,
    CHR_SEL_B_SLOT_STATE_DAMAGED = 4,
    CHR_SEL_B_SLOT_STATE_CORRUPT = 5,        // the card needs formatting: opens the format prompt
    CHR_SEL_B_SLOT_STATE_FORMAT_PROMPT = 6,  // yes opens the confirmation, no or cancel goes to NOT_FORMATTED
    CHR_SEL_B_SLOT_STATE_NOT_FORMATTED = 7,  // shows the "not formatted" message
    CHR_SEL_B_SLOT_STATE_FORMAT_CONFIRM = 8, // yes starts the format, no or cancel goes to NOT_FORMATTED
    CHR_SEL_B_SLOT_STATE_FORMATTING = 9,     // until the format ends
    CHR_SEL_B_SLOT_STATE_FORMATTED = 10,     // until a button press
    CHR_SEL_B_SLOT_STATE_FORMAT_FAILED = 11, // until a button press
    // The slot B file checks.
    CHR_SEL_B_SLOT_STATE_CHARACTER_FILE_CORRUPT = 12,
    CHR_SEL_B_SLOT_STATE_NO_CHARACTER_FILE = 13,
    CHR_SEL_B_SLOT_STATE_SYSTEM_FILE_CORRUPT = 14,
    CHR_SEL_B_SLOT_STATE_NO_SYSTEM_FILE = 15,
    CHR_SEL_B_SLOT_STATE_CHARACTER_DATA_CORRUPT = 16,
    CHR_SEL_B_SLOT_STATE_PSO12_CHARACTER_FILE = 17,
    // Until the card check reaches CARD_CHECK_STATE_B_READY; then places the plates.
    CHR_SEL_B_SLOT_STATE_WAIT_CARD_READY = 18,
    // Until the plate is ready; then fills in the character entries.
    CHR_SEL_B_SLOT_STATE_FILL_SLOT_ENTRIES = 19,
    CHR_SEL_B_SLOT_STATE_READY = 20,              // the creator polls for this
    CHR_SEL_B_SLOT_STATE_START_CHECKED_SAVE = 21, // set by the creator: saves ...
    CHR_SEL_B_SLOT_STATE_START_CLOSING_SAVE = 22, // set by the creator: saves ...
    CHR_SEL_B_SLOT_STATE_WAIT_CHECKED_SAVE = 23,  // ... and waits for the card
    CHR_SEL_B_SLOT_STATE_SAVE_FAILED = 24,        // the save got MEMCARD_RESULT_UNSUPPORTED_DEVICE
    CHR_SEL_B_SLOT_STATE_SAVE_DONE = 25,          // back to NO_CARD once the card check restarts
    CHR_SEL_B_SLOT_STATE_WAIT_CLOSING_SAVE = 26,  // ... and goes to CLOSED when the card is idle
    CHR_SEL_B_SLOT_STATE_START_SAVE = 27,         // set by the creator: saves ...
    CHR_SEL_B_SLOT_STATE_WAIT_SAVE = 28,          // ... and waits for the card
    CHR_SEL_B_SLOT_STATE_SAVE_FINISHED = 29,      // the creator polls for this
    CHR_SEL_B_SLOT_STATE_COUNT = 30,
};

struct TAdChrSelBSlotGC : public TObject {
    static card_check_state published_card_check_state;
    static const char *name;
    TAdChrSelBSlotGC(TObject *parent);
    virtual ~TAdChrSelBSlotGC();
    void clear_all_fields();
    virtual void render();
    virtual void run_task();
    // state, prev_state, state_frames: names inferred from run_task (same layout as TAdChrSelASlotGC)
    TAdChrSelBSlotGC_state state;      // 0x1C
    TAdChrSelBSlotGC_state prev_state; // 0x20
    s32 state_frames;                  // 0x24
    void create_children();
    static void render(void *self);
    s32 is_character_transferred(u32 i);
    PlayerSlotLabel *build_slot_entry(s32 index, s32 slot, const CharacterSlotPosition *pos);
    void run_state_29();
    void set_load_state();
    void init();
    void reset_load_state();
    void reset_slot_state();
    void run_state_24();
    void update_load_state();
    void set_state_confirm();
    void set_state(TAdChrSelBSlotGC_state value);
    TAdChrSelBSlotGC_state get_state();
    s32 is_state_closing();
    void enter_state17();
    void run_state_20();
    void populate_slot_entries();
    void reset_plate_positions();
    void show_pso12_character_message();
    void show_character_data_corrupt_message();
    void show_no_system_file_message();
    void show_system_file_corrupt_message();
    void show_no_character_data_message();
    void show_character_file_corrupt_message();
    void wait_format_failed_dismiss();
    void check_cancel_and_close();
    void update_slot_state();
    void update_card_select();
    void show_not_formatted_message();
    void update_card_confirm();
    void show_format_prompt();
    void show_card_damaged_message();
    void show_card_incompatible_message();
    void show_unsupported_device_message();
    void close_windows();
    void reset_windows();
    static TAdChrSelBSlotGC *create(TObject *parent);
    card_check_state get_published_card_check_state();
    static TAdChrSelASlotGC *get_global_slot_data();
    TAdChrSelSlotGC *slot_gc;   // 0x28
    TAdPlyChrSelPlateGC *plate; // 0x2C
    TAdSubPlyItemGC *player_items;
    TAdChrSelMovePlateGC *move_plate;    // 0x34
    TAdDrawLineCtrl *draw_line[2];       // 0x38
    TWindowBase *wait_message[11];       // 0x40  message i shows text 2 * i + 1 while the card load waits on step i
    TWindowMessageYesNo *format_prompt;  // 0x6C  show_format_prompt
    TWindowMessageYesNo *format_confirm; // 0x70  opened when format_prompt is accepted
    TWindowBase *formatted_message;      // 0x74
    TWindowBase *not_formatted_message;  // 0x78
    TWindowBase *format_failed_message;  // 0x7C
};

LAYOUT_ASSERT(TAdChrSelBSlotGC_size, sizeof(TAdChrSelBSlotGC) == 0x80);
LAYOUT_ASSERT(TAdChrSelBSlotGC_state_offset, offsetof(TAdChrSelBSlotGC, state) == 0x1C);
LAYOUT_ASSERT(TAdChrSelBSlotGC_wait_message_offset, offsetof(TAdChrSelBSlotGC, wait_message) == 0x40);
#endif
