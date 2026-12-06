#include "types.h"
#include "pso/weapon/TItemWeaponFlightFan.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/technique/TTecSlicer.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"
#include "pso/player/PlayerAttackController.h"
#include "pso/object/base/TObjBase.h"
#define SLICER_LAUNCH_STATE_OUT_OF_LINE
#include "pso/weapon/SlicerLaunchState.h"
#include "AngleUnits.h"

TItem *TItemWeaponFlightFan::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponFlightFan(tl_05, item);
    }
    return NULL;
}

TItemWeaponFlightFan::TItemWeaponFlightFan(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    rotation_x = 0;
    scale.x = scale.y = scale.z = 1.0f;
}

TItemWeaponFlightFan::~TItemWeaponFlightFan() {}

void TItemWeaponFlightFan::emit_marker_effects() {
    SlicerLaunchState tec;

    init_slicer_launch_state(&tec);
    tec.player_id = owner->get_entity_id();
    tec.item_id = get_item_id();
    tec.texlist = texlist;
    tec.model = second_model;
    tec.attack_kind = owner->attack_state.get_validated_attack_kind();
    tec.combo_stage = owner->attack_state.get_validated_attack_stage();
    tec.damage_multiplier = owner->get_attack_damage_scale();
    tec.color.a = 1.0f;
    tec.color.r = 0.0f;
    tec.color.g = 1.0f;
    tec.color.b = 0.7f;
    tec.facing = owner->rotation.y;
    get_joint_position(5, &tec.first_joint);
    get_joint_position(4, &tec.second_joint);
    TTecSlicer::create(&tec);
}

void TItemWeaponFlightFan::update_attack() {
    rotation_x = ANGLE_DEGREES(60);
    scale.x = scale.y = scale.z = 10.0f;
}

void TItemWeaponFlightFan::update_idle() {
    rotation_x = 0;
    scale.x = scale.y = scale.z = 1.0f;
}

void TItemWeaponFlightFan::transform_model_node() {
    switch (get_model_node_counter()) {
    case 1:
        rotate_matrix_x(NULL, rotation_x);
        return;
    case 2:
        scale_current_matrix(&scale.x);
        return;
    case 3:
        rotate_matrix_x(NULL, -rotation_x);
        return;
    }
}
