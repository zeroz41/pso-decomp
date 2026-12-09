#ifndef PSO_EFFECT_PARTICLE_TPARTICLESPAIRAL_H
#define PSO_EFFECT_PARTICLE_TPARTICLESPAIRAL_H
#include "types.h"
#include "pso/effect/particle/TParticleBehaiv.h"

class TParticleSpairal : public TParticleBehaiv {
public:
    virtual ~TParticleSpairal();
    virtual void run_task();
    TParticleSpairal(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent, u16 particle_flags,
                     u16 target);
    TParticleSpairal(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent);
    void retire_orbit_particle();
    virtual void render();
    f32 orbit_center_x; // 0xC4
    f32 orbit_center_z; // 0xC8
    u8 pad_cc[0x4];
    f32 orbit_radius; // 0xD0
    f32 orbit_height; // 0xD4
    s32 orbit_angle;  // 0xD8
    s32 pulse_angle;  // 0xDC, size pulse phase
};

// A child particle of an emitter that circles its spawn point.
TParticleBehaiv *create_orbit_particle(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent,
                                       u16 flags, u16 target_id);

TParticleBehaiv *alloc_child_particle(ParticleParam *param, Vec *pos, Angle3 *dir, TObject *parent);

#endif
