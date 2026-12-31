#include "types.h"
#include "pso/system/vector.h"
#include <ginja/MatrixTransforms.h>
#include "pso/camera/TCameraCtrl.h"
#include "pso/enemy/mericarol/TObjEneBm9Mericarol_EffCurse3.h"
#include "pso/boss/derolle/TObjBoss2Tunnel.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/base/TObjAction.h"

const char *TObjEneBm9Mericarol_EffCurse3::class_name = "TObjEneBm9Mericarol_EffCurse3";

TObjEneBm9Mericarol_EffCurse3::TObjEneBm9Mericarol_EffCurse3(TObject *parent, TObjBase *victim) : TObject(parent) {
    m_name = class_name;
    age = 0;
    target = victim;
    if (is_alive(target)) {
        effect = spawn_continuous_particle_effect_with_flags(&target->position, 525, PARTICLE_FLAG_ANY_DISTANCE);
    }
}

TObjEneBm9Mericarol_EffCurse3::~TObjEneBm9Mericarol_EffCurse3() {
    if (effect != NULL) {
        effect->queue_destruction();
        effect = NULL;
    }
}

void TObjEneBm9Mericarol_EffCurse3::run_task() {
    Vec a;
    Vec b;
    age++;
    if (age > 10) {
        queue_destruction();
        return;
    }
    if (is_alive(target)) {
        VecCopy(&a, &target->position);
        a.y += 14.0f;
        VecCopy(&b, (const Vec *)&camera_ctrl_instance->pos.x);
        subtract_vector(&b, &a);
        normalize_vector_safe(&b);
        a.x = __fmadds(20.0f, b.x, a.x);
        a.y = __fmadds(20.0f, b.y, a.y);
        a.z = __fmadds(20.0f, b.z, a.z);
        effect->set_position(&a);
    }
}
