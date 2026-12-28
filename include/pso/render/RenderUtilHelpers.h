#ifndef PSO_RENDER_RENDERUTILHELPERS_H
#define PSO_RENDER_RENDERUTILHELPERS_H

#include "pso/render/render_util.h"

// MSL float.c; NAN and INFINITY read them as floats.
extern unsigned int __float_nan[];
extern unsigned int __float_huge[];

// The double square root in MSL's inline form (math.h's sqrt beside sqrtf); render_util.cpp, its one user,
// holds the game's copy.
inline f64 sqrt_double(f64 x) {
    if (x > 0.0) {
        f64 guess = __frsqrte(x);
        guess = 0.5 * guess * __fnmsub(x, guess * guess, 3.0);
        guess = 0.5 * guess * __fnmsub(x, guess * guess, 3.0);
        guess = 0.5 * guess * __fnmsub(x, guess * guess, 3.0);
        guess = 0.5 * guess * __fnmsub(x, guess * guess, 3.0);
        return x * guess;
    }
    if (0.0 == x) {
        return 0.0;
    }
    if (x) {
        return *(f32 *)__float_nan;
    }
    return *(f32 *)__float_huge;
}

#endif
