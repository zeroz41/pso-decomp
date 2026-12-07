#ifndef GINJA_TEXTURELOAD_H
#define GINJA_TEXTURELOAD_H

#include "types.h"
#include <ginja/ChunkPolygonList.h>
#include <ginja/TextureState.h>
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif


// The GVMH chunk at the start of a GVM texture archive; the texture directory follows it.
typedef struct GvmTextureHeader {
    u32 magic;
    u32 size;
    u16 flags;
    s16 texture_count;
} GvmTextureHeader;

// A GVRT chunk header inside a GVM archive or a GVR file; the image data follows it.
typedef struct GvrTextureChunk {
    u32 magic;
    u32 size;
    GvrTextureDesc desc;
} GvrTextureChunk;

s32 load_texture_entry(NJS_TEXLIST *list, s32 index);
s32 read_gvrt_file_header(NJS_TEXLIST *list, s32 index);
s32 load_texture_from_memory(NJS_TEXLIST *list, s32 index);
s32 create_texture_from_input(NJS_TEXLIST *list, s32 index);
s32 reference_texture_by_global_index(NJS_TEXLIST *list, s32 index);
s32 load_texture_list(NJS_TEXLIST *list);
void gvm_stream_begin(void *buf);
void *gvm_stream_read(s32 stride);
void gvm_stream_seek(s32 offset, s32 whence);
void copy_u16_bytes(void *dst, const void *src);
void replace_gvm_texture_directory(NJS_TEXLIST *list, s32 stride, const GvmTextureHeader *header);
void *load_nj_chunk_model_resource(u8 *base, u32 *off, u32 *out);
// GVR files are little-endian: these swap a word's byte order.
void bswap32_in_place(u32 *p);
void bswap_u32(u32 *p);
u32 bswap32_value(u32 v);
void copy_4word_struct(void *dst, void *src);
// Skips the chunks before the GVRT chunk in the GVM stream.
void seek_gvrt_chunk(void);
s32 calc_gvm_entry_stride(u16 flags);

// read_gvrt_file_header reads the first 32 bytes of a GVR file here.
extern u8 gvrt_header_read_buffer[32];
void set_ginja_draw_flags(s32 flags);

#ifdef __cplusplus
}
#endif

#endif
