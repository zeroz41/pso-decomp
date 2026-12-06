#ifndef PSO_UI_CITY_TSHOPITEMTECSEQUENCE_H
#define PSO_UI_CITY_TSHOPITEMTECSEQUENCE_H

#include <stddef.h>
#include "types.h"
#include "pso/ui/city/TShopSequence.h"

struct TObjPlayer;
class TWindowBase;
struct TWindowMenu;
struct TShopJudgmentItemWindow;
struct TItemData;
class TShopWindowBase;

// TShopItemTecSequence::state (the Tools Shop), named after update_state's handlers.
enum tools_shop_state_id {
    TOOLS_SHOP_RESTORE_PLAYER_STATE = 0,
    TOOLS_SHOP_OPEN_GREETING = 1,
    TOOLS_SHOP_BUY_SELL_CHOICE = 2,
    TOOLS_SHOP_OPEN_BUY_WINDOW = 3,
    TOOLS_SHOP_OPEN_SELL_WINDOW = 4,
    TOOLS_SHOP_WINDOW_OPEN = 5, // no handler: the buy or sell window runs
    TOOLS_SHOP_MESSAGE_ACK = 6, // then the pending message and state
    TOOLS_SHOP_CLOSE = 7,
};

struct TShopItemTecSequence : public TShopSequence {
    static s32 slot_table[4];
    TShopItemTecSequence(TObject *parent, TObjPlayer *player);
    virtual ~TShopItemTecSequence();
    virtual void update_state();
    TWindowBase *meseta_window; // 0x2C: create_meseta_window
    TWindowMenu *choice_menu;   // 0x30: the buy/sell create_window_menu
    TObject *counter_camera;    // 0x34: set_service_counter_camera
    void handle_select();
    void close_if_done();
    void open_sell_window();
    void open_item_list_window();
    void update_buy_sell_choice();
    void open_greeting();
    // Window callbacks: the player left the window / has nothing the shop buys.
    static void close(TShopWindowBase *window);
    static void select_and_advance(TShopWindowBase *window);
    static void init_slot_table();
    static void release_slot_table();
};

LAYOUT_ASSERT(TShopItemTecSequence_size, sizeof(TShopItemTecSequence) == 0x38);
LAYOUT_ASSERT(TShopItemTecSequence_choice_menu_offset, offsetof(TShopItemTecSequence, choice_menu) == 0x30);

int get_shop_tool_stock_count(int slot);
void set_judgment_target_flag(TShopJudgmentItemWindow *window, TItemData *item);

#endif
