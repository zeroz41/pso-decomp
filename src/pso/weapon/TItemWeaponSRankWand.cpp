#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponSRankWand.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffCane.h"

TItemWpnOnCane::~TItemWpnOnCane() {}

TItem *TItemWpnOnCane::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnOnCane(tl_05, item);
    }
    return NULL;
}

TItemWpnOnCane::TItemWpnOnCane(TObject *parent, TItemData *item) : TItemWpnOriginalName(parent, item) {}

void TItemWpnOnCane::start_attack_effect() {
    if (get_attack_stage() == 0) {
        TItemEffCane::spawn_pair(tl_05, this, 1, 2);
    }
}
