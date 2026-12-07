#include "types.h"
#include "pso/weapon/TItemWeaponSRankPunch.h"
#include "pso/weapon/TItemWeaponSRankMechgun.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItemWeaponSRankMechgun::~TItemWeaponSRankMechgun() {}

TItem *TItemWeaponSRankMechgun::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSRankMechgun(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRankMechgun::TItemWeaponSRankMechgun(TObject *parent, TItemData *item) : TItemWeaponSRank(parent, item) {
    set_weapon_flags(WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    impact_callback = spawn_weapon_impact_effect;
}

void TItemWeaponSRankMechgun::draw_held_model() {
    sample_dual_muzzles(&shot_origins[0], &shot_origins[1]);
}

void TItemWeaponSRankMechgun::emit_marker_effects() {
    debug_weapon_attack_hook();
    if (launch_shot(&shot_origins[0], 0, 0, 1) != 0) {
        launch_shot(&shot_origins[1], 0, 0, 0);
        return;
    }
    launch_shot(&shot_origins[1], 0, 0, 1);
}
