#ifndef PSO_UI_WINDOW_TWINDOWSUBTECHNIQUE_H
#define PSO_UI_WINDOW_TWINDOWSUBTECHNIQUE_H

#include "types.h"
#include "pso/system/task/TObject.h"

struct TWindowMainMenu;
struct TWindowMenu;
struct TWindowMessage;

// Main-menu technique list: a category menu, the technique menu of the chosen
// category and a help window describing the technique under the cursor.
struct TWindowSubTechnique : public TObject {
    // The states of run_task.
    enum state_id {
        STATE_INIT = 0,
        STATE_OPEN_CATEGORY_MENU = 1,
        STATE_CATEGORY_MENU = 2,
        STATE_OPEN_TECHNIQUE_MENU = 3,
        STATE_TECHNIQUE_MENU = 4,
        STATE_TECHNIQUE_DECIDED = 5,
        STATE_CLOSED = 6,
    };

    TWindowSubTechnique(TWindowMainMenu *parent, s32 client);
    virtual ~TWindowSubTechnique();
    s32 category_changed(); // 1 when category_menu moved to another category
    u8 state;
    u8 pad_1d[0x1];
    s16 help_technique; // technique the help window shows; TECHNIQUE_NONE = none
    s16 shown_tp;       // tp and hold status the list was built for (update_selection)
    u8 pad_22[0x2];
    s32 shown_hold_status;
    s32 playerIndex;
    s32 current_category;
    TWindowMainMenu *parent_menu;
    TWindowMenu *category_menu;
    TWindowMenu *technique_menu;
    TWindowMessage *help_window;

    static const char *class_name;

    void rebuildTechniqueList(TWindowMenu *list, s32 category);
    TWindowMenu *open_menu();
    void update_selected_help(s16 technique);
    virtual void render();
    virtual void run_task();
    static void get_selection(s16 *tp, s32 *hold_status, s32 client);
    static s32 update_selection(s16 *tp, s32 *hold_status, s32 client);
    static void get_current_selection(s16 *tp, s32 *hold_status, s32 client);
    // Technique ids are shorts: run_task and TWindowShortListCtrl narrow the selected menu value to pass one.
    static s32 lookup_technique(s16 technique, s32 client);
    TWindowMenu *create_title_window(s32 category);
    static s32 is_technique_available(s16 sub, s32 client);
    static void draw_technique_row(s16 id, s32 client, TWindowMenu *list);
};

LAYOUT_ASSERT(TWindowSubTechnique_size, sizeof(TWindowSubTechnique) == 0x40);

const char *get_technique_description_text(s32 technique);

#endif
