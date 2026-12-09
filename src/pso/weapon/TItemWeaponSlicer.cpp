#include "pso/math/ClampedStep.h"
#include "types.h"
#include "pso/weapon/TItemWeaponSlicer.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/item/TItem.h"
#include "pso/technique/TTecSlicer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjActionHelpers.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/weapon/SlicerLaunchState.h"
#include "pso/object/base/TObjBase.h"
#include "AngleUnits.h"

TItemWeaponSlicer::~TItemWeaponSlicer() {}

TItem *TItemWeaponSlicer::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSlicer(tl_05, item);
    }
    return NULL;
}

TItemWeaponSlicer::TItemWeaponSlicer(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    rotation = 0;
    switch (item->data1.data_u8[2]) {
    case 6:
        break;
    case 5:
        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;
        break;
    case 7:
        scale.x = 0.0f;
        scale.y = 0.0f;
        scale.z = 0.0f;
        break;
    }
}

void TItemWeaponSlicer::update_attack() {
    switch (get_item_index()) {
    case 5:
        ::approach_value(&scale.z, 0.2f, 1.0f);
        if (1.0f <= scale.z) {
            ::add_angle_clamped(&rotation, -ANGLE_DEGREES(60), 0);
        }
    case 6:
        return;
    case 7:
        ::approach_value(&scale.z, 1.6f, 0.0f);
        ::add_angle_clamped(&rotation, ANGLE_DEGREES(60), 0);
        break;
    }
}

void TItemWeaponSlicer::update_idle() {
    int limit;
    switch (get_item_index()) {
    case 5:
        ::add_angle_clamped(&rotation, ANGLE_DEGREES(30), ANGLE_DEGREES(180));
        limit = ANGLE_DEGREES(180);
        if (limit <= rotation) {
            ::approach_value(&scale.z, -0.1f, 0.6f);
        }
        break;
    case 6:
        break;
    case 7:
        ::approach_value(&scale.z, -0.7f, -2.8f);
        ::add_angle_clamped(&rotation, -ANGLE_DEGREES(30), -ANGLE_DEGREES(180));
        break;
    }
}

void TItemWeaponSlicer::emit_marker_effects() {
    SlicerLaunchState launch;
    init_slicer_launch_state(&launch);
    launch.player_id = owner->get_entity_id();
    launch.item_id = get_item_id();
    launch.texlist = texlist;
    launch.model = second_model;
    launch.attack_kind = owner->attack_state.get_validated_attack_kind();
    launch.combo_stage = owner->attack_state.get_validated_attack_stage();
    launch.damage_multiplier = owner->get_attack_damage_scale();
    // copy_argb reads the color get_weapon_color returns, with no named copy.
#ifdef __MWERKS__
    copy_argb(&launch.color, &get_weapon_color());
#else
    NJS_ARGB color = get_weapon_color();
    copy_argb(&launch.color, &color);
#endif
    launch.facing = owner->rotation.y;
    get_joint_position(1, &launch.first_joint);
    get_joint_position(2, &launch.second_joint);
    TTecSlicer::create(&launch);
}

void TItemWeaponSlicer::transform_model_node() {
    s32 player_list;

    switch (get_item_index()) {
    case 5:
        player_list = get_model_node_counter();
        switch (player_list) {
        case 1:
            rotate_matrix_x(0, rotation);
            return;
        case 2:
            scale_current_matrix(&scale.x);
            return;
        }
        break;
    case 7:
        switch (get_model_node_counter()) {
        case 4:
            post_translate_matrix(&scale.x);
            return;
        case 2:
            rotate_matrix_z(0, rotation);
            break;
        }
        break;
    }
}
