#ifndef GINJA_SCREENPRIMITIVEDRAW_H
#define GINJA_SCREENPRIMITIVEDRAW_H

#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

// Vertices given in screen space with w: they are drawn at (x, y, 1) / -w
// through the matrix load_screen_space_matrix loads. color is 0xAARRGGBB.
typedef struct ScreenColorVertex {
    f32 x;
    f32 y;
    f32 w;
    u32 color;
} ScreenColorVertex;

// Ninja's textured screen vertex (njDrawTexture's polygon): texture coordinates u, v.
typedef struct NJS_TEXTURE_VTX {
    f32 x;
    f32 y;
    f32 w;
    f32 u;
    f32 v;
    u32 color;
} NJS_TEXTURE_VTX;

// ScreenSpaceMatrix.c
void load_screen_space_matrix(void);
void load_camera_view_matrix(void);

// ScreenPrimitiveDraw.c: GX state for colour-only (position, colour) and
// textured (position, colour, texture coordinate) primitives, opaque or blended.
void setup_opaque_color_draw(void);
void setup_blended_color_draw(void);
void setup_opaque_textured_draw(void);
void setup_blended_textured_draw(void);
void end_primitive_draw(void);
// Loads the current render context's texture into GX texture map 0.
void load_context_texture_obj(void);
void setup_color_vertex_format(void);
void setup_textured_vertex_format(void);
void setup_color_channels(int count);
// GX blend off (opaque) or on with the current render context's blend factors.
void apply_opaque_blend_mode(void);
void apply_blended_blend_mode(void);
void set_tev_passclr(void);
// 1: modulate the texture by the colour; 2: also add the second colour channel.
void set_tev_stage_mode(s32 count);
void clear_tex_gens(void);
void setup_tex_gen(void);
// Draws count vertices as a triangle strip, blended when blended != 0.
void draw_screen_color_strip(ScreenColorVertex *vertices, s32 count, s32 blended);

// TexturedVertexDraw.c: the same with the current render context's texture.
void draw_screen_textured_strip(NJS_TEXTURE_VTX *vertices, s32 count, s32 blended);

#ifdef __cplusplus
}
#endif

#endif
