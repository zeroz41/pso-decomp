#ifndef PSO_SYSTEM_SUBTRACTIVERNGINLINE_H
#define PSO_SYSTEM_SUBTRACTIVERNGINLINE_H

#include "pso/system/SubtractiveRng.h"

// A header inline for TObjAction.cpp, which holds the game's copy, and TBoss5Gryphon.cpp; the other files call it.
SHARED_INLINE f32 SubtractiveRng::next_ratio() {
    const u32 sample = static_cast<u32>(next());
    return (f32)(sample >> 16) / 65536.0f;
}

#endif
