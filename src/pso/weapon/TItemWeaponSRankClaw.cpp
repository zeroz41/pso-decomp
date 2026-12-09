#include "types.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeaponSRankClaw.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItemWpnOnClaw::~TItemWpnOnClaw() {}

TItem *TItemWpnOnClaw::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnOnClaw(tl_05, item);
    }
    return NULL;
}

TItemWpnOnClaw::TItemWpnOnClaw(TObject *parent, TItemData *item) : TItemWpnOriginalName(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
}

void TItemWpnOnClaw::draw_held_model() {
    draw_weapon_at_joint(49);
    update_trail_slot(0);
    update_trail_slot(1);
}
