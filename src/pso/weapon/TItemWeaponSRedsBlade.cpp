#include "pso/math/ClampedStep.h"
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponSRedsBlade.h"
#include "pso/item/TItem.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecDeband.h"
#include "pso/technique/TTecSifta.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItemWeaponSRedsBlade::~TItemWeaponSRedsBlade() {}

TItem *TItemWeaponSRedsBlade::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponSRedsBlade(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRedsBlade::TItemWeaponSRedsBlade(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    rotation_x = ANGLE_DEGREES(60);
    set_weapon_flags(WEAPON_FLAG_MODEL_IN_BOTH_HANDS | WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_SPECIAL_AS_HEAVY |
                     WEAPON_FLAG_NO_DEFAULT_ATTACK);
    set_technique_roll_range(2);
}

void TItemWeaponSRedsBlade::transform_model_node() {
    if (get_model_node_counter() == 1) {
        rotate_matrix_x(NULL, rotation_x);
    }
}

void TItemWeaponSRedsBlade::on_equipped() {
    roll_technique();
    roll_technique();
}

void TItemWeaponSRedsBlade::update_attack() {
    ::add_angle_clamped(&rotation_x, -ANGLE_DEGREES(10), 0);
}

void TItemWeaponSRedsBlade::update_idle() {
    ::add_angle_clamped(&rotation_x, ANGLE_DEGREES(10), ANGLE_DEGREES(60));
}

void TItemWeaponSRedsBlade::emit_marker_effects() {
    if (is_mode_two_and_ready()) {
        if (((TItemWeapon *)this)->get_tp() == 0) {
            TTecDeband::create(owner, &owner->position, 2);
        } else {
            TTecSifta::create(owner, &owner->position, 2);
        }
        roll_technique();
        return;
    }
    ((TItemWeapon *)this)->update_active_game_effect();
}
