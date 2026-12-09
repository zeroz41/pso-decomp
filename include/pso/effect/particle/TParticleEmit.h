#ifndef PSO_EFFECT_PARTICLE_TPARTICLEEMIT_H
#define PSO_EFFECT_PARTICLE_TPARTICLEEMIT_H
#include "types.h"
#include "pso/effect/particle/TParticleBehaiv.h"

class TParticleEmit : public TParticleBehaiv {
public:
    virtual ~TParticleEmit();
    virtual void run_task();
    TParticleEmit(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent, u16 particle_flags,
                  u16 target);
    TParticleEmit(ParticleParam *entry, Vec *position, TObject *parent);
    void retire_ballistic_particle_if_done();
    void draw_sprite_quad(s32);
    virtual void render();
    Vec velocity; // 0xC4, step after rotation
};

// A child particle of an emitter that flies off along its direction.
TParticleBehaiv *create_ballistic_particle(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent,
                                           u16 flags, u16 target_id);

TParticleBehaiv *create_random_spread(ParticleParam *param, Vec *pos, TObject *parent);

#endif
