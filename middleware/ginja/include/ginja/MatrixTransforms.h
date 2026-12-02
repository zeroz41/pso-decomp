#ifndef GINJA_MATRIXTRANSFORMS_H
#define GINJA_MATRIXTRANSFORMS_H

#include "types.h"
#include <dolphin/mtx.h>

#ifdef __cplusplus
extern "C" {
#endif

// Converts Ninja x/y/z angles (0x10000 = full turn) to a quaternion.
void euler_yxz_to_quaternion(const s32 *ang, f32 *quat);
void euler_zyx_to_quaternion(const s32 *ang, f32 *quat);
// Translates matrix (the current matrix when NULL) by (x, y, z).
void translate_matrix(MtxP matrix, f32 x, f32 y, f32 z);
// *v -= *sub
Vec *subtract_vector(Vec *v, const Vec *sub);

#ifdef __cplusplus
}
#endif

#endif
