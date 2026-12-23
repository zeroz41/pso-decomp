#include "pso/effect/item/TItemEffHeaven.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/vector.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/object/base/AttackKind.h"

const char *TItemEffHeaven::class_name = "TItemEffHeaven";

void spawn_heaven_effect(TObject *parent, TObjPlayer *attacker, u16 target_id, s32 body_index) {
    if (parent == NULL) {
        return;
    }
    if (target_id == NO_ENTITY_ID) {
        return;
    }
    if (attacker == NULL) {
        return;
    }
    new TItemEffHeaven(parent, attacker, target_id, body_index);
}

TItemEffHeaven::TItemEffHeaven(TObject *parent, TObjPlayer *attacker, u16 target_id, s32 body_index) : TObject(parent) {
    s32 i;
    m_name = class_name;
    this->target_id = target_id;
    target = NULL;
    this->attacker = attacker;
    this->body_index = body_index;
    position.x = position.y = position.z = 0.0f;
    frame = 0;
    for (i = 0; i < ARRAY_COUNT(emitters); i++) {
        emitters[i] = NULL;
    }
    disallow_rendering();
}

TItemEffHeaven::~TItemEffHeaven() {
    for (int i = 0; i != ARRAY_COUNT(emitters); i++) {
        TParticleCtrl::release(emitters[i]);
    }
}

void TItemEffHeaven::run_task() {
    s32 i;
    s32 j;

    if (target == NULL) {
        target = resolve_hittable_target(target_id, body_index);
        if (target != NULL) {
            VecCopy(&position, &target->bodies[body_index].center);
        }
    }
    if (frame == 0) {
        emitters[0] = spawn_continuous_particle_effect_with_flags(&position, 315, PARTICLE_FLAG_ANY_DISTANCE);
    }
    if (frame == 15) {
        play_sound_effect(0x4002A408, &position, 0, 0);
        emitters[1] = spawn_continuous_particle_effect_with_flags(&position, 308, PARTICLE_FLAG_ANY_DISTANCE);
        rise_speed = 200.0f;
    }
    if (frame >= 15 && frame < 25) {
        rise_speed -= 20.0f;
        position.y += rise_speed;
    }
    if (frame == 25) {
        for (i = 0; i != 2; i++) {
            TParticleCtrl::release(emitters[i]);
            emitters[i] = NULL;
        }
        if (attacker != NULL && target != NULL) {
            DirectAttackPayload payload;
            payload.kind = ATTACK_KIND_LIGHT;
            payload.power = 2000.0f;
            target->receive_direct_attack(attacker, payload, NULL, -1, -1);
        }
    }
    if (frame == 20) {
        emitters[2] = spawn_continuous_particle_effect_with_flags(&position, 313, PARTICLE_FLAG_ANY_DISTANCE);
    }
    if (frame == 40) {
        TParticleCtrl::release(emitters[2]);
        emitters[2] = NULL;
        queue_destruction();
        return;
    }
    for (j = 0; j != ARRAY_COUNT(emitters); j++) {
        if (emitters[j] != NULL) {
            emitters[j]->set_position(&position);
        }
    }
    target = NULL;
    frame++;
}
