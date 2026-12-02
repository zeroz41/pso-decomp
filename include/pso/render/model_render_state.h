#ifndef PSO_RENDER_MODEL_RENDER_STATE_H
#define PSO_RENDER_MODEL_RENDER_STATE_H

#include "types.h"
#include "pso/system/NinjaTypes.h"
#include <ginja/ModelRenderState.h>

// The copies of the Ginja draw state code keeps while it draws with its own settings.
extern NJS_ARGB saved_model_draw_color;
extern u32 saved_model_render_flags;
extern u32 saved_chunk_polygon_flags_and_mask;
extern u32 saved_chunk_polygon_flags_or_mask;

#endif
