#ifndef PSO_EFFECT_PARTICLE_PARTICLERADIAL_H
#define PSO_EFFECT_PARTICLE_PARTICLERADIAL_H

#include "types.h"

class TObject;
class TParticleBehaiv;
struct ParticleParam;
struct Vec;

// A child particle of an emitter that starts at a random offset and is drawn back to its spawn point.
TParticleBehaiv *create_vacuum_particle(ParticleParam *entry, Vec *position, TObject *parent, u16 flags, u16 target_id);
TParticleBehaiv *create_random_particle(ParticleParam *param, Vec *pos, TObject *parent);
void destroy_keyboard_objects(TObject *fade);

#endif
