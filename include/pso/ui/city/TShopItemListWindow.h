#ifndef PSO_UI_CITY_TSHOPITEMLISTWINDOW_H
#define PSO_UI_CITY_TSHOPITEMLISTWINDOW_H

#include "types.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/item/TItemData.h"
#include "pso/player/SectionId.h"

struct TWindowMenu;
class TWindowShop;
struct TWindowInputNumber;
struct TWindowHelpItem;
struct TWindowQuantity;
struct TWindowCost;

// What check_purchase_eligibility returns in the tool buy list. Nothing returns 2 (the list's switch has an empty
// case for it); the weapon and armor lists have their own shop_purchase_check_id.
enum shop_tool_purchase_check_id {
    SHOP_TOOL_PURCHASE_NOT_ENOUGH_MESETA = 0,
    SHOP_TOOL_PURCHASE_INVENTORY_FULL = 1,
    SHOP_TOOL_PURCHASE_OK = 3,
};

// TShopItemListWindow::state (the tools shop's buy list), named after update_state's handlers.
enum shop_item_list_state_id {
    SHOP_ITEM_LIST_BUILD_LIST = 0,
    SHOP_ITEM_LIST_SELECT = 1,
    SHOP_ITEM_LIST_AMOUNT_CONFIRM = 2,
    SHOP_ITEM_LIST_CLOSE = 3,
    SHOP_ITEM_LIST_NOT_ENOUGH_MESETA = 5,
    SHOP_ITEM_LIST_INVENTORY_FULL = 6,
    SHOP_ITEM_LIST_PREPARE_PURCHASE = 7,
    SHOP_ITEM_LIST_CLOSE_UNUSED = 8, // closes the window like SHOP_ITEM_LIST_CLOSE
};

// TShopItemListWindow::purchase_step: the steps of handle_amount_confirm.
enum shop_item_list_purchase_step_id {
    SHOP_ITEM_LIST_PURCHASE_CHOOSE_AMOUNT, // the amount input is open
    SHOP_ITEM_LIST_PURCHASE_CONFIRM,       // the buy / cancel menu is open
};

struct TShopItemListWindow : public TShopWindowBase {
    TShopItemListWindow(TObject *parent, TShopWindowBase *sequence, TObjPlayer *player);
    virtual ~TShopItemListWindow();
    void prepare_tool_purchase();
    void handle_amount_confirm();
    virtual void update_state();
    virtual void display_message(const char *text, s32 flags);
    virtual void display_shop_message(s32 id, s32 flags);
    // Child windows, closed by the destructor.
    TWindowShop *item_list;    // the shop's tool stock
    TShopWindowBase *sequence; // the shop sequence that opened it; messages go to it
    TWindowMenu *confirm_menu; // two-entry create_window_menu shown once the quantity is confirmed
    TWindowInputNumber *quantity_input;
    TWindowHelpItem *help_window;   // description of the selected item
    TWindowQuantity *status_window; // how many of the selected item the player carries
    TWindowCost *cost_window;       // price of the selected item
    u32 unused_44;
    s32 item_count; // rows of shop_items in use
    shop_item_list_purchase_step_id purchase_step;
    u32 purchase_count; // how many to buy
    s32 last_cursor;    // the row the help, status and cost windows show
    // Each copied shop item stores its meseta price in data2.
    TItemData shop_items[16];
    u8 pad_198[0x28];
    void (*on_close)(TShopWindowBase *sequence); // called with sequence when the player leaves
    void handle_confirm();
    void update();
    void handle_tool_list_select();
    shop_tool_purchase_check_id check_purchase_eligibility();
    void build_item_list();
};

LAYOUT_ASSERT(TShopItemListWindow_size, sizeof(TShopItemListWindow) == 0x1C4);

// Favoured grind type per section ID (-1: none).
extern s32 section_id_favored_grind_table[SECTION_ID_COUNT];

LAYOUT_ASSERT(TShopItemListWindow_items_offset, offsetof(TShopItemListWindow, shop_items) == 0x58);

#endif
