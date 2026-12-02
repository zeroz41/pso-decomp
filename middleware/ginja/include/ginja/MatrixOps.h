#ifndef GINJA_MATRIXOPS_H
#define GINJA_MATRIXOPS_H

#include "types.h"
#include <dolphin/mtx.h>
#include <ginja/gjSystem.h>

#ifdef __cplusplus
extern "C" {
#endif

// The matrix stack's transforms (DebugFont.cpp .. MatrixStack) that the
// other module headers do not declare yet. A NULL matrix is the current one.
void rotate_matrix_x(MtxP matrix, s32 angle);
void rotate_matrix_z(MtxP matrix, s32 angle);
void scale_matrix(MtxP matrix, f32 sx, f32 sy, f32 sz);
// dst += src.
void vec3_add_to(Vec *dst, const Vec *src);

#ifdef __cplusplus
}
#endif

#endif
