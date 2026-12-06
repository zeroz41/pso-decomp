#ifndef PSO_UI_FRONTEND_TADCHRSELASLOTGC_H
#define PSO_UI_FRONTEND_TADCHRSELASLOTGC_H

#include <stddef.h>
#include "types.h"
struct NJS_POINT2;
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/TAdChrSelASlotMode.h"

struct CharacterSlotPosition;

class TAdSubPlyItemGC;
class TAdChrSelMovePlateGC;
class TAdPlyChrSelPlateGC;
class TAdChrSelSlotGC;
class TAdDrawLineCtrl;
class TAdPlayerLoadGC;
class TWindowBase;
struct TWindowMessageYesNo;
struct PlayerSlotLabel;

// TAdChrSelASlotGC::state: the index into run_task's handler table.
enum TAdChrSelASlotGC_state {
    CHR_SEL_A_SLOT_STATE_CLOSED = 0, // close_windows: everything closed
    // The slot A card checks: each shows its slot message while the card check state stays there.
    CHR_SEL_A_SLOT_STATE_NO_CARD = 1,
    CHR_SEL_A_SLOT_STATE_UNSUPPORTED_DEVICE = 2,
    CHR_SEL_A_SLOT_STATE_INCOMPATIBLE = 3,
    CHR_SEL_A_SLOT_STATE_DAMAGED = 4,
    CHR_SEL_A_SLOT_STATE_CORRUPT = 5,
    CHR_SEL_A_SLOT_STATE_CHARACTER_FILE_CORRUPT = 6,
    CHR_SEL_A_SLOT_STATE_NO_CHARACTER_FILE = 7,
    CHR_SEL_A_SLOT_STATE_SYSTEM_FILE_CORRUPT = 8,
    CHR_SEL_A_SLOT_STATE_NO_SYSTEM_FILE = 9,
    CHR_SEL_A_SLOT_STATE_CHARACTER_DATA_CORRUPT = 10,
    CHR_SEL_A_SLOT_STATE_PSO12_CHARACTER_FILE = 11,
    // Until the card check reaches CARD_CHECK_STATE_A_READY; then places the plates.
    CHR_SEL_A_SLOT_STATE_WAIT_CARD_READY = 12,
    CHR_SEL_A_SLOT_STATE_FILL_SLOT_ENTRIES = 13,  // until the plate is ready; then fills in the character entries
    CHR_SEL_A_SLOT_STATE_READY = 14,              // the creator polls for this
    CHR_SEL_A_SLOT_STATE_START_SAVE = 15,         // set by the creator: saves the character file ...
    CHR_SEL_A_SLOT_STATE_WAIT_SAVE = 16,          // ... and goes back to NO_CARD when the card is idle
    CHR_SEL_A_SLOT_STATE_START_CHECKED_SAVE = 17, // set by the creator: saves the character file ...
    CHR_SEL_A_SLOT_STATE_WAIT_CHECKED_SAVE = 18,  // ... and waits for the card
    CHR_SEL_A_SLOT_STATE_SAVE_FAILED = 19,        // the save found the card damaged
    CHR_SEL_A_SLOT_STATE_SAVE_DONE = 20,
    CHR_SEL_A_SLOT_STATE_COUNT = 21,
};

struct TAdChrSelASlotGC : public TObject {
    static const char *name;
    TAdChrSelASlotGC(TObject *parent, TAdChrSelASlotGC_mode mode);
    virtual ~TAdChrSelASlotGC();
    virtual void render();
    virtual void run_task();
    s32 state_frames;
    TAdChrSelASlotGC_mode mode;
    TAdChrSelASlotGC_state state;
    TAdChrSelASlotGC_state prev_state;
    TAdChrSelSlotGC *slot_gc; // 0x2C
    TAdPlayerLoadGC *player_load;
    static void render(void *self);
    s32 is_character_transferred(u32 i);
    s32 get_plate_value_for_slot(TAdChrSelASlotGC_mode mode);
    PlayerSlotLabel *build_slot_entry(s32 index, s32 slot, const CharacterSlotPosition *pos);
    TWindowBase *create_format_failed_window(s32 kind);
    TWindowBase *create_not_formatted_window(s32 kind);
    TWindowBase *create_formatted_window(s32 kind);
    TWindowMessageYesNo *open_confirm_message(s32 kind, s32 client_id);
    TWindowMessageYesNo *create_message_window(s32 kind, s32 client_id);
    TWindowMessageYesNo *create_format_message_window(NJS_POINT2 *pos, s32 client_id);
    TWindowMessageYesNo *open_replace_character_prompt(NJS_POINT2 *pos, s32 client_id);
    TWindowMessageYesNo *open_yes_no_window(NJS_POINT2 *pos, s32 client_id);
    TWindowMessageYesNo *open_create_character_prompt(NJS_POINT2 *pos);
    TWindowBase *create_slot_message_window(s32 kind, s32 text);
    void run_state_20();
    void run_state_19();
    void update_load_state();
    void set_state();
    TAdChrSelASlotGC_state get_state();
    void set_state(TAdChrSelASlotGC_state value);
    void check_load_state();
    void init_selection();
    void run_state_14();
    void populate_slot_entries();
    void push_plate_positions();
    void update_window_78();
    void update_window_7c();
    void update_window_74();
    void update_window_70();
    void update_window_6c();
    void update_slot5();
    void update_slot4();
    void update_slot3();
    void update_slot2();
    void update_slot1();
    void show_no_card_message();
    void close_windows();
    void create_children(TAdChrSelASlotGC_mode new_mode);
    void init(TAdChrSelASlotGC_mode new_mode);
    void forward_slot_selection(void *a1, void *a2);
    TAdPlyChrSelPlateGC *plate_a; // 0x34  slot A plate (modes PLATE_A and PLATES_A_AND_B)
    TAdPlyChrSelPlateGC *plate_b; // 0x38  slot B plate (modes PLATES_A_AND_B and PLATE_B)
    TAdSubPlyItemGC *player_items;
    TAdSubPlyItemGC *player_items_b;  // 0x40
    TAdChrSelMovePlateGC *move_plate; // 0x44
    TAdDrawLineCtrl *draw_line[3];    // 0x48
    TWindowBase *wait_message[11];    // 0x54  message i shows text 2 * i while the card load waits on step i
};

LAYOUT_ASSERT(TAdChrSelASlotGC_size, sizeof(TAdChrSelASlotGC) == 0x80);
LAYOUT_ASSERT(TAdChrSelASlotGC_state_offset, offsetof(TAdChrSelASlotGC, state) == 0x24);
LAYOUT_ASSERT(TAdChrSelASlotGC_wait_message_offset, offsetof(TAdChrSelASlotGC, wait_message) == 0x54);
extern TAdChrSelASlotGC *chr_sel_a_slot_instance;

#endif
