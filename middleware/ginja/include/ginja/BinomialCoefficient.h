#ifndef GINJA_BINOMIALCOEFFICIENT_H
#define GINJA_BINOMIALCOEFFICIENT_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

f32 fractional_part(f32 x);
// n choose k.
s32 calc_binomial_coefficient(s32 n, s32 k);

#ifdef __cplusplus
}
#endif

#endif
