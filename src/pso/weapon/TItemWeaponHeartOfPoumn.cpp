#include "types.h"
#include "pso/weapon/TItemWeaponHeartOfPoumn.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponMonkeyKingBar.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnNaganoClaw::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnNaganoClaw(tl_05, item);
    }
    return NULL;
}

TItemWpnNaganoClaw::TItemWpnNaganoClaw(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_trail_joints(this, 2, 1, 2);
    set_weapon_trail_joints(this, 3, 3, 4);
    set_weapon_flags(WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
}

TItemWpnNaganoClaw::~TItemWpnNaganoClaw() {}

void TItemWpnNaganoClaw::draw_held_model() {
    NJS_OBJECT *saved_model;
    draw_weapon_at_joint(49);
    update_trail_slot(0);
    update_trail_slot(1);
    saved_model = item_model;
    item_model = second_model;
    draw_weapon_at_joint(36);
    item_model = saved_model;
    update_trail_slot(2);
    update_trail_slot(3);
}
