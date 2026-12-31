#ifndef PSO_UI_CITY_TSHOPWINDOWBASE_H
#define PSO_UI_CITY_TSHOPWINDOWBASE_H
#include "pso/system/task/TObject.h"
#include "types.h"

class TObjPlayer;

// The update_state numbers of the weapon and armor buy lists (TShopEquipmentListWindow,
// TShopArmorListWindow).
enum shop_buy_list_state_id {
    SHOP_BUY_LIST_BUILD_LIST = 0,
    SHOP_BUY_LIST_SELECT = 1,
    SHOP_BUY_LIST_BUY_MENU = 2, // the Buy / Cancel menu
    SHOP_BUY_LIST_CLOSE = 3,
    SHOP_BUY_LIST_NOT_ENOUGH_MESETA = 5,
    SHOP_BUY_LIST_INVENTORY_FULL = 6,
    SHOP_BUY_LIST_EQUIP_WARNING = 7, // either equip warning; goes on to the menu
    SHOP_BUY_LIST_OPEN_BUY_MENU = 8,
    SHOP_BUY_LIST_EQUIP_NOW = 9,     // the "equip it now?" yes / no
    SHOP_BUY_LIST_CLOSE_UNUSED = 10, // closes the window like SHOP_BUY_LIST_CLOSE
};

// What check_purchase_eligibility returns in the weapon and armor buy lists.
enum shop_purchase_check_id {
    SHOP_PURCHASE_NOT_ENOUGH_MESETA = 0,
    SHOP_PURCHASE_INVENTORY_FULL = 1,
    SHOP_PURCHASE_CANNOT_EQUIP = 2,
    SHOP_PURCHASE_SKILL_TOO_LOW = 3,
    SHOP_PURCHASE_OK = 4,
};

class TShopWindowBase : public TObject {
public:
    static const char *class_name;
    TShopWindowBase(TObject *parent);
    virtual ~TShopWindowBase();
    virtual void display_shop_message(s32 id, s32 flags);
    virtual void display_message(const char *text, s32 flags);
    virtual void send_message(s32 id, s32 flags);
    virtual void display_guild_message(s32 index, s32 flags);
    virtual int is_message_ready();
    virtual void update_state();
    void set_state(s32);
    s32 is_cancel_pressed();
    s32 is_decide_pressed();
    s32 get_split_screen_slot();
    u16 get_player_entity_id();
    virtual void run_task();

public:
    f32 get_scale();

    u32 pad_1C;
    s32 state;          // the derived window's update_state switch
    TObjPlayer *player; // the player at the counter
};

inline int TShopWindowBase::is_message_ready() {
    return 1;
}

inline void TShopWindowBase::display_guild_message(s32 index, s32 flags) {}

inline void TShopWindowBase::display_message(const char *text, s32 flags) {}

inline void TShopWindowBase::update_state() {}

#endif
