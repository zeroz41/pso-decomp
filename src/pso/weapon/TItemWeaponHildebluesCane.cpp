#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponHildebluesCane.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecGiBarta.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixOps.h>
#include <stdlib.h>
#include "AngleUnits.h"

TItem *TItemWeaponHildebluesCane::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponHildebluesCane(tl_05, item);
    }
    return NULL;
}

TItemWeaponHildebluesCane::TItemWeaponHildebluesCane(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    open_angle = 0;
    open_state = WEAPON_OPEN_STATE_CLOSED;
    set_technique_roll_range(10);
}

TItemWeaponHildebluesCane::~TItemWeaponHildebluesCane() {}

void TItemWeaponHildebluesCane::on_equipped() {
    roll_technique();
    roll_technique();
}

void TItemWeaponHildebluesCane::update_weapon() {
    weapon_open_state open_state;
    s32 open_angle;
    s32 angle;
    open_state = this->open_state;
    if (open_state == WEAPON_OPEN_STATE_OPENING) {
        open_angle = this->open_angle;
        if (open_angle < ANGLE_DEGREES(60)) {
            this->open_angle = (open_angle + ANGLE_DEGREES(12));
            if (this->open_angle >= ANGLE_DEGREES(60)) {
                this->open_angle = ANGLE_DEGREES(60);
                this->open_state = WEAPON_OPEN_STATE_OPEN;
            }
        }
    } else if (open_state == WEAPON_OPEN_STATE_CLOSING) {
        angle = this->open_angle;
        if (angle > 0) {
            this->open_angle = (angle - ANGLE_DEGREES(6));
            if (this->open_angle <= 0) {
                this->open_angle = 0;
                this->open_state = WEAPON_OPEN_STATE_CLOSED;
            }
        }
    }
}

void TItemWeaponHildebluesCane::update_attack() {
    weapon_open_state open_state;

    open_state = this->open_state;
    if ((open_state == WEAPON_OPEN_STATE_CLOSING) || (open_state == WEAPON_OPEN_STATE_CLOSED)) {
        this->open_state = WEAPON_OPEN_STATE_OPENING;
    }
}

void TItemWeaponHildebluesCane::update_idle() {
    if (this->open_state == WEAPON_OPEN_STATE_OPEN) {
        this->open_state = WEAPON_OPEN_STATE_CLOSING;
    }
    if ((this->open_state == WEAPON_OPEN_STATE_CLOSED) && (((1.0f / 32768.0f) * (f32)rand()) < 0.1f)) {
        this->open_state = WEAPON_OPEN_STATE_OPENING;
    }
}

void TItemWeaponHildebluesCane::transform_model_node() {
    if (get_model_node_counter() == 1) {
        rotate_matrix_x(0, this->open_angle);
    }
}

void TItemWeaponHildebluesCane::emit_marker_effects() {
    Vec muzzle;
    TObjPlayer *owner;

    if (is_mode_two_and_ready()) {
        if (get_joint_position(0, &muzzle) != 0) {
            owner = this->owner;
            TTecGiBarta::create_ex(owner, &muzzle, owner->rotation.y, (((TItemWeapon *)this)->get_tp()));
            roll_technique();
        }
    } else {
        ((TItemWeapon *)this)->update_active_game_effect();
    }
}
