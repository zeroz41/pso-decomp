#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponSRankWand.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffCane.h"

TItemWeaponSRankWand::~TItemWeaponSRankWand() {}

TItem *TItemWeaponSRankWand::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSRankWand(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRankWand::TItemWeaponSRankWand(TObject *parent, TItemData *item) : TItemWeaponSRank(parent, item) {}

void TItemWeaponSRankWand::start_attack_effect() {
    if (get_attack_stage() == 0) {
        TItemEffCane::spawn_pair(tl_05, this, 1, 2);
    }
}
