#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponLavisCannon.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/effect/item/TItemEffLavis.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItemWeaponLavisCannon::~TItemWeaponLavisCannon() {}

TItem *TItemWeaponLavisCannon::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponLavisCannon(tl_05, item);
    }
    return NULL;
}

TItemWeaponLavisCannon::TItemWeaponLavisCannon(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    shot_callback = create_lavis_shot;
    shot_speed = 10.0f;
    rotation_z = 0;
}

void TItemWeaponLavisCannon::transform_model_node() {
    if (get_model_node_counter() == 2) {
        rotate_matrix_z(NULL, rotation_z);
        advance_angle_wrap(&rotation_z, ANGLE_DEGREES(36));
    }
}

void TItemWeaponLavisCannon::emit_marker_effects() {
    if (is_mode_two_and_ready()) {
        ((TItemWeapon *)this)->drain_owner_hp_fraction(0.05f);
        ((TItemWeapon *)this)->launch_rare_weapon_special(0, 1, 1.0f);
        return;
    }
    ((TItemWeapon *)this)->update_active_game_effect();
}
