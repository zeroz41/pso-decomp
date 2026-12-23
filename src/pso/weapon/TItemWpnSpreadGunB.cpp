#include "pso/math/ClampedStep.h"
#include "types.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemAttacker.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/weapon/TItemEffCartridge.h"
#include "pso/system/vector.h"
#include "pso/item/TItem.h"
#include <ginja/MatrixTransforms.h>
#include "pso/weapon/TItemWpnSpreadGunB.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/weapon/TItemWeapon.h"
#include <ginja/MatrixReflect.h>
#include <ginja/AngleLookup.h>
#include <stdlib.h>
#include "pso/effect/item/TItemEffFlame.h"
#include "pso/weapon/shoot/TItemShoot.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include <ginja/MatrixStack.h>
#include <ginja/MatrixOps.h>
#include "AngleUnits.h"

void TItemWpnSpreadGunB::emit_marker_effects() {
    recoil_state = BAZOOKA_RECOIL_SLIDING_BACK;
}

TItemWpnSpreadGunB::~TItemWpnSpreadGunB() {}

void expire_weapon_casing(TObject *p) {
    p->queue_destruction();
}

TItemEffCartridge::~TItemEffCartridge() {}

TItem *TItemWpnSpreadGunB::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnSpreadGunB(tl_05, item);
    }
    return NULL;
}

TItemWpnSpreadGunB::TItemWpnSpreadGunB(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    barrel_offset = 0.0f;
    impact_callback = spawn_flame_wall_impact;
    recoil_state = BAZOOKA_RECOIL_AT_REST;
    hit_callback = play_target_impact_effect;
    shot_callback = create_shoot_model_with_particles;
    shot_speed = 15.0f;
}

void TItemWpnSpreadGunB::update_weapon() {
    s32 ang;
    Vec v;
    s32 rotation[3];
    if (this->recoil_state == BAZOOKA_RECOIL_SLIDING_BACK) {
        ::approach_value(&barrel_offset, -0.5f, -2.0f);
        if (barrel_offset == -2.0f) {
            this->recoil_state = BAZOOKA_RECOIL_RETURNING;
            ang = owner->rotation.y + ANGLE_DEGREES(90);
            v.x = sin_table_lookup(ang);
            v.y = 0.0f;
            v.z = cos_table_lookup(ang);
            rotation[0] = ANGLE_DEGREES(90);
            rotation[1] = owner->rotation.y;
            rotation[2] = 0;
            launch_weapon_casing(tl_05, this, 3, &v, rotation);
        }
    } else if (this->recoil_state == BAZOOKA_RECOIL_RETURNING) {
        ::approach_value(&barrel_offset, 0.2f, 0.0f);
        if (barrel_offset == 0.0f) {
            this->recoil_state = BAZOOKA_RECOIL_AT_REST;
        }
    }
}

void TItemWpnSpreadGunB::transform_model_node() {
    if (get_model_node_counter() == 1) {
        translate_matrix(0, 0.0f, -1.0f * barrel_offset, 0.0f);
    }
}

TItemEffCartridge::TItemEffCartridge(TObject *parent, TItem *item, Vec *position, Vec *velocity, s32 *rotation)
    : TObject(parent) {
    item_id = item->get_item_id();
    VecCopy(&this->position, position);
    copy_xyz(&rotation_x, rotation);
    VecCopy(&this->velocity, velocity);
    this->velocity.x *= __fmadds(0.5f, (1.0f / 32768.0f) * (f32)rand(), 0.5f);
    this->velocity.y *= __fmadds(0.5f, (1.0f / 32768.0f) * (f32)rand(), 0.5f);
    this->velocity.z *= __fmadds(0.5f, (1.0f / 32768.0f) * (f32)rand(), 0.5f);
}

void TItemEffCartridge::run_task() {
    if (find_equipped_item(item_id) == NULL) {
        queue_destruction();
        return;
    }
    vec3_add_to(&position, &velocity);
    velocity.y += -0.2f;
}

void TItemEffCartridge::render() {
    NJS_OBJECT *child;
    TItemEquipBase *equipped_item;

    equipped_item = (TItemEquipBase *)find_equipped_item(item_id);
    if (equipped_item != NULL) {
        child = equipped_item->second_model;
        if (child != NULL) {
            set_texlist(equipped_item->get_texlist());
            push_matrix();
            post_translate_matrix(&position.x);
            rotate_matrix_y(0, rotation_y);
            rotate_matrix_x(0, rotation_x);
            rotate_matrix_z(0, rotation_z);
            draw_ginja_object(child);
            pop_matrix();
        }
    }
}

void launch_weapon_casing(TObject *parent, TItemWeapon *item, s32 joint, Vec *velocity, s32 *angle) {
    Vec joint_pos;
    TObject *object;
    if (parent == NULL) {
        return;
    }
    if (item == NULL) {
        return;
    }
    if (velocity == NULL) {
        return;
    }
    if (angle == NULL) {
        return;
    }
    if (item->get_joint_position(joint, &joint_pos) == 0) {
        return;
    }
    object = new TItemEffCartridge(parent, item, &joint_pos, velocity, angle);
    TItemAttacker::spawn_item_timer(object, (ItemTimerCallback)expire_weapon_casing, 15);
}

void spawn_weapon_casing(TObject *parent, TItem *item, Vec *pos, Vec *velocity, s32 *angle) {
    TObject *p;
    if (parent == NULL) {
        return;
    }
    if (item == NULL) {
        return;
    }
    if (pos == NULL) {
        return;
    }
    if (velocity == NULL) {
        return;
    }
    if (angle == NULL) {
        return;
    }
    p = new TItemEffCartridge(parent, item, pos, velocity, angle);
    TItemAttacker::spawn_item_timer(p, (ItemTimerCallback)expire_weapon_casing, 15);
}
