#ifndef PSO_EFFECT_PARTICLE_PARTICLEBALLISTIC_H
#define PSO_EFFECT_PARTICLE_PARTICLEBALLISTIC_H

#include "types.h"

class TObject;
class TParticleBehaiv;
struct Angle3;
struct ParticleParam;
struct Vec;

// A child particle of an emitter that flies off along its direction.
TParticleBehaiv *create_ballistic_particle(ParticleParam *entry, Vec *position, Angle3 *direction, TObject *parent,
                                           u16 flags, u16 target_id);

TParticleBehaiv *create_random_spread(ParticleParam *param, Vec *pos, TObject *parent);

#endif
