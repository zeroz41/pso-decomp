#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWeaponYasminkov3000R.h"
#include "pso/item/TItem.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"
#include "pso/weapon/TItemWeaponInfernoBazooka.h"
#include "AngleUnits.h"

TItem *TItemWeaponYasminkov3000R::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponYasminkov3000R(tl_05, item);
    }
    return NULL;
}

TItemWeaponYasminkov3000R::TItemWeaponYasminkov3000R(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    shot_callback = NULL;
    impact_callback = spawn_weapon_impact_effect;
    shot_speed = 20.0f;
    slide.x = slide.y = slide.z = 0.0f;
    slide_state = WEAPON_OPEN_STATE_CLOSED;
}

TItemWeaponYasminkov3000R::~TItemWeaponYasminkov3000R() {}

void TItemWeaponYasminkov3000R::update_weapon() {
    switch (slide_state) {
    case WEAPON_OPEN_STATE_CLOSING:
        if (0.0f < slide.z) {
            slide.z -= 0.5f;
            if (slide.z <= 0.0f) {
                slide.z = 0.0f;
                slide_state = WEAPON_OPEN_STATE_CLOSED;
            }
        }
        break;
    case WEAPON_OPEN_STATE_OPENING:
        if (slide.z < 1.4f) {
            slide.z += 0.5f;
            if (1.4f <= slide.z) {
                slide.z = 1.4f;
                slide_state = WEAPON_OPEN_STATE_OPEN;
            }
        }
        break;
    case WEAPON_OPEN_STATE_OPEN:
        slide_state = WEAPON_OPEN_STATE_CLOSING;
        break;
    }
}

void TItemWeaponYasminkov3000R::emit_marker_effects() {
    Vec dir;
    s32 angle[3];
    Vec muzzle;
    s32 a;

    slide_state = WEAPON_OPEN_STATE_OPENING;
    a = owner->rotation.y - ANGLE_DEGREES(90);
    dir.x = sin_table_lookup(a);
    dir.y = 1.0f;
    dir.z = cos_table_lookup(a);
    angle[0] = ANGLE_DEGREES(90);
    angle[1] = owner->rotation.y;
    angle[2] = 0;
    launch_weapon_casing(tl_05, this, 3, &dir, angle);
    get_joint_position(2, &muzzle);
    spawn_particle_effect(&muzzle, 9);
}

void TItemWeaponYasminkov3000R::transform_model_node() {
    if (get_model_node_counter() == 1) {
        post_translate_matrix(&slide.x);
    }
}
