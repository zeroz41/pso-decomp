#include "pso/system/SoundEffect.h"
#include "types.h"
#include <ginja/MatrixOps.h>
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include "pso/weapon/shoot/TItemShootWindCane.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PrsTextureLoad.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/weapon/TItemWpnWindCane.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/map/FloorArea.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWpnYasuMachineGun.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixReflect.h>
#include "pso/object/base/TObjAction.h"
#include "pso/system/task/TObject.h"
#include "pso/audio/SoundRequests.h"
#include <ginja/MatrixStack.h>
#include "AngleUnits.h"
#include "pso/system/scene/TScene.h"

void charge_ready_timer(TObject *weapon) {
    if (weapon != NULL) {
        static_cast<TItemWpnWindCane *>(weapon)->charge_ready = 1;
    }
}

TItemShootWindCane::~TItemShootWindCane() {}

TItem *TItemWpnWindCane::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnWindCane(tl_05, item);
    }
    return NULL;
}

TItemWpnWindCane::TItemWpnWindCane(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    shot_callback = create_shoot_model;
    rotation = 0;
    spin_speed = ANGLE_DEGREES(18);
    attack_frames = 0;
    charge_ready = 1;
}

TItemWpnWindCane::~TItemWpnWindCane() {}

void TItemWpnWindCane::update_weapon() {
    advance_angle_wrap(&rotation, spin_speed);
}

void TItemWpnWindCane::update_attack() {
    s32 speed;

    attack_frames++;
    if (!(attack_frames & 3)) {
        speed = spin_speed;
        if (speed < ANGLE_DEGREES(72)) {
            spin_speed = speed + ANGLE_DEGREES(1);
        }
    }
}

void TItemWpnWindCane::update_idle() {
    s32 speed;

    speed = spin_speed;
    if (speed > ANGLE_DEGREES(18)) {
        spin_speed = speed - ANGLE_DEGREES(1);
    }
}

void TItemWpnWindCane::draw_held_model() {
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

void TItemWpnWindCane::transform_model_node() {
    if (get_model_node_counter() == 3) {
        rotate_matrix_x(0, rotation);
    }
}

void TItemWpnWindCane::emit_marker_effects() {
    if (is_special_attack()) {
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
    update_active_game_effect();
}

void TItemWpnWindCane::activate_effect(s32) {
    if (owner != NULL && is_current_area_item_enabled()) {
        if (get_current_floor() == owner->get_floor() && get_mode() == ITEM_MODE_EQUIPPED) {
            set_sound_pitch_request(play_sound_effect(0x4001AA05, &owner->position, 0, 0), 0x300, 0);
            launch_shot(&gun_point, 0, 0, 1);
        }
    }
}

TItemShoot *create_shoot_model(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life) {
    TItemShootWindCane *shot = NULL;
    if (owner != NULL) {
        shot = new TItemShootWindCane(owner, pos, dir, life);
    }
    return shot;
}

TItemShootWindCane::TItemShootWindCane(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life)
    : TItemShootModel(owner, pos, dir, life) {
    rot.x = 0;
}

void TItemShootWindCane::hook() {
    this->rot.x = (this->rot.x + ANGLE_DEGREES(18));
}

void TItemShootWindCane::render() {
    if (!is_owner_alive()) {
        return;
    }
    if (this->model == NULL) {
        return;
    }
    if (this->texture_list == NULL) {
        return;
    }
    push_matrix();
    set_texlist(this->texture_list);
    post_translate_matrix(&this->m_pos.x);
    rotate_matrix_y(0, this->rot.y);
    rotate_matrix_x(0, this->rot.x);
    draw_ginja_object(this->model);
    pop_matrix();
}
