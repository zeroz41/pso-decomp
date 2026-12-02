#ifndef GINJA_MATRIXREFLECT_H
#define GINJA_MATRIXREFLECT_H

#include "types.h"
#include <dolphin/mtx.h>

#ifdef __cplusplus
extern "C" {
#endif

// A plane through point, facing along normal.
typedef struct ReflectionPlane {
    Vec point;
    Vec normal;
} ReflectionPlane;

// Mirrors matrix (the current matrix when NULL) in plane.
void reflect_matrix_in_plane(MtxP matrix, const ReflectionPlane *plane);
// Rotates `matrix` (the current matrix when NULL) about y.
void rotate_matrix_y(MtxP matrix, s32 angle);

#ifdef __cplusplus
}
#endif

#endif
