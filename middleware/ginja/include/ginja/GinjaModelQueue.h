#ifndef GINJA_GINJAMODELQUEUE_H
#define GINJA_GINJAMODELQUEUE_H

#include "types.h"
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif


// Texture transfers are synchronous on GameCube: nothing is ever started or left pending.
s32 start_texture_header_transfer(struct GinjaTextureHeader *header);
s32 texture_transfer_pending(void);
void draw_queued_models(u32 count);
void flush_model_draw_queue(void);

#ifdef __cplusplus
}
#endif

#endif
