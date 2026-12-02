#ifndef GINJA_PROJECTEDSTRIPDRAW_H
#define GINJA_PROJECTEDSTRIPDRAW_H

#include "types.h"
// The chunk-model renderer that follows this TU (text_803E2F28) is still reached through this header by its callers.
#include <ginja/ChunkModelDraw.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct ProjectedStripVertex {
    f32 x, y, w;
    f32 u, v;
    u32 color;
} ProjectedStripVertex;

LAYOUT_ASSERT(ProjectedStripVertex_size, sizeof(ProjectedStripVertex) == 0x18);

// Ends a strip drawn after begin_screen_textured_draw.
void end_screen_textured_draw(void);
void draw_projected_textured_strip(ProjectedStripVertex *vertices, s32 count);
void begin_screen_textured_draw(s32 blended);

#ifdef __cplusplus
}
#endif

#endif
