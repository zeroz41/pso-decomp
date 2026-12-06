#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponYasminkov2000H.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeaponYasminkov7000V.h"
#include "pso/enemy/gyaranzo/TObjGyaranzoMissile.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include <ginja/MatrixStack.h>
#include <ginja/AngleLookup.h>
#include "pso/weapon/TItemWeaponInfernoBazooka.h"
#include "AngleUnits.h"

// Yasminkov 7000V (inferred)
TItem *TItemWeaponYasminkov7000V::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponYasminkov7000V(tl_05, item);
    }
    return NULL;
}

TItemWeaponYasminkov7000V::TItemWeaponYasminkov7000V(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    shot_callback = NULL;
    impact_callback = spawn_weapon_impact_effect;
    shot_speed = 20.0f;
    state = WEAPON_OPEN_STATE_CLOSED;
    model_offset.z = 0.0f;
    model_offset.y = 0.0f;
    model_offset.x = 0.0f;
}

TItemWeaponYasminkov7000V::~TItemWeaponYasminkov7000V() {}

void TItemWeaponYasminkov7000V::emit_marker_effects() {
    Vec muzzle;
    this->state = WEAPON_OPEN_STATE_OPENING;
    get_gun_point(&muzzle);
    spawn_particle_effect(&muzzle, 9);
}

#pragma push
#pragma opt_common_subs off

void TItemWeaponYasminkov7000V::update_weapon() {
    Vec casing_velocity;
    s32 casing_angles[3];
    s32 angle;
    switch (this->state) {
    case WEAPON_OPEN_STATE_CLOSING:
        this->model_offset.y = (f32)(this->model_offset.y - 0.90000004f);
        if (this->model_offset.y <= 0.0f) {
            this->model_offset.y = 0.0f;
            this->state = WEAPON_OPEN_STATE_CLOSED;
            break;
        }
        break;
    case WEAPON_OPEN_STATE_OPENING:
        this->model_offset.y += 0.90000004f;
        if (2.7f <= this->model_offset.y) {
            this->model_offset.y = 2.7f;
            this->state = WEAPON_OPEN_STATE_OPEN;
            break;
        }
        break;
    case WEAPON_OPEN_STATE_OPEN:
        this->state = WEAPON_OPEN_STATE_CLOSING;
        angle = this->owner->rotation.y - ANGLE_DEGREES(90);
        casing_velocity.x = sin_table_lookup(angle);
        casing_velocity.y = 1.0f;
        casing_velocity.z = cos_table_lookup(angle);
        casing_angles[0] = ANGLE_DEGREES(90);
        casing_angles[1] = this->owner->rotation.y;
        casing_angles[2] = 0;
        launch_weapon_casing(tl_05, this, 2, &casing_velocity, &casing_angles[0]);
        break;
    }
}

#pragma pop

void TItemWeaponYasminkov7000V::transform_model_node() {
    if (get_model_node_counter() == 1) {
        post_translate_matrix(&this->model_offset.x);
    }
}
