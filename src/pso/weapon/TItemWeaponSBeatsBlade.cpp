#include "pso/math/ClampedStep.h"
#include "types.h"
#include "pso/weapon/TItemWeaponSBeatsBlade.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItemWeaponSBeatsBlade::~TItemWeaponSBeatsBlade() {}

TItem *TItemWeaponSBeatsBlade::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSBeatsBlade(tl_05, item);
    }
    return NULL;
}

TItemWeaponSBeatsBlade::TItemWeaponSBeatsBlade(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    rotation_x = ANGLE_DEGREES(60);
    set_weapon_flags(WEAPON_FLAG_MODEL_IN_BOTH_HANDS | WEAPON_FLAG_BOTH_HANDS);
}

void TItemWeaponSBeatsBlade::transform_model_node() {
    if (get_model_node_counter() > 0) {
        rotate_matrix_x(NULL, rotation_x);
    }
}

void TItemWeaponSBeatsBlade::update_attack() {
    ::add_angle_clamped(&rotation_x, -ANGLE_DEGREES(10), 0);
}

void TItemWeaponSBeatsBlade::update_idle() {
    ::add_angle_clamped(&rotation_x, ANGLE_DEGREES(10), ANGLE_DEGREES(60));
}
