#include "types.h"
#include "pso/weapon/TItemWeaponSRankBlade.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

void TItemWpnOriginalName::start_attack_effect() {}

TItemWpnOnBlade::~TItemWpnOnBlade() {}

TItem *TItemWpnOnBlade::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnOnBlade(tl_05, item);
    }
    return NULL;
}

TItemWpnOnBlade::TItemWpnOnBlade(TObject *parent, TItemData *item) : TItemWpnOriginalName(parent, item) {
    set_weapon_flags(WEAPON_FLAG_MODEL_IN_BOTH_HANDS | WEAPON_FLAG_BOTH_HANDS);
}
