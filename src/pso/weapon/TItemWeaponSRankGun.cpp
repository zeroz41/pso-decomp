#include "types.h"
#include "pso/weapon/TItemWeaponSRankGun.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItemWpnOnHandGun::~TItemWpnOnHandGun() {}

TItem *TItemWpnOnHandGun::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnOnHandGun(tl_05, item);
    }
    return NULL;
}

TItemWpnOnHandGun::TItemWpnOnHandGun(TObject *parent, TItemData *item) : TItemWpnOriginalName(parent, item) {
    impact_callback = spawn_weapon_impact_effect;
}
