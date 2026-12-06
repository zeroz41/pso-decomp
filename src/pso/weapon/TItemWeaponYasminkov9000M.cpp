#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWeaponYasminkov9000M.h"
#include "pso/item/TItem.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"
#include "pso/weapon/TItemWeaponInfernoBazooka.h"
#include "AngleUnits.h"

TItem *TItemWeaponYasminkov9000M::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponYasminkov9000M(tl_05, item);
    }
    return NULL;
}

TItemWeaponYasminkov9000M::TItemWeaponYasminkov9000M(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    shot_callback = NULL;
    impact_callback = spawn_weapon_impact_effect;
    shot_speed = 20.0f;
    set_weapon_flags(WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    slide_state = WEAPON_OPEN_STATE_CLOSED;
    slide.x = slide.y = slide.z = 0.0f;
}

TItemWeaponYasminkov9000M::~TItemWeaponYasminkov9000M() {}

void TItemWeaponYasminkov9000M::yasminkov_9000m_eject_casing(Vec *pos, s32 angle_offset) {
    Vec dir;
    s32 angle[3];
    s32 a;

    if (owner != NULL) {
        a = owner->rotation.y - angle_offset;
        dir.x = sin_table_lookup(a);
        dir.y = 1.0f;
        dir.z = cos_table_lookup(a);
        angle[0] = ANGLE_DEGREES(90);
        angle[1] = owner->rotation.y;
        angle[2] = 0;
        spawn_weapon_casing(tl_05, this, pos, &dir, angle);
    }
}

void TItemWeaponYasminkov9000M::emit_marker_effects() {
    slide_state = WEAPON_OPEN_STATE_OPENING;
    if (launch_shot(&muzzles[0], 0, 0, 1) != 0) {
        launch_shot(&muzzles[1], 0, 0, 0);
    } else {
        launch_shot(&muzzles[1], 0, 0, 1);
    }
    spawn_particle_effect((const Vec *)&muzzles[0], 9);
    spawn_particle_effect((const Vec *)&muzzles[1], 9);
}

void TItemWeaponYasminkov9000M::update_weapon() {
    switch (slide_state) {
    case WEAPON_OPEN_STATE_CLOSING:
        slide.y -= 0.29999998f;
        if (slide.y <= 0.0f) {
            slide.y = 0.0f;
            slide_state = WEAPON_OPEN_STATE_CLOSED;
        }
        break;
    case WEAPON_OPEN_STATE_OPENING:
        slide.y += 0.29999998f;
        if (0.9f <= slide.y) {
            slide.y = 0.9f;
            slide_state = WEAPON_OPEN_STATE_OPEN;
        }
        break;
    case WEAPON_OPEN_STATE_OPEN:
        slide_state = WEAPON_OPEN_STATE_CLOSING;
        yasminkov_9000m_eject_casing(&ejectors[0], ANGLE_DEGREES(90));
        yasminkov_9000m_eject_casing(&ejectors[1], -ANGLE_DEGREES(90));
        break;
    }
}

void TItemWeaponYasminkov9000M::transform_model_node() {
    if (get_model_node_counter() == 2) {
        post_translate_matrix(&slide.x);
    }
}

void TItemWeaponYasminkov9000M::draw_held_model() {
    draw_weapon_model();
    get_joint_position(3, &muzzles[0]);
    get_joint_position(1, &ejectors[0]);
    draw_weapon_at_joint(35);
    get_joint_position(3, &muzzles[1]);
    get_joint_position(1, &ejectors[1]);
}
