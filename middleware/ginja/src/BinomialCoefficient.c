#include "types.h"
#include <ginja/BinomialCoefficient.h>

// Where fractional_part leaves the whole part it drops.
f32 fractional_part_whole;

s32 calc_binomial_coefficient(s32 n, s32 k) {
    s32 d = 1;
    s32 r = 1;
    s32 i;
    for (i = k; i != 0; i--) {
        d *= i;
        r *= n - i + 1;
    }
    return r / d;
}

// MSL math.h's inline __fpclassifyf and modff, under names of their own so as not to replace the C library's.
inline int classify_float(float __value) {
    switch (*(int *)&__value & 0x7f800000) {
    case 0x7f800000:
        if ((*(int *)&__value & 0x7fffff) != 0) {
            return 1;
        }
        return 2;
    case 0:
        if ((*(int *)&__value & 0x7fffff) != 0) {
            return 5;
        }
        return 3;
    }
    return 4;
}
inline float split_float(float x, float *iptr) {
    float frac;
    long i;
    switch (classify_float(x)) {
    case 1:
    case 3:
        *iptr = x;
        return x;
    case 2:
        *iptr = x;
        return 0.0f;
    case 5:
        *iptr = 0.0f;
        return x;
    }
    i = (long) x;
    frac = x - (float) i;
    if (*(int *)&frac == 0 || (*(int *)&x & 0x7f800000) >= 0x4b800000) {
        *iptr = x;
        return 0.0f;
    }
    *iptr = (float) i;
    return frac;
}
f32 fractional_part(f32 x) {
    return split_float(x, &fractional_part_whole);
}
