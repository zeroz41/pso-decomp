#ifndef PSO_UI_CITY_TSHOPEQUIPMENTGEARSEQUENCE_H
#define PSO_UI_CITY_TSHOPEQUIPMENTGEARSEQUENCE_H

#include <stddef.h>
#include "types.h"
#include "pso/ui/city/TShopSequence.h"

struct TObjPlayer;
class TWindowBase;
struct TWindowMenu;

// TShopEquipmentGearSequence::state (the Guards Shop), named after update_state's handlers.
enum guards_shop_state_id {
    GUARDS_SHOP_RESTORE_PLAYER_STATE = 0,
    GUARDS_SHOP_OPEN_GREETING = 1,
    GUARDS_SHOP_BUY_SELL_CHOICE = 2,
    GUARDS_SHOP_OPEN_BUY_WINDOW = 3,
    GUARDS_SHOP_OPEN_SELL_WINDOW = 4,
    GUARDS_SHOP_WINDOW_OPEN = 5, // no handler: the buy or sell window runs
    GUARDS_SHOP_CLOSE = 6,
    GUARDS_SHOP_MESSAGE_ACK = 7, // then the pending message and state
};

struct TShopEquipmentGearSequence : public TShopSequence {
    static s32 window_slot_table[4];
    TShopEquipmentGearSequence(TObject *parent, TObjPlayer *player);
    virtual ~TShopEquipmentGearSequence();
    virtual void update_state();
    TWindowMenu *choice_menu;                              // 0x2C: the buy/sell create_window_menu
    TWindowBase *meseta_window;                            // 0x30: create_meseta_window
    TObject *counter_camera;                               // 0x34: set_service_counter_camera
    static void open_gear_shop(TShopWindowBase *sequence); // the sell window's callbacks
    static void enter_quest_list(TShopWindowBase *sequence);
    void handle_confirm();
    void try_close();
    void open_sell_window();
    void open_armor_list_window();
    void update_buy_sell_choice();
    void open_greeting();
    static void clear_window_slots();
    static void clear_window_slot_table();
    static TShopSequence *create_instance(TObjPlayer *player);
};

LAYOUT_ASSERT(TShopEquipmentGearSequence_size, sizeof(TShopEquipmentGearSequence) == 0x38);
LAYOUT_ASSERT(TShopEquipmentGearSequence_choice_menu_offset, offsetof(TShopEquipmentGearSequence, choice_menu) == 0x2C);
#endif
