#include "pso/math/ClampedStep.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponPartisan.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/TPlyDispData.h"
#include <ginja/MatrixOps.h>
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItem *TItemWeaponPartisan::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponPartisan(tl_05, item);
    }
    return NULL;
}

TItemWeaponPartisan::TItemWeaponPartisan(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    rotation = 0;
    scale.x = 1.0f;
    scale.y = 1.0f;
    scale.z = 1.0f;
    first_translation.x = 0.0f;
    first_translation.y = 0.0f;
    first_translation.z = 0.0f;
    second_translation.x = 0.0f;
    second_translation.y = 0.0f;
    second_translation.z = 0.0f;
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    if (get_item_index() == 6) {
        set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY);
    }
}

void TItemWeaponPartisan::update_weapon() {
    s32 speed;

    if (get_item_index() == 6) {
        speed = owner->get_actor_meseta() / 100000;
        speed = speed * ANGLE_DEGREES(3);
        if (speed > ANGLE_DEGREES(30)) {
            speed = ANGLE_DEGREES(30);
        }
        advance_angle_wrap(&rotation, speed + ANGLE_DEGREES(30));
    }
}

void TItemWeaponPartisan::update_attack() {
    if (get_item_index() == 5) {
        ::approach_value(&first_translation.y, 0.5f, 0.0f);
        ::approach_value(&second_translation.y, -0.25f, 0.0f);
        if (0.0f <= first_translation.y) {
            ::approach_value(&scale.z, 0.5f, 1.0f);
        }
    }
}

void TItemWeaponPartisan::update_idle() {
    if (get_item_index() == 5) {
        ::approach_value(&scale.z, 0.2f, 0.0f);
        if (scale.z <= 0.0f) {
            ::approach_value(&first_translation.y, -0.2f, -1.055f);
            ::approach_value(&second_translation.y, 0.15f, 0.75f);
        }
    }
}

void TItemWeaponPartisan::transform_model_node() {
    switch ((s32)get_item_index()) {
    case 6:
        if (get_model_node_counter() == 4) {
            rotate_matrix_z(NULL, rotation);
        }
        break;
    case 5:
        switch (get_model_node_counter()) {
        case 1:
            post_translate_matrix(&first_translation.x);
            return;
        case 2:
            post_translate_matrix(&second_translation.x);
            return;
        case 3:
            scale_current_matrix(&scale.x);
            break;
        }
        break;
    }
}

void TItemWeaponPartisan::emit_marker_effects() {
    switch (get_item_index()) {
    case 6:
        if (is_mode_two_and_ready() && owner->get_actor_meseta() >= 10000) {
            owner->try_spend_actor_meseta(10000);
            show_meseta_label(owner, &owner->body_center, 0, -10000);
            apply_scale_if_active(3.0f);
            spawn_particle_effect(&owner->body_center, 102);
            spawn_particle_effect(&owner->body_center, 102);
        } else {
            ((TItemWeapon *)this)->update_active_game_effect();
        }
        break;
    default:
        ((TItemWeapon *)this)->update_active_game_effect();
        break;
    }
}

TItemWeaponPartisan::~TItemWeaponPartisan() {}
