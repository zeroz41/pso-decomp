#ifndef PSO_SYSTEM_BYTEBLOCKS_H
#define PSO_SYSTEM_BYTEBLOCKS_H

#include "types.h"

// Fixed-size byte runs copied as one struct assignment.
struct ByteBlock_C { u8 bytes[0xC]; };
struct ByteBlock_20 { u8 bytes[0x20]; };

#endif
