#ifndef PSO_EFFECT_PARTICLE_TPARTICLEVACUUM_H
#define PSO_EFFECT_PARTICLE_TPARTICLEVACUUM_H
#include "types.h"
#include "pso/effect/particle/TParticleBehaiv.h"

class TParticleVacuum : public TParticleBehaiv {
public:
    TParticleVacuum(ParticleParam *entry, Vec *position, TObject *parent, u16 particle_flags, u16 target);
    TParticleVacuum(ParticleParam *entry, Vec *position, TObject *parent);
    virtual ~TParticleVacuum();
    virtual void run_task();
    void check_vacuum_particle_retire();
    virtual void render();
};

// A child particle of an emitter that starts at a random offset and is drawn back to its spawn point.
TParticleBehaiv *create_vacuum_particle(ParticleParam *entry, Vec *position, TObject *parent, u16 flags, u16 target_id);
TParticleBehaiv *create_random_particle(ParticleParam *param, Vec *pos, TObject *parent);
void destroy_keyboard_objects(TObject *fade);

#endif
