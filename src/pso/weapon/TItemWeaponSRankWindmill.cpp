#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/weapon/TItemWeaponSRankWindmill.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeaponSRank.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItem *TItemWeaponSRankWindmill::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSRankWindmill(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRankWindmill::TItemWeaponSRankWindmill(TObject *parent, TItemData *item) : TItemWeaponSRank(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    blade_angle = 0;
    blade_speed = ANGLE_DEGREES(18);
    attack_frames = 0;
    blend_off = 1;
}

TItemWeaponSRankWindmill::~TItemWeaponSRankWindmill() {}

void TItemWeaponSRankWindmill::update_weapon() {
    advance_angle_wrap(&blade_angle, blade_speed);
}

void TItemWeaponSRankWindmill::update_attack() {
    s32 speed;

    attack_frames++;
    if (!(attack_frames & 3)) {
        speed = blade_speed;
        if (speed < ANGLE_DEGREES(72)) {
            blade_speed = speed + ANGLE_DEGREES(1);
        }
    }
}

void TItemWeaponSRankWindmill::update_idle() {
    s32 speed;

    speed = blade_speed;
    if (speed > ANGLE_DEGREES(18)) {
        blade_speed = speed - ANGLE_DEGREES(1);
    }
}

void TItemWeaponSRankWindmill::draw_held_model() {
    NJS_OBJECT *blend_node;

    if (owner != NULL) {
        blend_node = item_model->child->sibling->sibling;
        if (blend_off == 0) {
            blend_node->evalflags |= NJD_EVAL_BREAK;
        }
        draw_weapon_model();
        this->update_trail_slot(0);
        if (blend_off == 0) {
            blend_node->evalflags &= ~NJD_EVAL_BREAK;
        }
    }
}

// Turns the blade by blade_angle (the name s_rank_windmill_turn_blade was inferred).
void TItemWeaponSRankWindmill::transform_model_node() {
    if (get_model_node_counter() == 3) {
        rotate_matrix_x(NULL, blade_angle);
    }
}
