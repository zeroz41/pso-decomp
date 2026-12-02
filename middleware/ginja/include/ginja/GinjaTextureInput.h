#ifndef GINJA_GINJATEXTUREINPUT_H
#define GINJA_GINJATEXTUREINPUT_H

#include <ginja/GinjaMaterialState.h>
#include <stddef.h>
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif

// A texture entry references this record until the loader binds its texture.
typedef struct GinjaTextureInput {
    void *data;
    s32 format;
    u8 pad_08[8];
    s32 width;
    s32 height;
    u8 pad_18[0xC];
} GinjaTextureInput;

LAYOUT_ASSERT(GinjaTextureInput_size, sizeof(GinjaTextureInput) == 0x24);
LAYOUT_ASSERT(GinjaTextureInput_width_offset, offsetof(GinjaTextureInput, width) == 0x10);
LAYOUT_ASSERT(GinjaTextureInput_height_offset, offsetof(GinjaTextureInput, height) == 0x14);

void set_render_rect(GinjaTextureInput *input, void *pixels, s32 format, s32 width, s32 height);
void set_texture_name(NJS_TEXNAME *entry, GinjaTextureInput *input, u32 index, u32 attributes);

#ifdef __cplusplus
}
#endif

#endif
