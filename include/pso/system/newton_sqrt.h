#ifndef PSO_SYSTEM_NEWTON_SQRT_H
#define PSO_SYSTEM_NEWTON_SQRT_H

#include "types.h"
#include <math.h>
#include "pso/object/base/TObjActionData.h"

// Defined inline for TObjAction.cpp, which holds the game's copies; the other files call them.
SHARED_INLINE f64 fabs_double(f64 x) {
    return __fabs(x);
}

SHARED_INLINE f32 newton_sqrtf(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = newton_sqrt_half * guess * __fnmsub((f64)x, guess * guess, newton_sqrt_three);
        guess = newton_sqrt_half * guess * __fnmsub((f64)x, guess * guess, newton_sqrt_three);
        guess = newton_sqrt_half * guess * __fnmsub((f64)x, guess * guess, newton_sqrt_three);
        y = (f32)((f64)x * guess);
        return y;
    }
    return x;
}

#endif
