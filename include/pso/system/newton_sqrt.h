#ifndef PSO_SYSTEM_NEWTON_SQRT_H
#define PSO_SYSTEM_NEWTON_SQRT_H

#include "types.h"
#include <math.h>

// TObjAction.cpp, the first file to use them, holds the game's copies.
inline f64 fabs_double(f64 x) {
    return __fabs(x);
}

inline f32 newton_sqrtf(f32 x) {
    volatile f32 y;
    if (x > 0.0f) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * __fnmsub((f64)x, guess * guess, 3.0);
        guess = 0.5 * guess * __fnmsub((f64)x, guess * guess, 3.0);
        guess = 0.5 * guess * __fnmsub((f64)x, guess * guess, 3.0);
        y = (f32)((f64)x * guess);
        return y;
    }
    return x;
}

#endif
