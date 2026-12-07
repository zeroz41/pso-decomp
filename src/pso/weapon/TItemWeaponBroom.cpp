#include "types.h"
#include "pso/weapon/TItemWeaponBroom.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffCane.h"

TItem *TItemWeaponBroom::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponBroom(tl_05, item);
    }
    return NULL;
}

TItemWeaponBroom::TItemWeaponBroom(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {}

TItemWeaponBroom::~TItemWeaponBroom() {}

void TItemWeaponBroom::emit_marker_effects() {
    if (this->get_attack_stage() == 0) {
        TItemEffCane::spawn(tl_05, this, 1);
    }
}
