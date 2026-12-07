#include "types.h"
#include "pso/weapon/TItemWeaponWokOfAkikosShop.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponWokOfAkikosShop::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponWokOfAkikosShop(tl_05, item);
    }
    return NULL;
}

TItemWeaponWokOfAkikosShop::TItemWeaponWokOfAkikosShop(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(0x800201);
}

TItemWeaponWokOfAkikosShop::~TItemWeaponWokOfAkikosShop() {}

void TItemWeaponWokOfAkikosShop::draw_held_model() {
    NJS_OBJECT *saved_model = item_model;
    draw_weapon_model();
    item_model = second_model;
    draw_weapon_at_joint(35);
    item_model = saved_model;
}
