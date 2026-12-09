#ifndef PSO_EFFECT_PARTICLE_PARTICLEFACTORY_H
#define PSO_EFFECT_PARTICLE_PARTICLEFACTORY_H

#include "types.h"

struct Vec;
class TParticleCtrl;

// Bits of TParticleCtrl::emit_flags that also go into its particles' TParticleBehaiv::flags. Only the bits
// named so far; the others are described at TParticleCtrl::emit_flags.
enum particle_flag {
    // The emitter emits at any distance: without it TParticleCtrl::run_task emits nothing while the
    // camera (in split screen: every player) is far away.
    PARTICLE_FLAG_ANY_DISTANCE = 0x40,
    // The particles are drawn as refraction quads (TParticleBehaiv::enable_refraction,
    // draw_particle_refraction_quad) and request indirect effect 0x1F.
    PARTICLE_FLAG_REFRACTION = 0x2000,
};

TParticleCtrl *spawn_particle_effect_with_flags(const Vec *position, s32 id, u16 flags);
TParticleCtrl *spawn_particle_effect(const Vec *position, s32 id);

#endif
