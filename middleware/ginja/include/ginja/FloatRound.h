#ifndef GINJA_FLOATROUND_H
#define GINJA_FLOATROUND_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

// value rounded toward zero.
f32 trunc_float(f32 value);
// value rounded away from zero.
f32 round_away_from_zero(f32 value);

#ifdef __cplusplus
}
#endif

#endif
