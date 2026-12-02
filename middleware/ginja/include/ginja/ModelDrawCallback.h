#ifndef GINJA_MODELDRAWCALLBACK_H
#define GINJA_MODELDRAWCALLBACK_H

#include "types.h"
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif


typedef s32 (*ModelDrawCallback)(void *);
typedef struct ModelDrawContext {
    u8 reserved[0xC];
    ModelDrawCallback draw;
} ModelDrawContext;

extern ModelDrawContext *const model_draw_context;
s32 draw_ginja_model_lists(void *model);
void draw_motion_node_tree_with_context(NJS_OBJECT *model);

#ifdef __cplusplus
}
#endif

#endif
