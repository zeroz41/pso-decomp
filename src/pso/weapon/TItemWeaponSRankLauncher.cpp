#include "pso/math/ClampedStep.h"
#include "pso/effect/particle/ParticleFactory.h"
#include "pso/system/NinjaTypes.h"
#include "types.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/boss/derolle/TBoss2DeRolLe.h"
#include <ginja/MatrixTransforms.h>
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponSRankLauncher.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffLandHit.h"

TItemWeaponSRankLauncher::~TItemWeaponSRankLauncher() {}

TItem *TItemWeaponSRankLauncher::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponSRankLauncher(tl_05, item);
    }
    return NULL;
}

TItemWeaponSRankLauncher::TItemWeaponSRankLauncher(TObject *parent, u8 *item) : TItemWeaponSRank(parent, item) {
    set_weapon_flags(WEAPON_FLAG_NO_DEFAULT_ATTACK);
    muzzle_offset = 0.0f;
}

void TItemWeaponSRankLauncher::update_attack() {
    ::approach_value(&muzzle_offset, -1.0f, 0.0f);
}

void TItemWeaponSRankLauncher::update_idle() {
    ::approach_value(&muzzle_offset, 0.5f, 4.0f);
}

void TItemWeaponSRankLauncher::emit_marker_effects() {
    Vec position;

    get_gun_point(&position);
    spawn_particle_effect(&position, 9);
    spawn_light_task();
    fire_shot_at_target(&position, 0, 0);
}

void TItemWeaponSRankLauncher::init_weapon_effect_descriptor(WeaponEffectDescriptor *desc) {
    NJS_ARGB color;
    desc->flags |= ATTACK_COL_FLAG_WEAPON_HIT | ATTACK_COL_FLAG_DAMAGE_FALLOFF | ATTACK_COL_FLAG_NO_DIRECT_HIT |
                   ATTACK_COL_FLAG_REFRACTION_PARTICLE | ATTACK_COL_FLAG_EXTRA_NODE_TRANSFORM | ATTACK_COL_FLAG_ROLL;
    // CodeWarrior: the original passes get_weapon_color's temporary straight to copy_argb.
#ifdef __MWERKS__
    get_weapon_color__11TItemWeaponFv(&color, this);
#else
    color = get_weapon_color();
#endif
    copy_argb(&desc->color, &color);
    desc->model = second_model;
    desc->hits = 4;
    desc->scale = 2.0f;
    desc->wall_effect = spawn_wall_hit_particles;
}

void TItemWeaponSRankLauncher::transform_model_node() {
    if (get_model_node_counter() == 1) {
        translate_matrix(0, 0.0f, muzzle_offset, 0.0f);
    }
}
