#include <ginja/ChunkVertexJob.h>
#include <ginja/ChunkModelDraw.h>
#include <dolphin/mtx.h>
#include <ginja/DebugFont.h>

void cache_chunk_vertex_colors(ChunkVertexJob *job, GC_Mtx *matrix) {
    s32 count = job->count;
    const ColoredChunkVertex *src = (const ColoredChunkVertex *)job->src;
    ChunkCachedVertex *dst = (ChunkCachedVertex *)job->dst;
    f32 normalY;
    f32 normalXZ;
    normalXZ = 0.0f;
    normalY = 1.0f;
    while (count-- > 0) {
        matrix_mult_vec(NULL, &src->position, &dst->pos);
        dst->color = src->color;
        src++;
        dst->normal.x = normalXZ;
        dst->normal.y = normalY;
        dst->normal.z = normalXZ;
        dst++;
    }
}
