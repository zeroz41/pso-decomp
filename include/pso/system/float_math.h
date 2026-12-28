#ifndef PSO_SYSTEM_FLOAT_MATH_H
#define PSO_SYSTEM_FLOAT_MATH_H

#include "types.h"
#include <math.h>

f64 fabs_double(f64 x);
f32 newton_sqrtf(f32 x);

inline f32 fabs_float(f32 x) {
    return (f32)fabs_double((f64)x);
}

inline f32 atan2_float(f32 y, f32 x) {
    return (f32)atan2((f64)y, (f64)x);
}

#endif
