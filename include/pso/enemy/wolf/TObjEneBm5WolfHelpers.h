#ifndef PSO_ENEMY_WOLF_TOBJENEBM5WOLFHELPERS_H
#define PSO_ENEMY_WOLF_TOBJENEBM5WOLFHELPERS_H

#ifndef TOBJENEBM5WOLF_CPP
#error "TObjEneBm5WolfHelpers.h holds definitions of TObjEneBm5Wolf.cpp; include it only there"
#endif

// Inline helpers of the wolf code, included only by TObjEneBm5Wolf.cpp, with its other headers: header inlines go
// after __sinit wherever they are defined. The Gibon code calls the wolf's copy of TObjAction::actor_rand_int through
// its declaration in TObjAction.h.

#include "pso/enemy/wolf/TObjEneBm5Wolf.h"

SHARED_INLINE s32 TObjAction::actor_rand_int(s32 range) {
    return (s32)((f32)range * random_ratio());
}

#endif
