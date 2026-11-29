#include "types.h"
#include "pso/effect/particle/ParticleCtrlHandle.h"
#include "pso/effect/particle/TParticleCtrl.h"


TParticleCtrl *ParticleCtrlHandle::validate_ctrl() {
    if (ctrl != NULL && !ctrl->check_value_equals(TParticleCtrl::class_name)) {
        ctrl = NULL;
    }
    return ctrl;
}


void ParticleCtrlHandle::destroy_particle() {
    if (validate_ctrl() != NULL) {
        ctrl->queue_destruction();
    }
}
