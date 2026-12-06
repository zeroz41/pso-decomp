#include "pso/boss/dragon/TBoss1DragonEffBullet.h"
#include "pso/boss/dragon/TBoss1Dragon.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include <ginja/MatrixTransforms.h>
#include "pso/system/SoundEffect.h"
#include "pso/system/vector.h"

extern "C" {
extern const s32 dragon_fireball_particle_ids_v1[] = { 0x224, 0x226, 0x229 };
extern const s32 dragon_fireball_particle_ids_v2[] = { 0x20A, 0x208, 0xC9 };
}
const char TBoss1DragonEffBullet::class_name_string[] = "TBoss1DragonEffBullet";
const char *TBoss1DragonEffBullet::name = TBoss1DragonEffBullet::class_name_string;
extern "C" {
const s32 *dragon_fireball_particle_ids;
}

void TBoss1Dragon::select_fireball_particle_table() {
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        dragon_fireball_particle_ids = dragon_fireball_particle_ids_v1;
        return;
    case 1:
        dragon_fireball_particle_ids = dragon_fireball_particle_ids_v2;
        return;
    }
}

TBoss1DragonEffBullet::TBoss1DragonEffBullet(TObject *parent, const Vec *start, const Vec *target) : TObject(parent) {
    m_name = TBoss1DragonEffBullet::name;
    VecCopy(&position, start);
    VecCopy(&direction, target);
    subtract_vector(&direction, &position);
    target_distance = normalize_vector_safe(&direction);
    traveled_distance = 0.0f;
    lifetime = 0;
    state = DRAGON_BULLET_STATE_FLIGHT;
    trail = NULL;
    secondary_emitter = NULL;
    play_sound_effect(0x4003B20B, &position, 0, 0);
}

TBoss1DragonEffBullet::~TBoss1DragonEffBullet() {
    if (secondary_emitter != NULL) {
        secondary_emitter->queue_destruction();
        secondary_emitter = NULL;
    }
    if (trail != NULL) {
        trail->queue_destruction();
        trail = NULL;
    }
}

void TBoss1DragonEffBullet::run_task() {
    switch (state) {
    case DRAGON_BULLET_STATE_FLIGHT: {
        f32 step = 25.0f;
        traveled_distance += step;
        f32 distance = traveled_distance;
        f32 target = target_distance;
        if (distance > target) {
            lifetime = 0;
            step = target - (distance - step);
            state = DRAGON_BULLET_STATE_IMPACT;
        }
        position.x = __fmadds(direction.x, step, position.x);
        position.y = __fmadds(direction.y, step, position.y);
        position.z = __fmadds(direction.z, step, position.z);
        if (trail == NULL) {
            trail = spawn_continuous_particle_effect_with_flags(&position, dragon_fireball_particle_ids[0],
                                                                PARTICLE_FLAG_ANY_DISTANCE);
        }
        if (trail != NULL) {
            trail->set_position(&position);
        }
        if (secondary_emitter != NULL) {
            secondary_emitter->set_position(&position);
        }
        return;
    }
    case DRAGON_BULLET_STATE_IMPACT:
        lifetime += 1;
        if (lifetime == 1) {
            spawn_particle_effect_with_flags(&position, dragon_fireball_particle_ids[1], PARTICLE_FLAG_ANY_DISTANCE);
            if (secondary_emitter != NULL) {
                secondary_emitter->queue_destruction();
                secondary_emitter = NULL;
            }
            if (trail != NULL) {
                trail->queue_destruction();
                trail = NULL;
            }
            play_sound_effect(0x4003AD0C, &position, 0, 0);
            TBoss1Dragon::get_instance()->apply_fireball_impact_damage(&position);
        }
        if (lifetime <= 2) {
            spawn_particle_effect_with_flags(&position, dragon_fireball_particle_ids[2], PARTICLE_FLAG_ANY_DISTANCE);
            return;
        }
        state = DRAGON_BULLET_STATE_DELAYED_DESTRUCTION;
        return;
    case DRAGON_BULLET_STATE_DELAYED_DESTRUCTION:
        lifetime += 1;
        if (lifetime > 100) {
            queue_destruction();
        }
        break;
    }
}

void TBoss1DragonEffBullet::render() {}
