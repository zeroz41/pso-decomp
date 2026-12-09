#include "types.h"
#include "pso/weapon/TItemWeaponWokOfAkikosShop.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnChineseFlypan2::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnChineseFlypan2(tl_05, item);
    }
    return NULL;
}

TItemWpnChineseFlypan2::TItemWpnChineseFlypan2(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_WHOLE_MODEL | WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
}

TItemWpnChineseFlypan2::~TItemWpnChineseFlypan2() {}

void TItemWpnChineseFlypan2::draw_held_model() {
    NJS_OBJECT *saved_model = item_model;
    draw_weapon_model();
    item_model = second_model;
    draw_weapon_at_joint(35);
    item_model = saved_model;
}
