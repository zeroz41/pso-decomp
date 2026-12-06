#include "pso/boss/goldragon/TBoss8DragonEffBullet.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include <ginja/MatrixTransforms.h>
#include "pso/object/TObjControl.h"
#include "pso/object/base/AttackKind.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/vector.h"
#include "pso/effect/particle/TParticleCtrl.h"

extern "C" {
extern const DragonBulletParticles dragon_bullet_particles_mode1 = { 0x224, 0x226, 0x229 };
extern const DragonBulletParticles dragon_bullet_particles_mode2 = { 0x21A, 0x218, 0x229 };
extern const DragonBulletParticles dragon_bullet_particles_mode3 = { 0x20A, 0x206, 0x209 };
}
const char TBoss8DragonEffBullet::class_name_string[] = "TBoss8DragonEffBullet";
const char *TBoss8DragonEffBullet::name = TBoss8DragonEffBullet::class_name_string;

#pragma push
#pragma pool_data off

TBoss8DragonEffBullet::TBoss8DragonEffBullet(TObject *parent, const Vec *source, const Vec *target, s32 bullet_mode,
                                             u16 entity_id)
    : TObject(parent) {
    m_name = TBoss8DragonEffBullet::name;
    VecCopy(&position, source);
    VecCopy(&direction, target);
    subtract_vector(&direction, &position);
    target_distance = normalize_vector_safe(&direction);
    traveled_distance = 0.0f;
    lifetime = 0;
    state = GOL_DRAGON_BULLET_STATE_FLIGHT;
    mode = bullet_mode;
    owner_id = entity_id;
    trail = NULL;
    secondary_emitter = NULL;
    play_sound_effect(0x4003B20B, &position, 0, 0);
    switch (mode) {
    case ATTACK_KIND_FIRE:
        particles = &dragon_bullet_particles_mode1;
        break;
    case ATTACK_KIND_ICE:
        particles = &dragon_bullet_particles_mode2;
        break;
    case ATTACK_KIND_THUNDER:
        particles = &dragon_bullet_particles_mode3;
        break;
    }
}

#pragma pop

TBoss8DragonEffBullet::~TBoss8DragonEffBullet() {
    if (secondary_emitter != NULL) {
        secondary_emitter->queue_destruction();
        secondary_emitter = NULL;
    }
    if (trail != NULL) {
        trail->queue_destruction();
        trail = NULL;
    }
}

void TBoss8DragonEffBullet::run_task() {
    switch (state) {
    case GOL_DRAGON_BULLET_STATE_FLIGHT: {
        f32 step = 25.0f;
        traveled_distance += step;
        f32 current_distance = traveled_distance;
        f32 target = target_distance;
        if (current_distance > target) {
            lifetime = 0;
            step = target - (current_distance - step);
            state = GOL_DRAGON_BULLET_STATE_IMPACT;
        }
        position.x = __fmadds(direction.x, step, position.x);
        position.y = __fmadds(direction.y, step, position.y);
        position.z = __fmadds(direction.z, step, position.z);
        if (trail == NULL) {
            trail =
                spawn_continuous_particle_effect_with_flags(&position, particles->trail, PARTICLE_FLAG_ANY_DISTANCE);
        }
        if (mode == ATTACK_KIND_THUNDER && secondary_emitter == NULL) {
            secondary_emitter = spawn_continuous_particle_effect_with_flags(&position, 516, PARTICLE_FLAG_ANY_DISTANCE);
        }
        if (trail != NULL) {
            trail->set_position(&position);
        }
        if (secondary_emitter != NULL) {
            secondary_emitter->set_position(&position);
        }
        return;
    }
    case GOL_DRAGON_BULLET_STATE_IMPACT:
        lifetime++;
        if (lifetime == 1) {
            spawn_particle_effect_with_flags(&position, particles->impact, PARTICLE_FLAG_ANY_DISTANCE);
            if (secondary_emitter != NULL) {
                secondary_emitter->queue_destruction();
                secondary_emitter = NULL;
            }
            if (trail != NULL) {
                trail->queue_destruction();
                trail = NULL;
            }
            play_sound_effect(0x4003AD0C, &position, 0, 0);
            ((TBoss8Dragon *)get_enemy_entity(owner_id))->apply_fireball_impact_damage(&position, mode);
        }
        if (lifetime <= 2) {
            spawn_particle_effect_with_flags(&position, particles->burst, PARTICLE_FLAG_ANY_DISTANCE);
            return;
        }
        state = GOL_DRAGON_BULLET_STATE_DELAYED_DESTRUCTION;
        return;
    case GOL_DRAGON_BULLET_STATE_DELAYED_DESTRUCTION:
        lifetime++;
        if (lifetime > 100) {
            queue_destruction();
        }
        break;
    }
}

void TBoss8DragonEffBullet::render() {}
