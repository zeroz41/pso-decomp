#ifndef PSO_UI_FRONTEND_TADMULTIPLYCHRSELECTGC_H
#define PSO_UI_FRONTEND_TADMULTIPLYCHRSELECTGC_H

#include <stddef.h>
#include "types.h"
struct NJS_POINT2;
struct ControllerInputContext;
#include "pso/system/task/TObject.h"
#include "pso/ui/frontend/TAdChrSelASlotMode.h"
#include "pso/ui/frontend/TAdChrSelPlayerLayoutMode.h"
#include "pso/ui/frontend/GameModeScene.h"

struct TAdChrSelASlotGC;
struct TAdChrSelBSlotGC;
class TAdSelectCurGC;
class TAdFadeGC;
class TAdGuideTxtGC;
class TAdGameStartGC;
struct TAdChrSelPlyPlateGC;
struct TAdPlyPltAnimCtrlGC;
struct TAdChrMoveEffectGC;
struct TAdPlyPltAnimCtrlGC;
class TAdFadeGC;

class TAdChrSelPlayerGC;
struct TWindowMenu;
struct TWindowMessageYesNo;

// Lines of the character choice menu (create_choice_menu); the texts are 2-5 of TEXT_GROUP_MULTI_CHARACTER_SELECT.
enum TAdMultiPlyChrSelectGC_choice {
    MULTI_CHR_MENU_CHOICE_PLAY,             // "Play with this"
    MULTI_CHR_MENU_CHOICE_RETURN_TO_SLOT_B, // "Return to Slot B"
    MULTI_CHR_MENU_CHOICE_DELETE,           // "Delete"
    MULTI_CHR_MENU_CHOICE_CANCEL,           // "Cancel"
};

// The constructor mode: which of the three uses of the scene create_mode_scene opens.
enum TAdMultiPlyChrSelectGC_mode {
    MULTI_PLY_CHR_SELECT_MODE_SELECT = 0, // the players pick their characters before the game
    MULTI_PLY_CHR_SELECT_MODE_SAVE = 1,   // "Save Character Data", with the slot B window
    MULTI_PLY_CHR_SELECT_MODE_CHANGE = 2, // from the change menu; goes back to it
};

// What run_state_28 (MULTI_PLY_CHR_SELECT_STATE_EXIT) does on leaving the scene.
enum TAdMultiPlyChrSelectGC_exit_action {
    MULTI_PLY_CHR_SELECT_EXIT_OPENING_MOVIE = 0,
    MULTI_PLY_CHR_SELECT_EXIT_CONFIRM = 1, // collects the players' slots and opens the confirm scene
    MULTI_PLY_CHR_SELECT_EXIT_NONE = 2,
};

