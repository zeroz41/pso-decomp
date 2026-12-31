#include "types.h"
#include <ginja/ScreenQuadDraw.h>
#include <ginja/GinjaDrawUtil.h>
#include <ginja/ScreenPrimitiveDraw.h>
#include <dolphin/gx.h>
#include <dolphin/os/OSTime.h>

s32 constant_material_color;

void begin_screen_draw(s32 mode) {
    load_screen_space_matrix();
    if (mode != 0) {
        setup_blended_textured_draw();
        return;
    }
    setup_opaque_textured_draw();
}

void end_screen_draw(void) {
    end_primitive_draw();
}

void draw_textured_quad_at_depth(f32 *q, f32 depth) {
    u32 color = (u32)constant_material_color;
    f32 z = -1.0f / depth;
    f32 x0 = q[0] * z;
    f32 x1 = q[2] * z;
    f32 y0 = q[1] * z;
    f32 y1 = q[3] * z;
    GXBegin(GX_QUADS, GX_VTXFMT4, 4);
    GXPosition3f32(x0, y0, z);
    GXColor1u32(color);
    GXTexCoord2f32(q[4], q[5]);
    GXPosition3f32(x0, y1, z);
    GXColor1u32(color);
    GXTexCoord2f32(q[4], q[7]);
    GXPosition3f32(x1, y1, z);
    GXColor1u32(color);
    GXTexCoord2f32(q[6], q[7]);
    GXPosition3f32(x1, y0, z);
    GXColor1u32(color);
    GXTexCoord2f32(q[6], q[5]);
}

void draw_rotated_quad(f32 *q) {
    f32 z = -1.0f / q[2];
    u32 color = (u32)constant_material_color;
    f32 y0, x0, u0, v0;
    f32 x1, y1, u1, v1;
    f32 x3, y3, u3, v3;
    GXBegin(GX_QUADS, GX_VTXFMT4, 4);
    x0 = q[0] * z;
    y0 = q[1] * z;
    u0 = q[8];
    v0 = q[9];
    GXPosition3f32(x0, y0, z);
    GXColor1u32(color);
    GXTexCoord2f32(u0, v0);
    x1 = x0 + q[3] * z;
    y1 = y0 + q[4] * z;
    u1 = u0 + q[10];
    v1 = v0 + q[11];
    GXPosition3f32(x1, y1, z);
    GXColor1u32(color);
    GXTexCoord2f32(u1, v1);
    x1 = x1 + q[5] * z;
    y1 = y1 + q[6] * z;
    u1 = u1 + q[12];
    v1 = v1 + q[13];
    GXPosition3f32(x1, y1, z);
    GXColor1u32(color);
    GXTexCoord2f32(u1, v1);
    y3 = y0 + q[6] * z;
    x3 = x0 + q[5] * z;
    GXPosition3f32(x3, y3, z);
    GXColor1u32(color);
    v3 = v0 + q[13];
    u3 = u0 + q[12];
    GXTexCoord2f32(u3, v3);
}

void set_draw_texture_and_color(s32 idx, s32 color) {
    load_list_texture((idx), 0, 0, 0);
    constant_material_color = ((color & 0xFFFFFF) << 8) | ((u32) (color & 0xFF000000) >> 24U);
}

void set_constant_material_color(u32 x) {
    constant_material_color = ((x & 0xFFFFFF) << 8) | ((x & 0xFF000000) >> 24);
}

u32 get_coarse_time(void) {
    return OSGetTime() >> 6;
}

s32 calc_delta(s32 start, s32 end) {
    return end - start;
}

// The OS timer runs at 40.5 MHz, so a get_coarse_time difference (ticks / 64) times 512 / 324 is microseconds.
u32 coarse_time_to_usec(u32 x) {
    return ((u32)(x << 6) * 8) / 324;
}
