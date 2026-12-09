#ifndef PSO_EFFECT_PARTICLE_TPARTICLERADIAL_H
#define PSO_EFFECT_PARTICLE_TPARTICLERADIAL_H
#include "types.h"
#include "pso/effect/particle/TParticle.h"

class TParticleVacuum : public TParticleBehaiv {
public:
    TParticleVacuum(ParticleParam *entry, Vec *position, TObject *parent, u16 particle_flags, u16 target);
    TParticleVacuum(ParticleParam *entry, Vec *position, TObject *parent);
    virtual ~TParticleVacuum();
    virtual void run_task();
    void check_vacuum_particle_retire();
    virtual void render();
};

#endif
