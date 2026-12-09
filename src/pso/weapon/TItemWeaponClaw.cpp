#include "types.h"
#include "pso/weapon/TItemWeaponClaw.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItemWpnClaw::~TItemWpnClaw() {}

TItem *TItemWpnClaw::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnClaw(tl_05, item);
    }
    return NULL;
}

TItemWpnClaw::TItemWpnClaw(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
}

void TItemWpnClaw::draw_held_model() {
    draw_weapon_at_joint(49);
    update_trail_slot(0);
    update_trail_slot(1);
}
