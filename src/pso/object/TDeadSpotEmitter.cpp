

#include "pso/system/task/TObject.h"
#include "types.h"
#include "pso/object/TRadPtcl.h"
#include "pso/object/TDeadPtcl.h"
#include "pso/system/vector.h"
#include <ginja/MatrixOps.h>
#include <ginja/AngleLookup.h>
#include "pso/boss/derolle/RandomAngle.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/system/GameUtil.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/object/base/TObjAction.h"

TRadPtcl::TRadPtcl(TObject *parent, Vec *position, TParticleCtrl *emitter, f32 radius) : TObject(parent) {
    VecCopy(&this->position, position);
    this->radius = radius;
    timer = 0;
    interval = 2;
    this->emitter = emitter;
}

TRadPtcl::~TRadPtcl() {}

void TRadPtcl::place_emitter() {
    Vec stack;
    f32 x;
    s32 angle = random_angle();
    x = radius * sin_table_lookup((int)(angle & 0xFFFFFFFFu));
    stack.y = 0.0f;
    stack.x = x;
    stack.z = radius * cos_table_lookup(angle);
    vec3_add_to(&stack, &position);
    emitter->set_position(&stack);
}

void TRadPtcl::run_task() {
    if (emitter == NULL || !emitter->all_parents_unqueued_for_destruction()) {
        queue_destruction();
        return;
    }
    timer++;
    if (timer >= interval) {
        timer = 0;
        place_emitter();
    }
}

TDeadPtcl::TDeadPtcl(TObject *parent, Vec *position, TParticleCtrl *emitter, f32 radius)
    : TRadPtcl(parent, position, emitter, radius) {
    interval = 8;
}

TDeadPtcl::~TDeadPtcl() {}

void TDeadPtcl::place_emitter() {
    Vec stack;
    f32 x;
    s32 angle = random_angle();
    x = radius * sin_table_lookup(angle);
    stack.y = 0.0f;
    stack.x = x;
    stack.z = radius * cos_table_lookup(angle);
    vec3_add_to(&stack, &position);
    adjust_to_ground(&stack, &stack);
    emitter->set_position(&stack);
}
