#include "types.h"
#include "pso/weapon/TItemWeaponHandgun.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/system/task/TMainTask.h"

TItemWpnHandGun::~TItemWpnHandGun() {}

TItem *TItemWpnHandGun::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnHandGun(tl_05, item);
    }
    return NULL;
}

TItemWpnHandGun::TItemWpnHandGun(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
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

void TItemWpnHandGun::update_weapon() {
    if (get_item_index() == 6) {
        refresh_owner_stats();
    }
}
