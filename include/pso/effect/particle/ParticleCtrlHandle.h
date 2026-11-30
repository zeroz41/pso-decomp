#ifndef PSO_EFFECT_PARTICLE_PARTICLECTRLHANDLE_H
#define PSO_EFFECT_PARTICLE_PARTICLECTRLHANDLE_H

#include "types.h"

class TParticleCtrl;

// A timer and the particle emitter it holds; the emitter is dropped once the object at its address is no longer a
// TParticleCtrl.
struct ParticleCtrlHandle {
    s32 timer;
    TParticleCtrl *ctrl;

    // The emitter, or NULL (and cleared) when it is gone.
    TParticleCtrl *validate_ctrl();
    // Queues the emitter's destruction while it is still alive.
    void destroy_particle();
};

#endif
