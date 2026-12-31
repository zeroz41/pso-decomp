#ifndef PSO_SYSTEM_BYTESWAP_H
#define PSO_SYSTEM_BYTESWAP_H

#include "types.h"
#include "ByteOrder.h"

// Little-endian data (packets, and the files the Dreamcast version wrote) to and from the CPU's order: a swap on the
// console, nothing on a little-endian CPU.
void bswap_16(u16 *val);
void bswap_32(u32 *val);

// A swap on every CPU, for a number whose consumer takes it swapped, such as the UDP ports the game gives the stack.
#if PSO_LITTLE_ENDIAN
static inline void swap_bytes_16(u16 *val) {
    *val = (u16)((*val << 8) | (*val >> 8));
}
#else
#define swap_bytes_16(val) bswap_16(val)
#endif

#endif
