#ifndef GINJA_CHUNKPOLYGONLIST_H
#define GINJA_CHUNKPOLYGONLIST_H

#include "types.h"
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif


// Saved polygon-list positions, indexed by the chunk cache command's slot.
extern s16 *chunk_polygon_list_cache[126];
typedef struct ChunkCachedVertex ChunkCachedVertex;
void dispatch_chunk_polygon_list(s16 *list, ChunkCachedVertex *vertex_buffer);
void draw_chunk_color_tex_strips(s16 *list, ChunkCachedVertex *vertices, u32 info, s32 large);

#ifdef __cplusplus
}
#endif

#endif
