#include "types.h"
#include <ginja/RenderSbssGlobals.h>
#include <ginja/AngleLookup.h>

// Data-only unit holding the render and geometry globals the other Ginja units share.

u32 chunk_polygon_cache_pending[2];
u32 gx_chan_ctrl_light_mask;
f32 light_position_distance;
u32 model_render_flags;
u32 ginja_draw_flags;
u32 chunk_polygon_flags_and_mask;
u32 chunk_polygon_flags_or_mask;
f32 lbl_805D777C;
u32 *shape_vertex_buffer;
GC_Mtx *current_matrix;
GC_Mtx *matrix_stack_base;
GC_Mtx *matrix_stack_limit;
GinjaTextureState *texture_states;
s32 texture_state_count;
GinjaSurfaceState *texture_surfaces;
s32 texture_surface_count;
u32 active_texture_surface_count;
u32 locked_cache_heap_handle;
u32 display_heap_size;
GinjaSceneState *current_render_context;
SinCosPair *sin_cos_table;
