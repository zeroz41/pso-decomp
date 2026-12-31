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

struct TAdMultiPlyChrSelectGC : public TObject {
    // Lines of the character choice menu (create_choice_menu); the texts are 2-5 of TEXT_GROUP_MULTI_CHARACTER_SELECT.
    enum choice_id {
        CHOICE_PLAY,             // "Play with this"
        CHOICE_RETURN_TO_SLOT_B, // "Return to Slot B"
        CHOICE_DELETE,           // "Delete"
        CHOICE_CANCEL,           // "Cancel"
    };

    // The constructor mode: which of the three uses of the scene create_mode_scene opens.
    enum mode_id {
        MODE_SELECT = 0, // the players pick their characters before the game
        MODE_SAVE = 1,   // "Save Character Data", with the slot B window
        MODE_CHANGE = 2, // from the change menu; goes back to it
    };

    // What update_exit (STATE_EXIT) does on leaving the scene.
    enum exit_action_id {
        EXIT_OPENING_MOVIE = 0,
        EXIT_CONFIRM = 1, // collects the players' slots and opens the confirm scene
        EXIT_NONE = 2,
    };

    // run_task's state handlers. States 0-28 serve MODE_SELECT and MODE_CHANGE, 29-38 MODE_SAVE. "Move" brings a
    // character from the slot B card to a play slot; "return" takes it back (texts of TEXT_GROUP_MULTI_CHARACTER_SELECT).
    enum state_id {
        // until the slot A window is READY
        STATE_WAIT_SLOT_A_WINDOW = 0,
        // the plate's four card slots and three play slots
        STATE_ADD_SLOT_POSITIONS = 1,
        // the guide_state lines until two controllers are in
        STATE_WAIT_CONTROLLERS_UNUSED = 2,
        // the players pick their slots
        STATE_SELECT_SLOT = 3,
        // a_slot's prompt for an empty slot; yes leaves for the opening movie
        STATE_CREATE_CHARACTER_PROMPT = 4,
        // choice_id
        STATE_CHOICE_MENU = 5,
        // TEMPORARY_DELETE_PROMPT, "Is it OK to temporary delete character?"
        STATE_DELETE_PROMPT = 6,
        // a_slot's prompt for a transferred character; yes clears the entry and saves
        STATE_TRANSFERRED_PROMPT = 7,
        // until the slot A window is back at NO_CARD
        STATE_WAIT_SLOT_A_SAVE = 8,
        // an empty play slot was picked; open_windows
        STATE_OPEN_SLOT_B_WINDOW = 9,
        // "Return to Slot B" was chosen; sets move_requested, open_windows
        STATE_OPEN_SLOT_B_WINDOW_FOR_RETURN = 10,
        // drops the slot B window, back to the select layout
        STATE_CLOSE_SLOT_B_WINDOW = 11,
        // until the slot B window is READY
        STATE_WAIT_SLOT_B_WINDOW = 12,
        STATE_ADD_SLOT_B_POSITIONS = 13,
        // pick a character of slot B, or go on to RETURN_FIND_SLOT when move_requested
        STATE_SELECT_SLOT_B = 14,
        // MOVE_CHARACTER_PROMPT, "Would you like to move this character?"
        STATE_MOVE_PROMPT = 15,
        // prompt for a transferred slot B character; yes clears it
        STATE_SLOT_B_TRANSFERRED_PROMPT = 16,
        // until the slot B window's save is done or failed
        STATE_MOVE_WAIT_SLOT_B_SAVE = 17,
        // until B is pressed or the slot B window restarts
        STATE_MOVE_SLOT_B_SAVE_FAILED = 18,
        // until the slot A window is back at NO_CARD
        STATE_MOVE_WAIT_SLOT_A_SAVE = 19,
        // after a cleared entry, until the slot B window is back at NO_CARD
        STATE_WAIT_SLOT_B_SAVE = 20,
        // swap_characters into one of the four slots, or ORIGINAL_NOT_IN_SLOT_B
        STATE_RETURN_FIND_SLOT = 21,
        // until the slot A window's save is done or failed
        STATE_RETURN_WAIT_SLOT_A_SAVE = 22,
        // until B is pressed or the slot B window restarts
        STATE_RETURN_SLOT_A_SAVE_FAILED = 23,
        // until the slot B window's save is finished
        STATE_RETURN_WAIT_SLOT_B_SAVE = 24,
        // a player took a slot; back to SELECT_SLOT
        STATE_SLOT_CHOSEN = 25,
        // then next_state
        STATE_WAIT_PLATE_ANIMATION = 26,
        // opens the scene before this one, by mode
        STATE_BACK = 27,
        // exit_action_id
        STATE_EXIT = 28,
        // MODE_SAVE starts here; until both slot windows are READY
        STATE_SAVE_WAIT_SLOT_WINDOWS = 29,
        STATE_SAVE_ADD_SLOT_POSITIONS = 30,
        // the next used play slot from swap_search on; none left ends the scene
        STATE_SAVE_FIND_CHARACTER = 31,
        // MOVE_TO_ORIGINAL_CARD_PROMPT, "This character will be moved to the original Memory Card."
        STATE_SAVE_RETURN_PROMPT = 32,
        // swap_characters into one of the four slots, or ORIGINAL_NOT_IN_SLOT_B
        STATE_SAVE_FIND_SLOT = 33,
        // ORIGINAL_NOT_IN_SLOT_B, "Original character data is not in Slot B", until A or B
        STATE_SAVE_ORIGINAL_MISSING_NOTICE = 34,
        // until the slot A window's save is done or failed
        STATE_SAVE_WAIT_SLOT_A_SAVE = 35,
        // until B is pressed or the slot B window restarts
        STATE_SAVE_SLOT_A_SAVE_FAILED = 36,
        // until the slot B window's save is finished
        STATE_SAVE_WAIT_SLOT_B_SAVE = 37,
        // open_time_set_scene
        STATE_SAVE_LEAVE = 38,
        STATE_COUNT = 39,
    };

