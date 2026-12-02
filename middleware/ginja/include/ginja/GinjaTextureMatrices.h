#ifndef GINJA_GINJATEXTUREMATRICES_H
#define GINJA_GINJATEXTUREMATRICES_H
#include "types.h"
#include <ginja/ModelDrawCallback.h>
#include <ginja/RenderSbssGlobals.h>
#include <dolphin/mtx.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef f32 GinjaMatrix[3][4];
typedef struct GinjaModelQueue {
    void** models;
    u32 count;
    ModelDrawCallback draw;
} GinjaModelQueue;
extern u32 model_render_flags;
extern GinjaModelQueue model_draw_queue_state;
extern GinjaMatrix model_draw_queue_texture_matrices[10];
extern void* model_draw_queue_models[10];
void init_model_draw_queue(ModelDrawCallback draw);
void queue_model_draw_matrix(void* model, GinjaMatrix matrix);
#ifdef __cplusplus
}
#endif

#endif
