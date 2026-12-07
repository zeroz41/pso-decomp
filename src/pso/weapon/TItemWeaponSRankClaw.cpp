#include "types.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeaponSRankClaw.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItemWeaponSRankClaw::~TItemWeaponSRankClaw() {}

TItem *TItemWeaponSRankClaw::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSRankClaw(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRankClaw::TItemWeaponSRankClaw(TObject *parent, TItemData *item) : TItemWeaponSRank(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
}

void TItemWeaponSRankClaw::draw_held_model() {
    draw_weapon_at_joint(49);
    update_trail_slot(0);
    update_trail_slot(1);
}
