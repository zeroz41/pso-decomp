#include "pso/system/SoundEffect.h"
#include "types.h"
#include <ginja/MatrixOps.h>
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/weapon/shoot/TItemShootWindmill.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/weapon/TItemWeaponWindmill.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/map/FloorArea.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponYasminkov9000M.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/task/TObject.h"
#include "pso/audio/SoundRequests.h"
#include <ginja/MatrixStack.h>
#include "AngleUnits.h"

void charge_ready_timer(TObject *weapon) {
    if (weapon != NULL) {
        static_cast<TItemWeaponWindmill *>(weapon)->charge_ready = 1;
    }
}

TItemShootWindmill::~TItemShootWindmill() {}

TItem *TItemWeaponWindmill::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponWindmill(tl_05, item);
    }
    return NULL;
}

TItemWeaponWindmill::TItemWeaponWindmill(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    shot_callback = create_shoot_model;
    rotation = 0;
    spin_speed = ANGLE_DEGREES(18);
    attack_frames = 0;
    charge_ready = 1;
}

TItemWeaponWindmill::~TItemWeaponWindmill() {}

void TItemWeaponWindmill::update_weapon() {
    advance_angle_wrap(&rotation, spin_speed);
}

void TItemWeaponWindmill::update_attack() {
    s32 speed;

    attack_frames++;
    if (!(attack_frames & 3)) {
        speed = spin_speed;
        if (speed < ANGLE_DEGREES(72)) {
            spin_speed = speed + ANGLE_DEGREES(1);
        }
    }
}

void TItemWeaponWindmill::update_idle() {
    s32 speed;

    speed = spin_speed;
    if (speed > ANGLE_DEGREES(18)) {
        spin_speed = speed - ANGLE_DEGREES(1);
    }
}

void TItemWeaponWindmill::draw_held_model() {
    NJS_OBJECT *blend_node;

    if (owner != NULL) {
        blend_node = item_model->child->sibling->sibling;
        if (charge_ready == 0) {
            blend_node->evalflags |= NJD_EVAL_BREAK;
        }
        draw_weapon_model();
        update_trail_slot(0);
        if (charge_ready == 0) {
            blend_node->evalflags &= ~NJD_EVAL_BREAK;
        }
    }
}

void TItemWeaponWindmill::transform_model_node() {
    if (get_model_node_counter() == 3) {
        rotate_matrix_x(0, rotation);
    }
}

void TItemWeaponWindmill::emit_marker_effects() {
    if (is_mode_two_and_ready()) {
        get_gun_point(&gun_point);
        if (spin_speed > ANGLE_DEGREES(36)) {
            send_activate_effect(0);
            TItemAttacker::spawn_item_timer(this, charge_ready_timer, 30);
            charge_ready = 0;
            return;
        }
        for_each_target_in_range(324.0f);
        return;
    }
    ((TItemWeapon *)this)->update_active_game_effect();
}

void TItemWeaponWindmill::activate_effect(s32) {
    if (owner != NULL && is_current_area_item_enabled()) {
        if (get_current_floor() == owner->get_floor() && get_mode() == ITEM_MODE_EQUIPPED) {
            set_sound_pitch_request(play_sound_effect(0x4001AA05, &owner->position, 0, 0), 0x300, 0);
            launch_shot(&gun_point, 0, 0, 1);
        }
    }
}

TItemShoot *create_shoot_model(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life) {
    TItemShootWindmill *shot = NULL;
    if (owner != NULL) {
        shot = new TItemShootWindmill(owner, pos, dir, life);
    }
    return shot;
}

TItemShootWindmill::TItemShootWindmill(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life)
    : TItemShootModel(owner, pos, dir, life) {
    rot.x = 0;
}

void TItemShootWindmill::hook() {
    this->rot.x = (this->rot.x + ANGLE_DEGREES(18));
}

void TItemShootWindmill::render() {
    if (TItemShootModel::is_owner_alive() && (this->model != NULL) && (this->texture_list != NULL)) {
        push_matrix();
        set_texlist(this->texture_list);
        post_translate_matrix(&this->m_pos.x);
        rotate_matrix_y(0, this->rot.y);
        rotate_matrix_x(0, this->rot.x);
        draw_ginja_object(this->model);
        pop_matrix();
    }
}
