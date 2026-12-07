#ifndef GINJA_CHUNKVERTEXJOB_H
#define GINJA_CHUNKVERTEXJOB_H

#include "types.h"
#include <dolphin/mtx/GeoTypes.h>

#ifdef __cplusplus
extern "C" {
#endif

// The chunk dispatcher selects the record format from the vertex-list header.
typedef struct ChunkVertexJob {
    u8 *dst;
    u8 *src;
    s32 count;
} ChunkVertexJob;

// The vertex format cache_chunk_vertex_colors reads (src); it writes ChunkCachedVertex records (dst).
typedef struct ColoredChunkVertex {
    Vec position;
    u32 color;
} ColoredChunkVertex;

LAYOUT_ASSERT(ColoredChunkVertexSize, sizeof(ColoredChunkVertex) == 0x10);

// The dispatcher passes the matrix in r4; this format uses the current matrix
// through matrix_mult_vec(NULL, ...), so the second argument is unused.
void cache_chunk_vertex_colors(ChunkVertexJob *job, GC_Mtx *matrix);

#ifdef __cplusplus
}
#endif

#endif
