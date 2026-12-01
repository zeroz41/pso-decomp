#include "pso/math/ClampedStep.h"
#include "types.h"
#include "pso/weapon/TItemWeaponHolyRay.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItem.h"
#include "pso/weapon/shoot/TItemShoot.h"
#include "pso/effect/item/TItemEffNeedle.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/MatrixOps.h"
#include "pso/math/AngleUnits.h"


void TItemWeaponHolyRay::update_idle() { ::add_angle_clamped(&rotation_x, -ANGLE_DEGREES(5), -ANGLE_DEGREES(40)); ::add_angle_clamped(&rotation_z, -ANGLE_DEGREES(5), -ANGLE_DEGREES(50)); }

void TItemWeaponHolyRay::update_attack() { ::add_angle_clamped(&rotation_x, ANGLE_DEGREES(10), 0); ::add_angle_clamped(&rotation_z, ANGLE_DEGREES(10), 0); }

void TItemWeaponHolyRay::transform_model_node() {
    s32 player_list;

    player_list = get_model_node_counter();
    switch (player_list) {
    case 1:
        rotate_matrix_z(0, -rotation_z);
        return;
    case 2:
        rotate_matrix_z(0, rotation_z);
        return;
    case 3:
        rotate_matrix_x(0, rotation_x);
        return;
    }
}

TItemWeaponHolyRay::TItemWeaponHolyRay(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    shot_callback = TItemShoot::spawn_shoot_particle_attached;
    hit_callback = (WeaponHitCallback)spawn_target_needle;
    impact_callback = spawn_needle_wall_impact;
    rotation_z = 0;
    rotation_x = 0;
}


TItem *TItemWeaponHolyRay::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponHolyRay(tl_05, item);
    }
    return NULL;
}


TItemWeaponHolyRay::~TItemWeaponHolyRay() {}
