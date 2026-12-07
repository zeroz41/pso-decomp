#ifndef PSO_UI_CITY_TSHOPEQUIPMENTSEQUENCE_H
#define PSO_UI_CITY_TSHOPEQUIPMENTSEQUENCE_H

#include <stddef.h>
#include "types.h"
#include "pso/ui/city/TShopSequence.h"

struct TObjPlayer;
class TWindowBase;
struct TWindowMenu;

// TShopEquipmentSequence::state (the Arms Shop), named after update_state's handlers.
enum arms_shop_state_id {
    ARMS_SHOP_RESTORE_PLAYER_STATE = 0,
    ARMS_SHOP_OPEN_GREETING = 1,
    ARMS_SHOP_BUY_SELL_CHOICE = 2,
    ARMS_SHOP_OPEN_BUY_WINDOW = 3,
    ARMS_SHOP_OPEN_SELL_WINDOW = 4,
    ARMS_SHOP_CLOSE_5_UNUSED = 5, // goes on to ARMS_SHOP_CLOSE
    ARMS_SHOP_CLOSE_6_UNUSED = 6, // goes on to ARMS_SHOP_CLOSE
    ARMS_SHOP_WINDOW_OPEN = 7,    // a no-op while the buy or sell window runs
    ARMS_SHOP_MESSAGE_ACK = 8,    // then the pending message and state
    ARMS_SHOP_CLOSE = 9,
};

struct TShopEquipmentSequence : public TShopSequence {
    static s32 slot_active_flags[4];
    TShopEquipmentSequence(TObject *parent, TObjPlayer *player);
    virtual ~TShopEquipmentSequence();
    void update_state();
    void handle_confirm();
    void close_if_done();
    void update_buy_sell_choice();
    void open_greeting();
    static TShopSequence *create_instance(TObjPlayer *player);
    TWindowMenu *choice_menu;   // 0x2C: the buy/sell create_window_menu
    TWindowBase *meseta_window; // 0x30: create_meseta_window
    TObject *counter_camera;    // 0x34: set_service_counter_camera
    void open_sell_window();
    void open_buy_window();
    // Window callbacks: the player left the window / has nothing the shop buys.
    static void exit(TShopWindowBase *window);
    static void init_window(TShopWindowBase *window);
    static void init_slot_active_flags();
    static void release_slot_active_flags();
};

LAYOUT_ASSERT(TShopEquipmentSequence_size, sizeof(TShopEquipmentSequence) == 0x38);
LAYOUT_ASSERT(TShopEquipmentSequence_choice_menu_offset, offsetof(TShopEquipmentSequence, choice_menu) == 0x2C);

// --- C functions defined in TShopEquipmentSequence.cpp ---
void equipment_shop_state_stub(void);

#endif
