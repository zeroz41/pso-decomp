#include "types.h"
#include <stddef.h>
#include "pso/weapon/TItemWeaponMorningGlory.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"

void TItemWpnBarlog::update_weapon() {
    refresh_owner_stats();
}

void TItemWpnBarlog::draw_held_model() {
    draw_weapon_at_joint(48);
    update_trail_slot(0);
    update_trail_slot(1);
    update_trail_slot(2);
}

TItemWpnBarlog::TItemWpnBarlog(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_trail_joints(this, 2, 6, 5);
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
}

TItem *TItemWpnBarlog::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnBarlog(tl_05, item);
    }
    return NULL;
}
