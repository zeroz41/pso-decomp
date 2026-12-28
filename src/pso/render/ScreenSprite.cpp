#include "types.h"
#include "pso/map/FloorTransition.h"
#include <ginja/TextureState.h>
#include <ginja/ScreenQuadDraw.h>
#include <ginja/MatrixOps.h>
#include <ginja/MatrixVector.h>
#include <ginja/MatrixStack.h>
#include "pso/render/model_render_state.h"
#include "pso/system/NinjaTypes.h"

// Draws one frame of a sprite on the screen; flags 1 rotates the quad by the
// sprite's angle, 2 tints it with the model material colour, 0x20 blends.
void draw_screen_sprite(NJS_SPRITE *sprite, s32 frame_index, s32 flags, f32 depth) {
    TLobbyScreenQuad quad;
    NJS_COLOR color;
    if (sprite == NULL) {
        return;
    }
    if (sprite->tlist == NULL) {
        return;
    }
    set_texture_list(sprite->tlist);
    NJS_TEXANIM *frame = &sprite->tanim[frame_index];
    f32 left = -frame->cx;
    f32 top = -frame->cy;
    f32 right = left + frame->sx;
    f32 bottom = top + frame->sy;
    left *= sprite->sx;
    right *= sprite->sx;
    top *= sprite->sy;
    bottom *= sprite->sy;
    quad.x0 = sprite->p.x + left;
    quad.y0 = sprite->p.y + top;
    quad.x1 = sprite->p.x + right;
    quad.y1 = sprite->p.y + bottom;
    quad.u0 = frame->u1 / 256.0f;
    if (1.0f < quad.u0) {
        quad.u0 = 1.0f;
    }
    quad.v0 = frame->v1 / 256.0f;
    if (1.0f < quad.v0) {
        quad.v0 = 1.0f;
    }
    quad.u1 = frame->u2 / 256.0f;
    if (1.0f < quad.u1) {
        quad.u1 = 1.0f;
    }
    quad.v1 = frame->v2 / 256.0f;
    if (1.0f < quad.v1) {
        quad.v1 = 1.0f;
    }
    color.color = 0xFFFFFFFF;
    if (flags & 1) {
        Vec offset;
        f32 cx = (quad.x1 + quad.x0) / 2.0f;
        f32 cy = (quad.y1 + quad.y0) / 2.0f;
        offset.x = quad.x0 - cx;
        offset.y = quad.y0 - cy;
        offset.z = 0.0f;
        push_matrix_from(identity_matrix);
        rotate_matrix_z(NULL, sprite->ang);
        rotate_vector_by_matrix(0, &offset, &offset);
        pop_matrix();
        quad.x0 = cx + offset.x;
        quad.y0 = cy + offset.y;
        quad.x1 = cx - offset.x;
        quad.y1 = cy - offset.y;
    }
    if (flags & 2) {
        color.argb.b = 255.0f * model_material_color.b;
        color.argb.g = 255.0f * model_material_color.g;
        color.argb.r = 255.0f * model_material_color.r;
        color.argb.a = 255.0f * model_material_color.a;
    }
    if (flags & 4) {
        quad.u1 = quad.u0;
        quad.u0 = quad.u1;
    }
    if (flags & 8) {
        quad.v1 = quad.v0;
        quad.u0 = quad.v1;
    }
    depth = -1.0f / depth;
    begin_screen_draw(0x20 == (flags & 0x20));
    set_draw_texture_and_color(frame->texid, color.color);
    draw_textured_quad_at_depth(&quad.x0, depth);
    end_screen_draw();
}
