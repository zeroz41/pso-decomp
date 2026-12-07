#include "types.h"
#include <ginja/FloatRound.h>
#include <math.h>

f32 trunc_float(f32 value) {
    if (value < 0.0f) {
        return -(f32) floor(-value);
    }
    return (f32) floor((f64) value);
}

