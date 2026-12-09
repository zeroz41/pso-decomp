#include "pso/math/ClampedStep.h"
#include "types.h"
#include <stddef.h>
#include "pso/weapon/TItemWeaponGAssassinsSabers.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItem *TItemWpnTwinAssasin::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnTwinAssasin(tl_05, item);
    }
    return NULL;
}

TItemWpnTwinAssasin::TItemWpnTwinAssasin(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_MODEL_IN_BOTH_HANDS | WEAPON_FLAG_BOTH_HANDS);
    pass1_angle = 0;
    pass2_angle = 0;
}

TItemWpnTwinAssasin::~TItemWpnTwinAssasin() {}

void TItemWpnTwinAssasin::update_attack() {
    ::add_angle_clamped(&pass2_angle, -ANGLE_DEGREES(15), 0);
    if (pass2_angle == 0) {
        ::add_angle_clamped(&pass1_angle, -ANGLE_DEGREES(15), 0);
    }
}

void TItemWpnTwinAssasin::update_idle() {
    ::add_angle_clamped(&pass1_angle, ANGLE_DEGREES(10), ANGLE_DEGREES(90));
    if (pass1_angle == ANGLE_DEGREES(90)) {
        ::add_angle_clamped(&pass2_angle, ANGLE_DEGREES(10), ANGLE_DEGREES(90));
    }
}

void TItemWpnTwinAssasin::transform_model_node() {
    switch (get_model_node_counter()) {
    case 1:
        rotate_matrix_x(NULL, pass1_angle);
        return;
    case 2:
        rotate_matrix_x(NULL, pass2_angle);
        return;
    }
}
