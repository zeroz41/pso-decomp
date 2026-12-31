#ifndef GINJA_GINJATEXTUREHEADER_H
#define GINJA_GINJATEXTUREHEADER_H

#include "types.h"
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif


// Swaps the byte order of a GVPL chunk's little-endian tag or length.
void swap_u32_bytes(u32 *word);
// Selects the palette bank (tlut_name) a colour-indexed texture loads its palette from.
void set_texture_palette_bank(GinjaTextureState *texture, s32 bank);
// set_texture_palette_bank for texture `index` of the current render context.
void set_context_texture_palette_bank(s32 index, s32 bank);


// A GVPL palette chunk: the palette's GX format, bank, first entry and entry count (big-endian, though the tag and
// length are little-endian), then its entries.
typedef struct GvplChunk {
    u32 magic;
    u32 size;
    u16 format;
    s16 bank;
    s16 offset;
    s16 entry_count;
    u8 data[1];
} GvplChunk;

// Where load_gvpl_palette copies a palette's entries, and the layout it records for them.
typedef struct GvplPalette {
    void *data;
    u16 format;
    s16 bank;
    s16 offset;
    s16 entry_count;
} GvplPalette;

s32 load_gvpl_palette(GvplChunk *chunk, GvplPalette *palette);
void init_and_load_tlut(s32 tlut_name, s32 format, s32 entry_count, void *entries);
s32 init_ginja_texture_header(GinjaTextureHeader *header, u32 width, u32 height, u32 format);
u32 get_texture_buffer_size(GinjaTextureHeader *header);
s32 alloc_buffer_from_heap(GinjaTextureHeader *header);
s32 free_texture_pixels(GinjaTextureHeader *header);

#ifdef __cplusplus
}
#endif

#endif
