#ifndef PSO_SYSTEM_VECTOR_H
#define PSO_SYSTEM_VECTOR_H

#include "types.h"
#include <dolphin/mtx.h>
#include "pso/system/NinjaTypes.h"

Vec *VecCopy(Vec *dst, const Vec *src);
Vec *copy_position(Vec *dst, const Vec *src);
// Copies three words: a Vec, or an x/y/z angle triple. src is not const: each word is loaded and stored before
// the next is loaded, so callers copying a constant table const_cast it to the table's own type.
void copy_xyz(void *dst, const void *src);

f32 normalize_vector_safe(Vec *vector);
f32 normalize_vector_xz(Vec *vector);
// Rotate v about the y axis by angle, then add origin.
void rotate_y_and_translate(Vec *v, Vec *origin, s32 angle);

#endif
