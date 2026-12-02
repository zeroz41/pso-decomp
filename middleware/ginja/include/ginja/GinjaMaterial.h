#ifndef GINJA_GINJAMATERIAL_H
#define GINJA_GINJAMATERIAL_H

#include "types.h"
#include <ginja/NinjaTypes.h>
#include <ginja/GinjaTypedefs.h>

#ifdef __cplusplus
extern "C" {
#endif


// Called once a Ginja model draw ends (install_depth_alpha_state sets it).
typedef void (*GinjaDrawEndCallback)(void);
extern GinjaDrawEndCallback ginja_draw_end_callback;
void set_ginja_draw_end_callback(GinjaDrawEndCallback callback);
void set_ginja_post_tev_stage_count(s32 x);
void set_ginja_post_texgen_count(s32 x);
void set_ginja_draw_list_mask(s32 mask);

void draw_ginja_model(void *model);
void draw_ginja_object(NJS_OBJECT *child);
void set_ginja_vertex_arrays(GinjaVertexArray *array);
// Blend override used while model_render_flags bit 0x8000 is set: mode, source, destination, logic op.
void set_color_blend_mode(s32 mode, s32 source, s32 destination, s32 operation);
void end_ginja_model_draw(void);
s32 get_ginja_vertex_descriptor_type(u32 value, s32 attribute);
void ginja_load_texture_slot(u32 texture_word, u32 changed);
void ginja_set_alpha_compare(u8 ref);
void ginja_set_vertex_format(u32 format, u32 changed);
void load_ginja_model_matrices(int matrix_id);
void prepare_ginja_model(void);
// Global colour parameters, packed 0xRRGGBBAA.
void set_global_color_rgba(u32 v, u32 changed);
void set_global_color_rgba_alt_b(u32 v, u32 changed);
void set_global_effect_state(s32 global_effect_state);
s32 queue_model_draw_current_matrix(void *model);
void set_ginja_blend_param(u32 x, u32 changed);
void set_ginja_channel_counts(u32 value, u32 changed);
void set_ginja_channel_ctrl(s32 channel, s32 flags);
void set_ginja_indexed_vtx_desc(u32 value, u32 changed);
void set_ginja_material_color(u32 v, u32 changed);
void set_ginja_tev_order(u32 parameter, u32 changed);
void set_ginja_texcoord_gen(u32 ginja_texcoord_gen, u32 changed);
u32 update_ginja_cached_parameter(s32 i, u32 v);

#ifdef __cplusplus
}
#endif

#endif
