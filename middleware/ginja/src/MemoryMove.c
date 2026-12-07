#include "types.h"
#include <string.h>
#include <ginja/MemoryMove.h>


void move_data(void *dst, const void *src, s32 n) {
    memmove(dst, src, n);
}

void copy_u16_array(u16 *dst, u16 *src, s32 n) {
    memmove(dst, src, n * sizeof(u16));
}

void move_words(void *dst, const void *src, s32 count) {
    memmove(dst, src, count * sizeof(u32));
}
