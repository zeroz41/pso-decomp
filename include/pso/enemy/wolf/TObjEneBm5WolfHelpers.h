#ifndef PSO_ENEMY_WOLF_TOBJENEBM5WOLFHELPERS_H
#define PSO_ENEMY_WOLF_TOBJENEBM5WOLFHELPERS_H

#ifndef TOBJENEBM5WOLF_CPP
#error "TObjEneBm5WolfHelpers.h holds definitions of TObjEneBm5Wolf.cpp; include it only there"
#endif

// Inline helpers of the wolf code, included only by TObjEneBm5Wolf.cpp, with its other headers: header inlines go
// after __sinit wherever they are defined. The Gibon code calls the wolf's copy of actor_rand_int through the
// declaration in TObjEneBm5Wolf.h.

#include "pso/enemy/wolf/TObjEneBm5Wolf.h"

SHARED_INLINE s32 actor_rand_int(TObjChara *actor, s32 range) {
    return (s32) ((f32) range * actor->random_ratio());
}

#endif
