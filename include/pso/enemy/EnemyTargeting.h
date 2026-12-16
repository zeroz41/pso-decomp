#ifndef PSO_ENEMY_ENEMYTARGETING_H
#define PSO_ENEMY_ENEMYTARGETING_H

#include "types.h"

class TObjBase;
class TObjAction;
struct Vec;

// Squared distance between actor positions in the x/z plane. A null target
// returns the out-of-range sentinel without writing the optional offset.
f32 calc_xz_distance_sq(const TObjBase *actor, const TObjBase *target, Vec *offset);

#endif
