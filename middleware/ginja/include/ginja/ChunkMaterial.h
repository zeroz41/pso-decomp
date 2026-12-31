#ifndef GINJA_CHUNKMATERIAL_H
#define GINJA_CHUNKMATERIAL_H

#include "types.h"
#include "ByteOrder.h"
#include <ginja/NinjaTypes.h>

// Material chunk heads (Ninja ninjacnk.h).
#define NJD_CM_DAS (NJD_MATOFF + 7) // diffuse, ambient and specular colours
#define NJD_FBS_SA (4 << 11)        // source blend: source alpha
#define NJD_FBD_ISA (5 << 8)        // destination blend: inverse source alpha

// A material chunk's colour. The list is a stream of 16-bit words in the CPU's order, and a colour is two of them:
// green and blue, then alpha and red.
union ChunkColor {
    u32 word; // takes chunk_color_word's value
    struct {
#if PSO_LITTLE_ENDIAN
        u8 b, g, r, a;
#else
        u8 g, b, a, r;
#endif
    } channel;
};
typedef union ChunkColor ChunkColor;

// The start of a material chunk that has a diffuse colour.
struct ChunkMaterial {
    u16 head;
    u16 size;
    ChunkColor diffuse;
};
typedef struct ChunkMaterial ChunkMaterial;

LAYOUT_ASSERT(ChunkMaterial_size, sizeof(ChunkMaterial) == 0x8);

// Converts between a colour as 0xGGBBAARR (its two list words, the first on top) and the word that holds it in memory.
#if PSO_LITTLE_ENDIAN
static inline u32 chunk_color_word(u32 ggbbaarr) {
    return (ggbbaarr << 16) | (ggbbaarr >> 16);
}
#else
#define chunk_color_word(ggbbaarr) (ggbbaarr)
#endif

#endif
