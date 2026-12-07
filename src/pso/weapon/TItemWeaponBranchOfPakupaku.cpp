#include "types.h"
#include "pso/weapon/TItemWeaponBranchOfPakupaku.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffCane.h"

TItem *TItemWeaponBranchOfPakupaku::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponBranchOfPakupaku(tl_05, item);
    }
    return NULL;
}

TItemWeaponBranchOfPakupaku::TItemWeaponBranchOfPakupaku(TObject *parent, TItemData *item)
    : TItemWeapon(parent, item) {}

TItemWeaponBranchOfPakupaku::~TItemWeaponBranchOfPakupaku() {}

void TItemWeaponBranchOfPakupaku::emit_marker_effects() {
    if (this->get_attack_stage() == 0) {
        TItemEffCane::spawn(tl_05, this, 1);
    }
}
