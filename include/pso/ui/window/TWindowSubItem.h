#ifndef PSO_UI_WINDOW_TWINDOWSUBITEM_H
#define PSO_UI_WINDOW_TWINDOWSUBITEM_H

#include "types.h"
struct TWindowMenu;
#include "pso/system/task/TObject.h"

struct TWindowMainMenu;
struct TWindowMenu;
class TWindowInputNumber;
struct TWindowHelpItem;
struct TWindowSubItemList;
struct TObjPlayer;
struct TItem;

// The actions of the purpose menu (open_purpose_window), named after their menu texts; the menu entry values.
enum item_purpose_action {
    ITEM_PURPOSE_USE = 0,
    ITEM_PURPOSE_EQUIP = 1,
    ITEM_PURPOSE_REMOVE = 2,
    ITEM_PURPOSE_DROP = 3,
    ITEM_PURPOSE_SET_TRAP = 4,
    ITEM_PURPOSE_SET_SONAR = 5,
    ITEM_PURPOSE_DROP_MESETA = 6,
    ITEM_PURPOSE_SORT = 7,
};

// The entries of the sort menu.
enum item_sort_mode {
    ITEM_SORT_AUTOMATICALLY = 0,
    ITEM_SORT_MANUALLY = 1,
};

struct TWindowSubItem : public TObject {
    // The states of run_task.
    enum state_id {
        STATE_INIT = 0,
        STATE_OPEN_ITEM_LIST = 1,
        STATE_ITEM_LIST = 2,
        STATE_OPEN_PURPOSE_MENU = 3,
        STATE_PURPOSE_MENU = 4,
        STATE_ITEM_COMMAND = 5,
        STATE_OPEN_SORT_MENU = 6,
        STATE_SORT_MENU = 7,
        STATE_OPEN_MANUAL_SORT_LIST = 8,
        STATE_MANUAL_SORT_LIST = 9,
        STATE_MANUAL_SORT_SELECT = 10,
        STATE_MANUAL_SORT_SWAP = 11,
        STATE_OPEN_DROP_AMOUNT = 12,
        STATE_DROP_AMOUNT = 13,
        STATE_DROP_ITEM = 14,
        STATE_OPEN_SET_TRAP = 15,
        STATE_SET_TRAP = 16,
        STATE_OPEN_SET_SONAR = 17,
        STATE_SET_SONAR = 18,
        STATE_OPEN_MESETA_AMOUNT = 19,
        STATE_MESETA_AMOUNT = 20,
        STATE_DROP_MESETA = 21,
        STATE_WAIT_FOR_ACTION = 22,
        STATE_CLOSED = 23,
    };

    TWindowSubItem(TWindowMainMenu *parent, s32 client);
    virtual ~TWindowSubItem();
    u8 state;
    u8 pad_1d[0x3];
    u32 displayed_item;
    s32 client_id;
    s32 amount;
    TWindowMainMenu *parent_menu;
    TWindowSubItemList *item_list;
    TWindowMenu *purpose_menu;
    TWindowMenu *confirm_menu;
    TWindowInputNumber *count_input;
    TWindowHelpItem *help_window;

    static const char *class_name;
    void set_displayed_item(s32 id);
    void swap_selected_items();
    void apply_sort_mode(item_sort_mode mode);
    void exec_item_command(s32 item_id, s32 command);
    void set_cursor_row_for_mode(s32 mode);
    void draw_slot(TWindowMenu *titled_window_menu, s32 item_id);
    void add_meseta_purpose_actions(TWindowMenu *titled_window_menu);
    TWindowInputNumber *create_count_input(s32 maximum);
    TWindowMenu *create_menu_window();
    virtual void render();
    virtual void run_task();
    TWindowMenu *open_purpose_window(s32 item_id);
    static s32 is_usable(TObjPlayer *player);
    void add_item_purpose_actions(TWindowMenu *list, s32 item_id);
    s32 has_armor_with_unit_slot(TItem *item);
};

LAYOUT_ASSERT(TWindowSubItem_size, sizeof(TWindowSubItem) == 0x44);

// List id of battle item stat (0-4): -0x10 to -0x0C, the rows
// TWindowMenuIconLine::add_battle_stat_entry adds.
s32 get_battle_item_id(s32 stat);

#endif
