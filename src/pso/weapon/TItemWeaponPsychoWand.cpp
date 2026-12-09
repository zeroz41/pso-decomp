#include "pso/technique/TTecZonde.h"
#include "pso/object/base/TObjAction.h"
#include "pso/math/ClampedStep.h"
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include <stdlib.h>
#include "pso/weapon/TItemWeaponPsychoWand.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjActionHelpers.h"
#include "pso/technique/TTecBarta.h"
#include "pso/technique/TTecFoie.h"
#include "pso/map/FloorArea.h"
#include "pso/item/TItem.h"
#include <ginja/MatrixTransforms.h>
#include <ginja/MatrixOps.h>
#include "pso/system/vector.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/CapturedTargetList.h"
#include "pso/effect/item/TItemEffCane.h"
#include "AngleUnits.h"

TItemWeaponPsychoWand::~TItemWeaponPsychoWand() {}

void TItemWeaponPsychoWand::on_unequipped() {
    last_tp = -1;
}

void TItemWeaponPsychoWand::on_equipped() {
    last_tp = -1;
}

TItem *TItemWeaponPsychoWand::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponPsychoWand(tl_05, item);
    }
    return NULL;
}

TItemWeaponPsychoWand::TItemWeaponPsychoWand(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    rotation_z = 0;
    extension = 0.0f;
    last_tp = -1;
    cast_point.x = cast_point.y = cast_point.z = 0.0f;
    cast_rotation_y = 0;
    targets.count = 0;
}

void TItemWeaponPsychoWand::update_attack() {
    ::approach_value(&extension, -2.0f, 0.0f);
    if (extension == 0.0f) {
        ::add_angle_clamped(&rotation_z, -ANGLE_DEGREES(10), 0);
    }
}

void TItemWeaponPsychoWand::update_idle() {
    ::add_angle_clamped(&rotation_z, ANGLE_DEGREES(5), ANGLE_DEGREES(60));
    if (rotation_z == ANGLE_DEGREES(60)) {
        ::approach_value(&extension, 0.5f, 6.0f);
    }
}

void TItemWeaponPsychoWand::transform_model_node() {
    switch (get_model_node_counter()) {
    case 2:
        rotate_matrix_z(NULL, rotation_z);
        return;
    case 5:
        rotate_matrix_z(NULL, -rotation_z);
        return;
    case 1:
        translate_matrix(0, 0.0f, -1.0f * extension, 0.0f);
        return;
    case 3:
    case 4:
    case 6:
        begin_effect_render();
        return;
    }
}

void TItemWeaponPsychoWand::emit_marker_effects() {
    if (get_attack_stage() == 0) {
        TItemEffCane::spawn(tl_05, this, 4);
    }
    if (is_special_attack()) {
        psycho_wand_roll_extra();
        return;
    }
    update_active_game_effect();
}

void TItemWeaponPsychoWand::update_weapon() {
    s16 tp;
    s16 spent;

    if (is_current_area_item_enabled()) {
        tp = owner->get_actor_tp();
        spent = last_tp - tp;
        if (spent != 0) {
            last_tp = tp;
        }
        if (spent > 0) {
            subtract_actor_hp(owner, spent);
            add_actor_tp((TObjAction *)owner, spent / 2);
        }
    }
}

void TItemWeaponPsychoWand::psycho_wand_roll_extra() {
    CapturedTargetList *lockon_targets;
    CapturedTarget *target;

    get_joint_position(4, &cast_point);
    lockon_targets = owner->get_lockon_targets();
    target = lockon_targets->get_captured_target_entry(0);
    if (lockon_targets->get_captured_target_count() != 0) {
        targets.count = 1;
        targets.records[0].id = target->get_uid();
        targets.records[0].flag = target->get_captured_target_collider_index();
    } else {
        targets.count = 0;
    }
    cast_rotation_y = owner->rotation.y;
    VecCopy(&cast_position, &owner->position);
    send_activate_effect(3.0f * ((1.0f / 32768.0f) * (f32)rand()));
}

void TItemWeaponPsychoWand::activate_effect(s32 effect) {
    if (owner != NULL && is_current_area_item_enabled()) {
        if (get_current_floor() == owner->get_floor()) {
            switch (effect) {
            case 0:
                TTecZonde::create(owner, &cast_point, &targets, 10);
                return;
            case 1:
                TTecFoie::create(owner, &cast_point, cast_rotation_y, 10);
                return;
            case 2:
                TTecBarta::create_ex(owner, &cast_position, cast_rotation_y, 10);
                break;
            }
        }
    }
}
