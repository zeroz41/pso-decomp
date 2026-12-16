#include "pso/math/ClampedStep.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWpnSpreadGun.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/weapon/shoot/TItemShoot.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

const s32 basic_shot_angle_table[6] = { 0, ANGLE_DEGREES(12), -ANGLE_DEGREES(12), ANGLE_DEGREES(25), -ANGLE_DEGREES(25),
                                        0 };

TItemWpnSpreadGun::~TItemWpnSpreadGun() {}

TItem *TItemWpnSpreadGun::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnSpreadGun(tl_05, item);
    }
    return NULL;
}

TItemWpnSpreadGun::TItemWpnSpreadGun(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    shot_callback = create_gun_shot;
    impact_callback = spawn_weapon_impact_effect;
    shot_speed = 15.0f;
    barrel_angle = ANGLE_DEGREES(45);
    slide_offset = 0.0f;
    barrel_nodes[2] = -1;
    barrel_nodes[3] = -1;
    barrel_angle = -1; // the original stores 0x220 again here, not slide_node
    switch (item->data1.data_u8[2]) {
    case 5:
        muzzle_joints[0] = 9;
        muzzle_joints[1] = 4;
        muzzle_joints[2] = 8;
        muzzle_joints[3] = 3;
        muzzle_joints[4] = 7;
        barrel_nodes[0] = 1;
        barrel_nodes[1] = 5;
        break;
    case 6:
        muzzle_joints[0] = 10;
        muzzle_joints[1] = 8;
        muzzle_joints[2] = 4;
        muzzle_joints[3] = 7;
        muzzle_joints[4] = 3;
        barrel_nodes[0] = 5;
        barrel_nodes[1] = 1;
        slide_node = 9;
        break;
    case 7:
        muzzle_joints[0] = 19;
        muzzle_joints[1] = 14;
        muzzle_joints[2] = 10;
        muzzle_joints[3] = 6;
        muzzle_joints[4] = 2;
        barrel_nodes[0] = 3;
        barrel_nodes[1] = 11;
        barrel_nodes[2] = 7;
        barrel_nodes[3] = 15;
        slide_node = 1;
        break;
    default:
        muzzle_joints[0] = 7;
        muzzle_joints[1] = 3;
        muzzle_joints[2] = 5;
        muzzle_joints[3] = 2;
        muzzle_joints[4] = 6;
        barrel_nodes[0] = 1;
        barrel_nodes[1] = 4;
        break;
    }
    if (item->data1.data_u8[2] >= 5) {
        set_color_node(-1);
    }
}

void TItemWpnSpreadGun::update_attack() {
    if (barrel_angle > 0) {
        ::add_angle_clamped(&barrel_angle, -ANGLE_DEGREES(45), 0);
    }
    ::approach_value(&slide_offset, 0.6f, 0.0f);
}

void TItemWpnSpreadGun::update_idle() {
    if (barrel_angle < ANGLE_DEGREES(45)) {
        ::add_angle_clamped(&barrel_angle, ANGLE_DEGREES(4), ANGLE_DEGREES(45));
    }
    ::approach_value(&slide_offset, -0.4f, -1.2f);
}

void TItemWpnSpreadGun::emit_marker_effects() {
    Vec pos;
    s32 i;

    // signed i but an unsigned != loop test (cmpwi i,0 / cmplwi i,5), as in the tree
    for (i = 0; (u32)i != 5U; i++) {
        get_joint_position(muzzle_joints[i], &pos);
        launch_shot(&pos, i, basic_shot_angle_table[i], 1);
        if (i == 0) {
            spawn_particle_effect(&pos, 9);
        }
    }
}

void TItemWpnSpreadGun::transform_model_node() {
    s32 node;
    s32 angle;

    node = get_model_node_counter();
    if (get_item_index() != 6) {
        if (node == slide_node) {
            translate_matrix(0, 0.0f, slide_offset, 0.0f);
        }
        angle = barrel_angle;
    } else {
        if (node == slide_node) {
            rotate_matrix_x(NULL, -barrel_angle);
        }
        angle = (barrel_angle * 2) / 3;
    }
    if (node == barrel_nodes[0] || node == barrel_nodes[2]) {
        rotate_matrix_z(NULL, angle);
    }
    if (node == barrel_nodes[1] || node == barrel_nodes[3]) {
        rotate_matrix_z(NULL, -angle);
    }
}
