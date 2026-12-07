#include "types.h"
#include "pso/weapon/TItemWeaponRod.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponRod::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponRod(tl_05, item);
    }
    return NULL;
}

TItemWeaponRod::TItemWeaponRod(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    switch (item->data1.data_u8[2]) {
    case 5:
    case 6:
        set_weapon_trail_joints(this, 0, 3, 2);
        break;
    case 4:
        set_weapon_trail_joints(this, 0, 2, 1);
        break;
    default:
        set_weapon_trail_joints(this, 0, 2, 3);
        break;
    }
    if (item->data1.data_u8[2] >= 4U) {
        set_color_node(-1);
    }
}

TItemWeaponRod::~TItemWeaponRod() {}
