#include "types.h"
#include "pso/weapon/TItemWeaponHandgun.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/system/task/TMainTask.h"

TItemWeaponHandgun::~TItemWeaponHandgun() {}

TItem *TItemWeaponHandgun::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponHandgun(tl_05, item);
    }
    return NULL;
}

TItemWeaponHandgun::TItemWeaponHandgun(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    impact_callback = spawn_weapon_impact_effect;
    if (item->data1.data_u8[2] >= 5U) {
        set_color_node(-1);
    }
}

TItem *TItemWeaponSuppressedGun::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSuppressedGun(tl_05, item);
    }
    return NULL;
}

TItemWeaponSuppressedGun::TItemWeaponSuppressedGun(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    impact_callback = spawn_weapon_impact_effect;
}

void TItemWeaponHandgun::update_weapon() {
    if (get_item_index() == 6) {
        refresh_owner_stats();
    }
}
