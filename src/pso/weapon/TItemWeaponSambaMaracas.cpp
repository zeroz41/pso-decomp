#include "types.h"
#include "pso/weapon/TItemWeaponSambaMaracas.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/weapon/shoot/TItemShoot.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponSambaMaracas::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSambaMaracas(tl_05, item);
    }
    return NULL;
}

TItemWeaponSambaMaracas::TItemWeaponSambaMaracas(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    shot_callback = spawn_shoot_particle_9f;
    shot_speed = 11.0f;
}

TItemWeaponSambaMaracas::~TItemWeaponSambaMaracas() {}

void TItemWeaponSambaMaracas::draw_held_model() {
    sample_dual_muzzles(&shot_origins[0], &shot_origins[1]);
}

void TItemWeaponSambaMaracas::emit_marker_effects() {
    if (launch_shot(&shot_origins[0], 0, 0, 1) != 0) {
        launch_shot(&shot_origins[1], 0, 0, 0);
    } else {
        launch_shot(&shot_origins[1], 0, 0, 1);
    }
}
