#include "types.h"
#include <ginja/FloatRound.h>
#include <ginja/AngleLookup.h>
#include <math.h>

f32 round_away_from_zero(f32 value) {
    if (value < 0.0f) {
        return -(f32) ceil(-value);
    }
    return (f32) ceil((f64) value);
}

asm f32 sin_table_lookup(s32 angle) {
#include "orig_asm/SinCosTable/sin_table_lookup.inc"
}

asm f32 cos_table_lookup(s32 angle) {
#include "orig_asm/SinCosTable/cos_table_lookup.inc"
}