    // guide_state: the guide line update_wait_controllers
    // (STATE_WAIT_CONTROLLERS_UNUSED) shows while it waits for the controllers;
    // initialize_selection_state starts at READY.
    enum guide_state_id {
        GUIDE_NO_CONTROLLER_1 = 0,     // "There is no Controller in Controller Socket 1."
        GUIDE_NEEDS_2_CONTROLLERS = 1, // "Requires at least 2 Controllers."
        GUIDE_READY = 2,               // the cursor's own guide text
    };

    // select_mode: who moves a cursor on the player plates (TAdChrSelPlyPlateGC::set_select_mode).
    enum select_mode_id {
        SELECT_MODE_PLATES = 0, // every ready player picks a slot (handle_dpad_input)
        SELECT_MODE_SLOT_B =
            1, // open_windows .. update_close_slot_b_window: the captured player alone (update_option_cursor)
    };

    static const char *name;
    static TAdMultiPlyChrSelectGC *instance;
    static s32 captured_active_player;
    static s32 select_mode;
    static s32 selected_slot_order[4];

    struct SlotGridPosition {
        s32 card_slot;
        s32 cursor_column;
    };

    TAdMultiPlyChrSelectGC(TObject *parent, mode_id mode);
    virtual ~TAdMultiPlyChrSelectGC();
    static TAdChrSelPlayerGC *get_or_create_player(TObject *parent, TAdChrSelPlayerGC_layout_mode mode, s32 index,
                                                   s32 slot);
    void create_widgets();
    void update_guide_text(s32);
    virtual void render();
    s32 state_frames;           // 0x1C  frames in the current state; run_task zeroes it on a state change
    state_id state;             // 0x20  index into run_task's state handler table
    state_id prev_state;        // 0x24  state before this frame's handler ran
    state_id next_state;        // 0x28  state update_wait_plate_animation moves to once the wait ends
    exit_action_id exit_action; // 0x2C  what update_exit does on leaving
    s32 last_card_slot;         // 0x30  player_plate's active card slot when last checked
    s32 last_cursor;            // 0x34  player_plate's cursor when last checked
    s32 swap_slot;              // 0x38  slot passed to swap_characters (swap_search + 4)
    s32 controllers_ready;      // 0x3C  run_task: port 0 connected and at least two players ready
    s32 show_flag_notice; // 0x40  the slot under the cursor has data flag 1 set (guide lines NOT_CLOSED_NORMALLY / ITEM_DATA_ELIMINATED)
    guide_state_id guide_state; // 0x44  which guide line is shown
    mode_id mode;               // 0x48  constructor mode; switch in create_widgets and update_back
    s32 cursor;                 // 0x4C  get_clamped_cursor() of this frame
    s32 move_requested;         // 0x50  "move" was chosen from the choice menu; update_select_slot_b starts the move
    s32 move_finished;          // 0x54  cleared while a move is pending or found no free slot
    s32 swap_search;            // 0x58  first extra slot (0..2) the swap search starts from
    TAdChrSelPlyPlateGC *player_plate;
    TAdChrSelPlayerGC *player_preview;
    TAdGuideTxtGC *guide;
    void handle_event(game_mode_scene_id previous_scene);
    void initialize_selection_state(mode_id mode);
    static TAdChrSelPlyPlateGC *get_ply_plate_instance();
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
    state_id get_current_state();
    static TAdMultiPlyChrSelectGC *get_instance();
    static TAdMultiPlyChrSelectGC *get_or_create(TObject *parent, mode_id mode);
    static TAdPlyPltAnimCtrlGC *get_plate_anim_ctrl();
    static void render(void *self);
    TWindowMessageYesNo *create_confirm_window(s32 slot);
    TWindowMenu *create_choice_menu();
    void collect_player_slots();
    s32 get_slot_window_port();
    char *format_player_number_text(s32 player_number);
    void update_save_leave();
    void update_save_slot_a_save_failed();
    void update_save_original_missing_notice();
    void update_save_return_prompt();
    void update_save_wait_slot_windows();
    void update_wait_plate_animation();
    void update_slot_chosen();
    void update_return_wait_slot_b_save();
    void update_return_find_slot();
    void update_move_wait_slot_a_save();
    void update_move_wait_slot_b_save();
    void update_slot_b_transferred_prompt();
    void update_move_prompt();
    void update_select_slot_b();
    void update_close_slot_b_window();
    void update_wait_controllers();
    void update_wait_slot_a_window();
    void update_add_slot_positions();
    void update_select_slot();
    void update_transferred_prompt();
    void update_wait_slot_b_window();
    void update_add_slot_b_positions();
    void update_move_slot_b_save_failed();
    void update_wait_slot_b_save();
    void update_return_wait_slot_a_save();
    void update_return_slot_a_save_failed();
    void update_back();
    void update_exit();
    void update_save_add_slot_positions();
    void update_save_find_character();
    void update_save_find_slot();
    void update_save_wait_slot_a_save();
    void update_save_wait_slot_b_save();
    s32 cursor_to_card_index(s32 cursor);
    TWindowMenu *create_moving_notice(const NJS_POINT2 *desc);
    TWindowMenu *create_original_missing_notice(const NJS_POINT2 *desc);
    TWindowMessageYesNo *create_yes_no_dialog();
    TWindowMessageYesNo *create_delete_prompt();
    virtual void run_task();
    static TAdChrMoveEffectGC *get_move_effect_instance();
    static game_mode_scene_id get_previous_scene();
    static int get_chr_select_state();
    static TAdChrMoveEffectGC *get_move_effect(TObject *ad_chr_move_effect_gc);
    static TAdChrSelASlotGC *get_or_create_slot_window(TObject *parent, TAdChrSelASlotGC_mode mode);
    TAdChrSelASlotGC *a_slot;      // 0x68  get_or_create_slot_window
    TAdChrSelBSlotGC *b_slot;      // 0x6C  TAdChrSelBSlotGC::create
    TAdSelectCurGC *select_cursor; // 0x70
    TAdFadeGC *fade_task;
    TAdGameStartGC *game_start;
    TWindowMenu *choice_menu;             // 0x7C  create_choice_menu (4 entries)
    TWindowMenu *moving_notice;           // 0x80  create_moving_notice, shown while a character moves
    TWindowMenu *original_missing_notice; // 0x84  create_original_missing_notice: the ORIGINAL_NOT_IN_SLOT_B notice
    TWindowMessageYesNo *confirm_window;  // 0x88  create_confirm_window
    TWindowMessageYesNo *yes_no_prompt;   // 0x8C  a_slot->open_yes_no_window for a transferred character
    TWindowMessageYesNo *create_character_prompt; // 0x90  a_slot->open_create_character_prompt
    TWindowMessageYesNo *yes_no_dialog;           // 0x94  create_yes_no_dialog, swap search prompt
    TWindowMessageYesNo *delete_prompt;           // 0x98  create_delete_prompt, choice menu entry 2
    s32 resumed;                                  // 0x9C  set by handle_event when returning to the scene
    void open_windows();
    void update_open_slot_b_window_for_return();
    void update_open_slot_b_window();
    void update_wait_slot_a_save();
    void update_delete_prompt();
    void update_choice_menu();
    void update_create_character_prompt();
};

LAYOUT_ASSERT(TAdMultiPlyChrSelectGC_size, sizeof(TAdMultiPlyChrSelectGC) == 0xA0);
LAYOUT_ASSERT(TAdMultiPlyChrSelectGC_player_preview_offset, offsetof(TAdMultiPlyChrSelectGC, player_preview) == 0x60);
LAYOUT_ASSERT(TAdMultiPlyChrSelectGC_a_slot_offset, offsetof(TAdMultiPlyChrSelectGC, a_slot) == 0x68);
LAYOUT_ASSERT(TAdMultiPlyChrSelectGC_b_slot_offset, offsetof(TAdMultiPlyChrSelectGC, b_slot) == 0x6C);

// Set when a player picks a slot in the multi-player character select; the story select goes back
// to that scene while it is set (names inferred from those uses).
extern s32 multi_chr_select_slot_chosen;

inline int is_multi_chr_select_slot_chosen() {
    return multi_chr_select_slot_chosen;
}

void clear_multi_chr_select_slot_chosen();

#endif
