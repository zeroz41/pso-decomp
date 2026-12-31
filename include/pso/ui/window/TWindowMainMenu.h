#ifndef PSO_UI_WINDOW_TWINDOWMAINMENU_H
#define PSO_UI_WINDOW_TWINDOWMAINMENU_H

#include "types.h"
#include <stddef.h>
#include "pso/system/task/TObject.h"

// Main-menu item ids (also create_submenu's ids). Items 0-28 are named by their help text (TEXT_GROUP_MENU, read by
// select_main_menu_item_10); an item that can't be used here shows the next id, the greyed-out entry's text
// (filter_menu_entry; most say the item is not allowed here). 29 and 30 are named by the trade windows create_submenu
// opens for them.
enum main_menu_item_id {
    MAIN_MENU_ITEM_ACTION_PALETTE = 0,
    MAIN_MENU_ITEM_ACTION_PALETTE_DISABLED = 1,
    MAIN_MENU_ITEM_EQUIP_AND_ITEMS = 2,
    MAIN_MENU_ITEM_TECHNIQUE = 3,
    MAIN_MENU_ITEM_TECHNIQUE_DISABLED = 4,
    MAIN_MENU_ITEM_SHORTCUTS_AND_CHAT = 5,
    MAIN_MENU_ITEM_OPTION = 6,
    MAIN_MENU_ITEM_QUIT = 7,
    MAIN_MENU_ITEM_QUIT_ONLINE = 8,
    MAIN_MENU_ITEM_EQUIP = 9,
    MAIN_MENU_ITEM_EQUIP_DISABLED = 10,
    MAIN_MENU_ITEM_ITEM = 11,
    MAIN_MENU_ITEM_AREA_MAP = 12,
    MAIN_MENU_ITEM_AREA_MAP_DISABLED = 13,
    MAIN_MENU_ITEM_GUILD_CARD = 14,
    MAIN_MENU_ITEM_QUEST = 15,
    MAIN_MENU_ITEM_QUEST_DISABLED = 16,
    MAIN_MENU_ITEM_SHORTCUT = 17,
    MAIN_MENU_ITEM_SYMBOL_CHAT = 18,
    MAIN_MENU_ITEM_SIMPLE_MAIL = 19,
    MAIN_MENU_ITEM_SIMPLE_MAIL_DISABLED = 20,
    MAIN_MENU_ITEM_LOG = 21,
    MAIN_MENU_ITEM_INFORMATION_BOARD = 22,
    MAIN_MENU_ITEM_MAG = 23,
    MAIN_MENU_ITEM_MAG_DISABLED = 24,
    MAIN_MENU_ITEM_STATUS = 25,
    MAIN_MENU_ITEM_TRADE = 26,
    MAIN_MENU_ITEM_TRADE_DISABLED = 27,
    MAIN_MENU_ITEM_TRADE_OFFLINE = 28,
    MAIN_MENU_ITEM_TRADE_MAIN = 29,
    MAIN_MENU_ITEM_TRADE_MESSAGE = 30,
    MAIN_MENU_ITEM_NONE = 31,
};

// One row of a main-menu table: item id and the table the item opens (MAIN_MENU_ITEM_NONE ends a table).
struct TWindowMainMenuEntry {
    s16 id;
    s16 pad_2;
    TWindowMainMenuEntry *submenu;
};

extern TWindowMainMenuEntry main_menu_1p_entries[];
extern TWindowMainMenuEntry main_menu_1p_android_entries[];
extern TWindowMainMenuEntry main_menu_4p_entries[];
extern TWindowMainMenuEntry main_menu_4p_android_entries[];

struct TWindowMenuMainMenu;
class TWindowMessage;
struct NJS_POINT2;

struct MainMenuSlotState {
    s16 first;
    s16 second;
    TWindowMainMenuEntry *entries; // active_entries saved for this depth
};

struct TWindowMainMenu : public TObject {
    TWindowMainMenu(TObject *parent, s32 client);
    virtual ~TWindowMainMenu();
    static const char *class_name;
    virtual void open_main_menu();
    virtual void on_menu_opened();
    virtual void close_main_menu();
    virtual void on_submenu_closed();
    void handle_menu_selection();
    void create_submenu(u32);
    void destroy_submenu();
    void replace_submenu(s16 id);
    void close_child_window();
    void toggle_help_window();
    void restore_cursor_position();
    void update_selection_value();
    void add_menu_entry(s16);
    void load_submenu_entries();
    void open(TWindowMainMenuEntry *entries);
    void close_and_clear_flags();
    s32 close_active_submenu();
    void reset_depth_base();
    TWindowMenuMainMenu *menu_window;
    TObject *submenu; // the window create_submenu opened
    TWindowMessage *help_window;
    MainMenuSlotState slots[4];
    u32 description_item_id;
    u32 menu_flags; // bit 0 open, bit 3 log window active
    s16 submenu_depth;
    s16 selected_slot;
    s32 client_index;
    f32 depth_base; // submenu windows sit below it (reset_depth_base, get_main_menu_layer_depth)
    TWindowMainMenuEntry *active_entries;
    void update_trade_submenu();
    void show_child_window();
    void restore_after_subwindow();
    void hide_for_subwindow();
    void clear_log_active();
    void set_log_active();
    s32 is_log_active();
    s32 is_open();
    void update_submenu();
    void close_submenu(TWindowMainMenuEntry *window_main_menu_entry);
    void refresh_submenu(TWindowMainMenuEntry *window_main_menu_entry);
    void close();
    virtual void run_task();
    virtual void render();
    static TWindowMenuMainMenu *create_menu(const NJS_POINT2 *position, s32 client);
    void populate_menu(const TWindowMainMenuEntry *window_main_menu_entry);
    void open_menu_with_entry(s16 id);
    void try_open_battle_menu(s16 key);
    s32 filter_menu_entry(s16 *id, s32 *enabled);
    void update_description_text(s32 id);
};

LAYOUT_ASSERT(MainMenuSlotStateSize, sizeof(MainMenuSlotState) == 8);
LAYOUT_ASSERT(MainMenuClientIndexOffset, offsetof(TWindowMainMenu, client_index) == 0x54);
LAYOUT_ASSERT(MainMenuSize, sizeof(TWindowMainMenu) == 0x60);

int get_cursor_position_option(s32 client_id);

void equip_window_stub(void *, s32);
f32 get_main_menu_layer_depth(TWindowMainMenu *parent, u32 layer);
// Two empty functions after TWindowMainMenu's inlines; TWindowCtrl::shutdown and TWindowCtrl::close call them.
void window_ctrl_shutdown_stub(void);
void window_ctrl_close_stub(void);

class TWindowBase;

void call_if_split_screen(TWindowBase *window, s32 client_id);
void toggle_help_window_on_button(TWindowBase *window, s32 client_index);

inline void TWindowMainMenu::clear_log_active() {
    menu_flags &= ~8;
}

inline void TWindowMainMenu::restore_after_subwindow() {
    show_child_window();
}

inline void TWindowMainMenu::set_log_active() {
    menu_flags |= 8;
}

inline void TWindowMainMenu::hide_for_subwindow() {
    update_trade_submenu();
}

#endif
