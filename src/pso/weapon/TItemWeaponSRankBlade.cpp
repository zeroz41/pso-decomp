#include "types.h"
#include "pso/weapon/TItemWeaponSRankBlade.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

void TItemWeaponSRank::start_attack_effect() {}

TItemWeaponSRankBlade::~TItemWeaponSRankBlade() {}

TItem *TItemWeaponSRankBlade::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSRankBlade(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRankBlade::TItemWeaponSRankBlade(TObject *parent, TItemData *item) : TItemWeaponSRank(parent, item) {
    set_weapon_flags(0x600);
}