// run_task's state handlers. States 0-28 serve MODE_SELECT and MODE_CHANGE, 29-38 MODE_SAVE. "Move" brings a
// character from the slot B card to a play slot; "return" takes it back (texts of TEXT_GROUP_MULTI_CHARACTER_SELECT).
enum TAdMultiPlyChrSelectGC_state {
    // update_state_serial: until the slot A window is READY
    MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_WINDOW = 0,
    // run_state_1: the plate's four card slots and three play slots
    MULTI_PLY_CHR_SELECT_STATE_ADD_SLOT_POSITIONS = 1,
    // update_button_input: the guide_state lines until two controllers are in
    MULTI_PLY_CHR_SELECT_STATE_WAIT_CONTROLLERS_UNUSED = 2,
    // run_state_3: the players pick their slots
    MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT = 3,
    // update_card_confirm: a_slot's prompt for an empty slot; yes leaves for the opening movie
    MULTI_PLY_CHR_SELECT_STATE_CREATE_CHARACTER_PROMPT = 4,
    // update_state_option: TAdMultiPlyChrSelectGC_choice
    MULTI_PLY_CHR_SELECT_STATE_CHOICE_MENU = 5,
    // update_card_select: TEMPORARY_DELETE_PROMPT, "Is it OK to temporary delete character?"
    MULTI_PLY_CHR_SELECT_STATE_DELETE_PROMPT = 6,
    // update: a_slot's prompt for a transferred character; yes clears the entry and saves
    MULTI_PLY_CHR_SELECT_STATE_TRANSFERRED_PROMPT = 7,
    // close_windows: until the slot A window is back at NO_CARD
    MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_A_SAVE = 8,
    // open_char_select: an empty play slot was picked; open_windows
    MULTI_PLY_CHR_SELECT_STATE_OPEN_SLOT_B_WINDOW = 9,
    // init_windows: "Return to Slot B" was chosen; sets move_requested, open_windows
    MULTI_PLY_CHR_SELECT_STATE_OPEN_SLOT_B_WINDOW_FOR_RETURN = 10,
    // reset_to_select: drops the slot B window, back to the select layout
    MULTI_PLY_CHR_SELECT_STATE_CLOSE_SLOT_B_WINDOW = 11,
    // run_state_12: until the slot B window is READY
    MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_WINDOW = 12,
    // run_state_13
    MULTI_PLY_CHR_SELECT_STATE_ADD_SLOT_B_POSITIONS = 13,
    // update_select: pick a character of slot B, or go on to RETURN_FIND_SLOT when move_requested
    MULTI_PLY_CHR_SELECT_STATE_SELECT_SLOT_B = 14,
    // update_state_wait_card: MOVE_CHARACTER_PROMPT, "Would you like to move this character?"
    MULTI_PLY_CHR_SELECT_STATE_MOVE_PROMPT = 15,
    // update_card_select_state: prompt for a transferred slot B character; yes clears it
    MULTI_PLY_CHR_SELECT_STATE_SLOT_B_TRANSFERRED_PROMPT = 16,
    // update_state: until the slot B window's save is done or failed
    MULTI_PLY_CHR_SELECT_STATE_MOVE_WAIT_SLOT_B_SAVE = 17,
    // run_state_18: until B is pressed or the slot B window restarts
    MULTI_PLY_CHR_SELECT_STATE_MOVE_SLOT_B_SAVE_FAILED = 18,
    // handle_confirm_state: until the slot A window is back at NO_CARD
    MULTI_PLY_CHR_SELECT_STATE_MOVE_WAIT_SLOT_A_SAVE = 19,
    // run_state_20: after a cleared entry, until the slot B window is back at NO_CARD
    MULTI_PLY_CHR_SELECT_STATE_WAIT_SLOT_B_SAVE = 20,
    // update_state_move: swap_characters into one of the four slots, or ORIGINAL_NOT_IN_SLOT_B
    MULTI_PLY_CHR_SELECT_STATE_RETURN_FIND_SLOT = 21,
    // run_state_22: until the slot A window's save is done or failed
    MULTI_PLY_CHR_SELECT_STATE_RETURN_WAIT_SLOT_A_SAVE = 22,
    // run_state_23: until B is pressed or the slot B window restarts
    MULTI_PLY_CHR_SELECT_STATE_RETURN_SLOT_A_SAVE_FAILED = 23,
    // handle_cancel_state: until the slot B window's save is finished
    MULTI_PLY_CHR_SELECT_STATE_RETURN_WAIT_SLOT_B_SAVE = 24,
    // update_confirm_start: a player took a slot; back to SELECT_SLOT
    MULTI_PLY_CHR_SELECT_STATE_SLOT_CHOSEN = 25,
    // update_idle_timer: then next_state
    MULTI_PLY_CHR_SELECT_STATE_WAIT_PLATE_ANIMATION = 26,
    // run_state_27: opens the scene before this one, by mode
    MULTI_PLY_CHR_SELECT_STATE_BACK = 27,
    // run_state_28: TAdMultiPlyChrSelectGC_exit_action
    MULTI_PLY_CHR_SELECT_STATE_EXIT = 28,
    // close_and_reset: MODE_SAVE starts here; until both slot windows are READY
    MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_WINDOWS = 29,
    // run_state_30
    MULTI_PLY_CHR_SELECT_STATE_SAVE_ADD_SLOT_POSITIONS = 30,
    // run_state_31: the next used play slot from swap_search on; none left ends the scene
    MULTI_PLY_CHR_SELECT_STATE_SAVE_FIND_CHARACTER = 31,
    // update_input_state: MOVE_TO_ORIGINAL_CARD_PROMPT, "This character will be moved to the original Memory Card."
    MULTI_PLY_CHR_SELECT_STATE_SAVE_RETURN_PROMPT = 32,
    // run_state_33: swap_characters into one of the four slots, or ORIGINAL_NOT_IN_SLOT_B
    MULTI_PLY_CHR_SELECT_STATE_SAVE_FIND_SLOT = 33,
    // handle_input: ORIGINAL_NOT_IN_SLOT_B, "Original character data is not in Slot B", until A or B
    MULTI_PLY_CHR_SELECT_STATE_SAVE_ORIGINAL_MISSING_NOTICE = 34,
    // run_state_35: until the slot A window's save is done or failed
    MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_A_SAVE = 35,
    // check_cancel_input: until B is pressed or the slot B window restarts
    MULTI_PLY_CHR_SELECT_STATE_SAVE_SLOT_A_SAVE_FAILED = 36,
    // run_state_37: until the slot B window's save is finished
    MULTI_PLY_CHR_SELECT_STATE_SAVE_WAIT_SLOT_B_SAVE = 37,
    // request_scene_change: open_time_set_scene
    MULTI_PLY_CHR_SELECT_STATE_SAVE_LEAVE = 38,
    MULTI_PLY_CHR_SELECT_STATE_COUNT = 39,
};

