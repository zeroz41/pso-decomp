#ifndef GINJA_MODELRENDERSTATE_H
#define GINJA_MODELRENDERSTATE_H

#include "types.h"
#include "pso/system/NinjaTypes.h"

// Global state the chunk-model draw reads: render flags, the polygon flag masks
// and the material colour.
extern u32 model_render_flags;
extern u32 chunk_polygon_flags_and_mask;
extern u32 chunk_polygon_flags_or_mask;
extern NJS_ARGB model_material_color;

#endif
