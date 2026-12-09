#include "types.h"
#include "pso/weapon/TItemWeaponBranchOfPakupaku.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffCane.h"

TItem *TItemWpnChaoBranch::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnChaoBranch(tl_05, item);
    }
    return NULL;
}

TItemWpnChaoBranch::TItemWpnChaoBranch(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {}

TItemWpnChaoBranch::~TItemWpnChaoBranch() {}

void TItemWpnChaoBranch::emit_marker_effects() {
    if (this->get_attack_stage() == 0) {
        TItemEffCane::spawn(tl_05, this, 1);
    }
}
