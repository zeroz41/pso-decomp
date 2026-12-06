#ifndef PSO_UI_FRONTEND_TADMULTISELGAMEMODEGC_H
#define PSO_UI_FRONTEND_TADMULTISELGAMEMODEGC_H

#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/system/NinjaTypes.h"

class TWindowMenu;
class TAdSelectTxtGC;
class TAdSelectCurGC;
class TAdGuideTxtGC;

// The run_task steps (its handler table).
enum TAdMultiSelGameModeGC_state {
    MULTI_SEL_STATE_INIT = 0,   // run_state_0
    MULTI_SEL_STATE_CURSOR = 1, // run_state_1: moves between the menu lines
    MULTI_SEL_STATE_MENU = 2,   // run_state_2: a line's option menu is open
    MULTI_SEL_STATE_LEAVE = 3,  // update_transition_state (B)
    MULTI_SEL_STATE_START = 4,  // exit_keyboard_mode: the offline game starts
};

// The cursor's menu lines, in TEXT_GROUP_MULTI_GAME_MODE_SELECT order (their guide texts 0-3).
enum TAdMultiSelGameModeGC_menu {
    MULTI_SEL_MENU_DIFFICULTY = 0,
    MULTI_SEL_MENU_RULE = 1,
    MULTI_SEL_MENU_EPISODE = 2,
    MULTI_SEL_MENU_START = 3, // "Game will start."
};

// The constructor mode: where the screen was opened from, which is where B goes back to (update_transition_state).
enum TAdMultiSelGameModeGC_mode {
    MULTI_SEL_MODE_FROM_CONFIRM = 0,     // back to the confirm scene
    MULTI_SEL_MODE_FROM_CHANGE_MENU = 1, // back to the change menu ("Returning to Game Set Up Selection screen")
};

class TAdMultiSelGameModeGC : public TObject {
public:
    static const char *name;
    TAdMultiSelGameModeGC(TObject *parent, TAdMultiSelGameModeGC_mode mode);
    virtual ~TAdMultiSelGameModeGC();
    virtual void run_task();

public:
    virtual void render();
    s32 is_mode_entry_enabled(s32 menu, u32 idx);
    s32 get_max_difficulty_for_party_level();
    TWindowMenu *build_mode_menu(s32 menu);
    void exit_keyboard_mode();
    void update_transition_state();
    void run_state_2();
    void run_state_1();
    void run_state_0();

    s32 state;                       // 0x1C: run_task's step (TAdMultiSelGameModeGC_state)
    TAdMultiSelGameModeGC_mode mode; // 0x20: the ctor's mode; update_transition_state picks the next scene by it
    s32 selection;                   // 0x24: the cursor's line this frame
    s32 prev_selection;              // 0x28: last frame's; the guide text follows a change
    TWindowMenu *menu;               // 0x2C: the open option menu (build_mode_menu)
    TAdSelectTxtGC *difficulty_text; // 0x30: shows game_difficulty_selection
    TAdSelectTxtGC *rule_text;       // 0x34: shows multi_sel_rule
    TAdSelectTxtGC *episode_text;    // 0x38: shows multi_sel_episode, the episode handed to select_episode
    TAdSelectCurGC *cursor;          // 0x3C
    TAdGuideTxtGC *guide;            // 0x40
};

LAYOUT_ASSERT(TAdMultiSelGameModeGC_size, sizeof(TAdMultiSelGameModeGC) == 0x44);

// multi_sel_rule: the split-screen rule picked in the menu; apply_multi_sel_rule turns battle and challenge on.
// In menu order: battle and challenge are the other way round in game_play_mode_id.
enum multi_sel_rule_id { MULTI_SEL_RULE_NORMAL = 0, MULTI_SEL_RULE_BATTLE = 1, MULTI_SEL_RULE_CHALLENGE = 2 };

void apply_multi_sel_rule();

struct Float8 {
    f32 v[8];
};

struct Float2 {
    f32 v[2];
};

typedef struct Point3 {
    NJS_POINT2 p[3];
} Point3;

typedef struct Int3 {
    s32 v[3];
} Int3;

#endif
