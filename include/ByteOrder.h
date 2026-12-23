#ifndef BYTEORDER_H
#define BYTEORDER_H

// 1 when the CPU stores a word's least significant byte first, else 0 (the GameCube's CPU is big-endian).
// Colour types order their byte members by it, so each member is the same channel of the colour word.
#if (defined(__BYTE_ORDER__) && defined(__ORDER_LITTLE_ENDIAN__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__) ||        \
    defined(_WIN32)
#define PSO_LITTLE_ENDIAN 1
#else
#define PSO_LITTLE_ENDIAN 0
#endif

#endif
