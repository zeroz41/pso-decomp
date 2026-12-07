#ifndef GINJA_MATRIXVECTOR_H
#define GINJA_MATRIXVECTOR_H

#include "types.h"
#include <dolphin/mtx.h>

#ifdef __cplusplus
extern "C" {
#endif

void rotate_matrix_about_axis(MtxP matrix, const Vec *axis, s32 angle);
void rotate_vector_by_matrix(MtxP matrix, const Vec *src, Vec *dst);
// matrix NULL: the current matrix.
void scale_matrix_vec3(MtxP matrix, const Vec *scale);
void set_matrix_identity(MtxP matrix);
void translate_matrix_vec3(MtxP matrix, const Vec *offset);
f32 vec_squared_length(const Vec *v);
// |v| (hand-written assembly, estimate precision).
f32 vector_length(const Vec *v);
// Sets m to the identity (hand-written assembly).
void matrix_identity(MtxP m);

#ifdef __cplusplus
}
#endif

#endif
