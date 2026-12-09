#include "types.h"
#include "pso/weapon/TItemWeaponSRankPunch.h"
#include "pso/weapon/TItemWeaponSRankPsychogun.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/weapon/shoot/TItemShoot.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnOnTwinGun::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnOnTwinGun(tl_05, item);
    }
    return NULL;
}

TItemWpnOnTwinGun::TItemWpnOnTwinGun(TObject *parent, TItemData *item) : TItemWpnOriginalName(parent, item) {
    set_weapon_flags(WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK |
                     WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    shot_callback = create_gun_shot;
    impact_callback = spawn_weapon_impact_effect;
}

TItemWpnOnTwinGun::~TItemWpnOnTwinGun() {}

void TItemWpnOnTwinGun::draw_held_model() {
    sample_dual_muzzles(&shot_origins[0], &shot_origins[1]);
}

void TItemWpnOnTwinGun::emit_marker_effects() {
    debug_weapon_attack_hook();
    if (launch_shot(&shot_origins[0], 0, 0, 1) != 0) {
        launch_shot(&shot_origins[1], 0, 0, 0);
        return;
    }
    launch_shot(&shot_origins[1], 0, 0, 1);
}
