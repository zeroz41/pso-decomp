#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWeaponYasminkov2000H.h"
#include "pso/item/TItem.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include <ginja/AngleLookup.h>
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"
#include "pso/weapon/TItemWeaponInfernoBazooka.h"
#include "AngleUnits.h"

TItem *TItemWeaponYasminkov2000H::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponYasminkov2000H(tl_05, item);
    }
    return NULL;
}

TItemWeaponYasminkov2000H::TItemWeaponYasminkov2000H(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    shot_callback = NULL;
    impact_callback = spawn_weapon_impact_effect;
    shot_speed = 20.0f;
    shown = 0;
    scale.x = scale.y = scale.z = 1e-05f;
    slide_state = WEAPON_OPEN_STATE_CLOSED;
    slide.x = slide.y = slide.z = 0.0f;
}

TItemWeaponYasminkov2000H::~TItemWeaponYasminkov2000H() {}

void TItemWeaponYasminkov2000H::emit_marker_effects() {
    Vec muzzle;

    slide_state = WEAPON_OPEN_STATE_OPENING;
    get_gun_point(&muzzle);
    spawn_particle_effect(&muzzle, 9);
}

void TItemWeaponYasminkov2000H::update_weapon() {
    Vec dir;
    s32 angle[3];
    s32 a;

    switch (slide_state) {
    case WEAPON_OPEN_STATE_CLOSING:
        slide.y -= 0.46666667f;
        if (slide.y <= 0.0f) {
            slide.y = 0.0f;
            slide_state = WEAPON_OPEN_STATE_CLOSED;
        }
        break;
    case WEAPON_OPEN_STATE_OPENING:
        slide.y += 0.46666667f;
        if (1.4f <= slide.y) {
            slide.y = 1.4f;
            slide_state = WEAPON_OPEN_STATE_OPEN;
        }
        break;
    case WEAPON_OPEN_STATE_OPEN:
        slide_state = WEAPON_OPEN_STATE_CLOSING;
        a = owner->rotation.y - ANGLE_DEGREES(90);
        dir.x = sin_table_lookup(a);
        dir.y = 1.0f;
        dir.z = cos_table_lookup(a);
        angle[0] = ANGLE_DEGREES(90);
        angle[1] = owner->rotation.y;
        angle[2] = 0;
        launch_weapon_casing(tl_05, this, 3, &dir, angle);
        break;
    }
}

void TItemWeaponYasminkov2000H::update_attack() {
    if (shown == 0) {
        shown = !shown;
        scale.x = scale.y = scale.z = 1.0f;
    }
}

void TItemWeaponYasminkov2000H::update_idle() {
    if (shown == 1) {
        shown = !shown;
        scale.x = scale.y = scale.z = 1e-05f;
    }
}

void TItemWeaponYasminkov2000H::transform_model_node() {
    switch (get_model_node_counter()) {
    case 1:
        post_translate_matrix(&slide.x);
        return;
    case 2:
        scale_current_matrix(&scale.x);
        return;
    }
}
