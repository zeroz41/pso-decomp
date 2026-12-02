#ifndef GINJA_MEMORYMOVE_H
#define GINJA_MEMORYMOVE_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

void move_data(void *dst, const void *src, s32 n);
void copy_u16_array(u16 *dst, u16 *src, s32 n);
void move_words(void *destination, const void *source, s32 count);

#ifdef __cplusplus
}
#endif

#endif