// TAdMultiPlyChrSelectGC::guide_state: the guide line update_button_input
// (MULTI_PLY_CHR_SELECT_STATE_WAIT_CONTROLLERS_UNUSED) shows while it waits for the controllers;
// initialize_selection_state starts at READY.
enum TAdMultiPlyChrSelectGC_guide_state {
    MULTI_PLY_CHR_GUIDE_NO_CONTROLLER_1 = 0,     // "There is no Controller in Controller Socket 1."
    MULTI_PLY_CHR_GUIDE_NEEDS_2_CONTROLLERS = 1, // "Requires at least 2 Controllers."
    MULTI_PLY_CHR_GUIDE_READY = 2,               // the cursor's own guide text
};

struct TAdMultiPlyChrSelectGC : public TObject {
    static const char *name;
    static TAdMultiPlyChrSelectGC *instance;
    static s32 selected_slot;
    static s32 select_mode;
    static s32 selected_slot_order[4];

    struct SlotGridPosition {
        s32 card_slot;
        s32 cursor_column;
    };

    TAdMultiPlyChrSelectGC(TObject *, TAdMultiPlyChrSelectGC_mode);
    virtual ~TAdMultiPlyChrSelectGC();
    static TAdChrSelPlayerGC *get_or_create_player(TObject *parent, TAdChrSelPlayerGC_layout_mode mode, s32 index,
                                                   s32 slot);
    void create_widgets();
    void update_guide_text(s32);
    virtual void render();
    s32 state_frames;                        // 0x1C  frames in the current state; run_task zeroes it on a state change
    TAdMultiPlyChrSelectGC_state state;      // 0x20  index into run_task's state handler table
    TAdMultiPlyChrSelectGC_state prev_state; // 0x24  state before this frame's handler ran
    TAdMultiPlyChrSelectGC_state next_state; // 0x28  state update_idle_timer moves to once the wait ends
    TAdMultiPlyChrSelectGC_exit_action exit_action; // 0x2C  what run_state_28 does on leaving
    s32 last_card_slot;                             // 0x30  player_plate's active card slot when last checked
    s32 last_cursor;                                // 0x34  player_plate's cursor when last checked
    s32 swap_slot;                                  // 0x38  slot passed to swap_characters (swap_search + 4)
    s32 controllers_ready;                          // 0x3C  run_task: port 0 connected and at least two players ready
    s32 show_flag_notice; // 0x40  the slot under the cursor has data flag 1 set (guide lines NOT_CLOSED_NORMALLY / ITEM_DATA_ELIMINATED)
    TAdMultiPlyChrSelectGC_guide_state guide_state; // 0x44  which guide line is shown
    TAdMultiPlyChrSelectGC_mode mode;               // 0x48  constructor mode; switch in create_widgets and run_state_27
    s32 cursor;                                     // 0x4C  get_clamped_cursor() of this frame
    s32 move_requested; // 0x50  "move" was chosen from the choice menu; update_select starts the move
    s32 move_finished;  // 0x54  cleared while a move is pending or found no free slot
    s32 swap_search;    // 0x58  first extra slot (0..2) the swap search starts from
    TAdChrSelPlyPlateGC *player_plate;
    TAdChrSelPlayerGC *player_preview;
    TAdGuideTxtGC *guide;
    void handle_event(game_mode_scene_id previous_scene);
    void initialize_selection_state(TAdMultiPlyChrSelectGC_mode mode);
    static TAdChrSelPlyPlateGC *get_card_instance();
    static void reset_slot_selection_table();
    static void split_slot_index(s32 slot_index, s32 *out_cursor_column, s32 *out_card_slot);
    static void init();
    static s32 count_ready();
    static void remove_selected_slot(s32 slot);
    static s32 get_clamped_cursor();
    static void reset_slot_selections();
    static s32 count_selected_slots();
    static s32 get_multiplayer_character_slot(s32 slot);
    static void deselect_slot(s32 slot);
    static s32 is_controller_connected(s32 port);
    static s32 get_last_selected_player();
    TAdMultiPlyChrSelectGC_state get_current_state();
    static TAdMultiPlyChrSelectGC *get_state();
    static TAdMultiPlyChrSelectGC *get_or_create(TObject *parent, TAdMultiPlyChrSelectGC_mode mode);
    static TAdPlyPltAnimCtrlGC *get_selected_slot();
    static void render(void *self);
    TWindowMessageYesNo *create_confirm_window(s32 slot);
    TWindowMenu *create_choice_menu();
    void collect_player_slots();
    s32 get_state_result();
    u8 *format_player_number_text(s32 player_number);
    void request_scene_change();
    void check_cancel_input();
    void handle_input();
    void update_input_state();
    void close_and_reset();
    void update_idle_timer();
    void update_confirm_start();
    void handle_cancel_state();
    void update_state_move();
    void handle_confirm_state();
    void update_state();
    void update_card_select_state();
    void update_state_wait_card();
    void update_select();
    void reset_to_select();
    void update_button_input();
    void update_state_serial();
    void run_state_1();
    void run_state_3();
    void update();
    void run_state_12();
    void run_state_13();
    void run_state_18();
    void run_state_20();
    void run_state_22();
    void run_state_23();
    void run_state_27();
    void run_state_28();
    void run_state_30();
    void run_state_31();
    void run_state_33();
    void run_state_35();
    void run_state_37();
    s32 cursor_to_card_index(s32 cursor);
    TWindowMenu *create_moving_notice(const NJS_POINT2 *desc);
    TWindowMenu *create_full_notice(const NJS_POINT2 *desc);
    TWindowMessageYesNo *create_yes_no_dialog();
    TWindowMessageYesNo *create_delete_prompt();
    virtual void run_task();
    static TAdChrMoveEffectGC *get_global_state();
    static game_mode_scene_id get_previous_scene();
    static int get_chr_select_state();
    static TAdChrMoveEffectGC *get_move_effect(TObject *ad_chr_move_effect_gc);
    static TAdChrSelASlotGC *get_or_create_slot_window(TObject *parent, TAdChrSelASlotGC_mode mode);
    TAdChrSelASlotGC *a_slot;      // 0x68  get_or_create_slot_window
    TAdChrSelBSlotGC *b_slot;      // 0x6C  TAdChrSelBSlotGC::create
    TAdSelectCurGC *select_cursor; // 0x70
    TAdFadeGC *fade_task;
    TAdGameStartGC *game_start;
    TWindowMenu *choice_menu;                     // 0x7C  create_choice_menu (4 entries)
    TWindowMenu *moving_notice;                   // 0x80  create_moving_notice, shown while a character moves
    TWindowMenu *full_notice;                     // 0x84  create_full_notice, shown when no free slot was found
    TWindowMessageYesNo *confirm_window;          // 0x88  create_confirm_window
    TWindowMessageYesNo *yes_no_prompt;           // 0x8C  a_slot->open_yes_no_window for a transferred character
    TWindowMessageYesNo *create_character_prompt; // 0x90  a_slot->open_create_character_prompt
    TWindowMessageYesNo *yes_no_dialog;           // 0x94  create_yes_no_dialog, swap search prompt
    TWindowMessageYesNo *delete_prompt;           // 0x98  create_delete_prompt, choice menu entry 2
    s32 resumed;                                  // 0x9C  set by handle_event when returning to the scene
    void open_windows();
    void init_windows();
    void open_char_select();
    void close_windows();
    void update_card_select();
    void update_state_option();
    void update_card_confirm();
};

LAYOUT_ASSERT(TAdMultiPlyChrSelectGC_size, sizeof(TAdMultiPlyChrSelectGC) == 0xA0);
LAYOUT_ASSERT(TAdMultiPlyChrSelectGC_player_preview_offset, offsetof(TAdMultiPlyChrSelectGC, player_preview) == 0x60);
LAYOUT_ASSERT(TAdMultiPlyChrSelectGC_unk_68_offset, offsetof(TAdMultiPlyChrSelectGC, a_slot) == 0x68);
LAYOUT_ASSERT(TAdMultiPlyChrSelectGC_m_6c_offset, offsetof(TAdMultiPlyChrSelectGC, b_slot) == 0x6C);

// Set when a player picks a slot in the multi-player character select; the story select goes back
// to that scene while it is set (names inferred from those uses).
extern s32 multi_chr_select_slot_chosen;
int is_multi_chr_select_slot_chosen();
void clear_multi_chr_select_slot_chosen();

#endif
