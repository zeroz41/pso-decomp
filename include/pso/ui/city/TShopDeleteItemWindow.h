#ifndef PSO_UI_CITY_TSHOPDELETEITEMWINDOW_H
#define PSO_UI_CITY_TSHOPDELETEITEMWINDOW_H

#include "types.h"
#include "pso/item/TItemData.h"
#include "pso/ui/city/TShopWindowBase.h"

struct TObjPlayer;
struct TWindowMenu;
class TWindowShop;
struct TWindowInputNumber;
struct TWindowHelpItem;

// TShopDeleteItemWindow::state (the check room's delete list), named after update_state's handlers.
enum shop_delete_item_state_id {
    SHOP_DELETE_ITEM_BUILD_LIST = 0,
    SHOP_DELETE_ITEM_SELECT = 1,
    SHOP_DELETE_ITEM_NUMBER_INPUT = 2,
    SHOP_DELETE_ITEM_CONFIRM = 3,
    SHOP_DELETE_ITEM_RETURN_TO_LIST = 4,
    SHOP_DELETE_ITEM_CLOSE_EMPTY = 6, // runs on_empty
    SHOP_DELETE_ITEM_CLOSE = 7,       // runs on_close
};

struct TShopDeleteItemWindow : public TShopWindowBase {
    TShopDeleteItemWindow(TObject *parent, TShopWindowBase *owner, TObjPlayer *player);
    virtual ~TShopDeleteItemWindow();
    void open_item_list();
    virtual void update_state();
    virtual void display_message(const char *text, s32 flags);
    virtual void display_shop_message(s32 id, s32 flags);
    void (*on_close)(TShopWindowBase *sequence); // called when the player leaves
    void (*on_empty)(TShopWindowBase *sequence); // called when there is nothing to list
    TWindowShop *item_list;                      // the bank's items
    TWindowMenu *confirm_menu;                   // delete yes / no
    TWindowInputNumber *number_input;            // how many of a stacked tool to delete
    TWindowHelpItem *help_window;
    TItemData displayed_item_colored; // the selected item
    u8 unused_54;
    u8 _pad55[0x3];
    s32 room_table_entry;
    s32 delete_count;
    s32 last_cursor;           // the entry the help window shows
    TShopWindowBase *sequence; // the bank sequence that opened it; messages go to it
    void destroy();
    void update_item_select();
    void handle_number_input();
    void handle_confirm_dialog();
};

LAYOUT_ASSERT(TShopDeleteItemWindow_size, sizeof(TShopDeleteItemWindow) == 0x68);
#endif
