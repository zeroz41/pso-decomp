#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include <stdlib.h>
#include "pso/weapon/TItemWeaponHildebearsCane.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecFoie.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

void TItemWeapon::set_technique_roll_range(s32 range) {
    technique_roll_range = range;
}

s32 TItemWeapon::get_tp() {
    return (this->previous_technique_roll);
}

TItem *TItemWeaponHildebearsCane::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponHildebearsCane(tl_05, item);
    }
    return NULL;
}

TItemWeaponHildebearsCane::TItemWeaponHildebearsCane(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    open_angle = 0;
    open_state = WEAPON_OPEN_STATE_CLOSED;
    set_technique_roll_range(10);
}

TItemWeaponHildebearsCane::~TItemWeaponHildebearsCane() {}

void TItemWeaponHildebearsCane::on_equipped() {
    roll_technique();
    roll_technique();
}

void TItemWeaponHildebearsCane::update_weapon() {
    weapon_open_state state;
    s32 angle;

    state = open_state;
    if (state == WEAPON_OPEN_STATE_OPENING) {
        angle = open_angle;
        if (angle < ANGLE_DEGREES(60)) {
            open_angle = angle + ANGLE_DEGREES(12);
            if (open_angle >= ANGLE_DEGREES(60)) {
                open_angle = ANGLE_DEGREES(60);
                open_state = WEAPON_OPEN_STATE_OPEN;
            }
        }
    } else if (state == WEAPON_OPEN_STATE_CLOSING) {
        angle = open_angle;
        if (angle > 0) {
            open_angle = angle - ANGLE_DEGREES(6);
            if (open_angle <= 0) {
                open_angle = 0;
                open_state = WEAPON_OPEN_STATE_CLOSED;
            }
        }
    }
}

void TItemWeaponHildebearsCane::update_attack() {
    weapon_open_state state;

    state = open_state;
    if ((state == WEAPON_OPEN_STATE_CLOSING) || (state == WEAPON_OPEN_STATE_CLOSED)) {
        open_state = WEAPON_OPEN_STATE_OPENING;
    }
}

void TItemWeaponHildebearsCane::update_idle() {
    if (open_state == WEAPON_OPEN_STATE_OPEN) {
        open_state = WEAPON_OPEN_STATE_CLOSING;
    }
    if ((open_state == WEAPON_OPEN_STATE_CLOSED) && (((1.0f / 32768.0f) * (f32)rand()) < 0.1f)) {
        open_state = WEAPON_OPEN_STATE_OPENING;
    }
}

void TItemWeaponHildebearsCane::transform_model_node() {
    if (get_model_node_counter() == 1) {
        rotate_matrix_x(NULL, open_angle);
    }
}

void TItemWeaponHildebearsCane::emit_marker_effects() {
    Vec pos;
    TObjPlayer *player;

    if (is_mode_two_and_ready()) {
        if (get_joint_position(0, &pos) != 0) {
            player = owner;
            TTecFoie::create(player, &pos, player->rotation.y, get_tp());
            roll_technique();
        }
    } else {
        ((TItemWeapon *)this)->update_active_game_effect();
    }
}
