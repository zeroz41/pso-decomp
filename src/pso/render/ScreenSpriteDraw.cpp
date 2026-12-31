#include "ByteOrder.h"
#include "pso/ui/window/WindowVertexBufferAbi.h"
#include <cri/adx/AdxUiBridge.h>
#include <cri/adx/Adxf.h>
#include "pso/system/memory.h"
#include "pso/render/TriangleFan3D.h"
#include <ginja/ChunkModelNodeCallback.h>
#include <ginja/MotionContext.h>

#include "pso/audio/SoundPlayback.h"
#include <ginja/DebugFont.h>
#include "pso/render/render_util.h"
#include "pso/render/ScreenSpriteDraw.h"
#include "pso/render/ScreenSprite.h"
#include <ginja/ScreenPrimitiveDraw.h>
#include "pso/system/byteswap.h"
#include "pso/system/main_loop.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "types.h"
#include <ginja/gjSystem.h>
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include <dolphin/os/OSCache.h>
#include "pso/ui/charcreate/TObjCMHairMenu.h"
#include "pso/boss/goldragon/TBoss8Dragon.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/ParticleStrip.h>
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/render/Draw2D.h"
#include <ginja/GinjaView.h>
#include <ginja/MatrixStack.h>
#include <ginja/MemoryMove.h>
#include "pso/system/vector.h"
#include "FourCC.h"
#include <dolphin/gx.h>
#include <ginja/TextureLoad.h>
#include <ginja/TextureState.h>
#include "pso/ui/LoadingInfoIcon.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/MallocLoadFilePrc.h"
#include <dolphin/gx/GXFrameBuffer.h>
#include <ginja/GinjaDrawUtil.h>
#include <ginja/SceneFog.h>
#include <ginja/GinjaMaterial.h>
#include <ginja/ModelDrawCallback.h>
#include "pso/render/GinjaMotionDraw.h"
#include <ginja/RenderSbssGlobals.h>
#include <ginja/ModelDrawContext.h>
#include "pso/system/NinjaTypes.h"
#include <dolphin/gx/GXTransform.h>
#include <dolphin/mtx.h>

extern "C" {
int current_line_width = 12;
s32 debug_text_render_enabled = 1;
f32 viewport_scissor_origin_x = 320.0f;
f32 camera_viewport_center_y = 240.0f;
}

// A word copy and GX FIFO write helpers used by the draw helpers below; the 6x subcommand handlers after
// them in address order open TGameProtocol.cpp.
u32 *copy_u32(u32 *p, const u32 *q) {
    *p = *q;
    return p;
}

#ifdef __MWERKS__
void gx_write_f32x2(f32 x, f32 y) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
}

void gx_write_f32x3(f32 x, f32 y, f32 z) {
    GXWGFifo.f32 = x;
    GXWGFifo.f32 = y;
    GXWGFifo.f32 = z;
}

void gx_write_u32(s32 value) {
    GXWGFifo.s32 = value;
}
#else
void gx_write_f32x2(f32 x, f32 y) {
    GXTexCoord2f32(x, y);
}

void gx_write_f32x3(f32 x, f32 y, f32 z) {
    GXPosition3f32(x, y, z);
}

void gx_write_u32(s32 value) {
    GXColor1u32(value);
}
#endif

void draw_2d_stub(void) {}

void set_texture_scroll(f32, f32) {}

void start_duel_stub_b(void) {}

// Empty hooks after the byte-swap helpers; callers in the battle, Dark Falz and Sorcerer code.
void start_duel_stub_a(s32) {}

void bswap_32(u32 *val) {
#if !PSO_LITTLE_ENDIAN
    u32 v = *val;
    *val = (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) | (v << 24);
#endif
}

void bswap_16(u16 *val) {
#if !PSO_LITTLE_ENDIAN
    u32 v = *val;
    *val = (u16)(((v >> 8) & 0xFF) | ((v << 8) & 0xFF00));
#endif
}

s32 open_afs_file_wait_render(s32 id, const char *name, void *buf, s32 size) {
    s32 handle = ADXF_LoadPartitionNw(id, name, 0, buf);
    if (handle >= 0) {
        for (;;) {
            if (ADXF_GetPtStat(id) == 3) {
                break;
            }
            run_disk_error_check();
            draw_loading_compass();
            run_frame();
        }
    }
    return handle;
}

s32 open_afs_file_wait_input(s32 id, const char *name, void *buf, s32 size) {
    s32 handle = ADXF_LoadPartitionNw(id, name, 0, buf);
    if (handle >= 0) {
        for (;;) {
            if (ADXF_GetPtStat(id) == 3) {
                break;
            }
            run_disk_error_check();
            flush_input();
            update_global_sound_frame();
            read_pads();
            hardware_keyboard_state.disable_disconnected_ports();
            reset_state_byte();
        }
    }
    return handle;
}

void render_tick(void) {
    run_tasks();
    begin_effect_render();
    GXSetZMode(GX_TRUE, GX_ALWAYS, GX_FALSE);
    TCameraCtrl::restore_full_screen_view();
    set_cull_none();
    render_debug_text(debug_text_render_enabled);
    GXSetZMode(GX_TRUE, GX_LEQUAL, GX_TRUE);
    GXSetViewport(0.0f, 0.0f, 640.0f, 480.0f, 0.0f, 1.0f);
    set_cull_none();
    end_effect_render();
    copy_efb_to_framebuffer();
    present_frame();
    run_end_of_render_tasks();
}

void render_tree(NJS_OBJECT *model) {
    NJS_OBJECT *node;

    node = model;
    do {
        push_matrix();
        compose_motion_node_matrix(node);
        if (chunk_model_node_callback != NULL) {
            chunk_model_node_callback(node);
        }
        if (node->child != NULL) {
            render_tree(node->child);
        }
        pop_matrix();
        node = node->sibling;
    } while (node != NULL);
}

void draw_motion(NJS_OBJECT *model, NJS_MOTION *motion, f32 frame) {
    bind_motion_context(motion, frame);
    render_tree(model);
}

void bswap_u32_in_place(u32 *p) {
#if !PSO_LITTLE_ENDIAN
    u32 v = *p;
    *p = (v >> 24) | ((v >> 8) & 0xFF00) | ((v << 8) & 0xFF0000) | (v << 24);
#endif
}

// Reads one Ninja chunk (NJCM, NJTL, NMDM, ...) at file + *offset into dst (or a fresh
// allocation), stores its type, then applies the POF0 pointer-offset list that follows.
void *read_ninja_chunk(const u8 *file, u32 *offset, u32 *type, void *destination, u32 *size_out) {
    const u8 *p;
    void *buf;
    s32 pos;
    s32 tag;
    u32 size;
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    s32 off;

    pos = 0;
    p = (u8 *)(file + *offset);
    move_data(&tag, p, sizeof(tag));
    bswap_u32_in_place((u32 *)&tag);
    move_data(&size, p + sizeof(tag), sizeof(size));
    bswap_u32_in_place(&size);
    p += 8;
    *offset += 8;
    tag = bswap32_value(tag);
    switch (tag) {
    case FOURCC('N', 'J', 'I', 'N'):
        *type = FOURCC('N', 'J', 'I', 'N');
        break;
    case FOURCC('N', 'J', 'C', 'M'):
    case FOURCC('G', 'J', 'C', 'M'):
        *type = FOURCC('N', 'J', 'C', 'M');
        break;
    case FOURCC('G', 'J', 'B', 'M'):
        *type = FOURCC('N', 'J', 'B', 'M');
        break;
    case FOURCC('N', 'J', 'T', 'L'):
    case FOURCC('G', 'J', 'T', 'L'):
        *type = FOURCC('N', 'J', 'T', 'L');
        break;
    case FOURCC('N', 'J', 'L', 'I'):
        *type = FOURCC('N', 'J', 'L', 'I');
        break;
    case FOURCC('N', 'J', 'C', 'A'):
        *type = FOURCC('N', 'J', 'C', 'A');
        break;
    case FOURCC('N', 'M', 'D', 'M'):
    case FOURCC('G', 'M', 'D', 'M'):
        *type = FOURCC('N', 'M', 'D', 'M');
        break;
    case FOURCC('G', 'L', 'I', 'M'):
        *type = FOURCC('N', 'L', 'I', 'M');
        break;
    case FOURCC('G', 'C', 'A', 'M'):
        *type = FOURCC('N', 'C', 'A', 'M');
        break;
    case FOURCC('N', 'S', 'S', 'M'):
    case FOURCC('G', 'S', 'S', 'M'):
        *type = FOURCC('N', 'S', 'S', 'M');
        break;
    default:
        goto bad;
    }
    if (destination == NULL) {
        buf = alloc(size);
    } else {
        buf = destination;
    }
    if (buf == 0) {
        return 0;
    }
    if (size_out != 0) {
        *size_out = size;
    }
    move_data(buf, p, size);
    DCFlushRange(buf, size);
    p += size;
    *offset += size;
    goto next;
bad:
    *type = FOURCC('*', '*', '*', '*');
    return 0;
next:
    move_data(&tag, p, sizeof(tag));
    bswap_u32_in_place((u32 *)&tag);
    *offset += 4;
    tag = bswap32_value(tag);
    if (tag == FOURCC('P', 'O', 'F', '0')) {
        move_data(&size, p + sizeof(tag), sizeof(size));
        bswap_u32_in_place(&size);
        p += 8;
        *offset += 4;
        while (size != 0) {
            move_data(&b0, p, 1);
            p++;
            *offset += 1;
            size--;
            switch (b0 & 0xC0) {
            case 0:
                continue;
            case 0x40:
                off = b0 & 0x3F;
                break;
            case 0x80:
                move_data(&b1, p, 1);
                p++;
                size--;
                *offset += 1;
                off = ((b0 << 8) & 0x3F00) | b1;
                break;
            case 0xC0:
                move_data(&b1, p, 1);
                size--;
                move_data(&b2, p + 1, 1);
                size--;
                move_data(&b3, p + 2, 1);
                p += 3;
                size--;
                *offset += 3;
                off = (((b0 << 24) & 0x3F000000) | (b1 << 16) | (b2 << 8)) | b3;
                break;
            default:
                continue;
            }
            pos += off * 4;
            if (*(uaddr *)((u8 *)buf + pos) != 0) {
                *(uaddr *)((u8 *)buf + pos) += (uaddr)buf;
            }
        }
    }
    return buf;
}

void draw_tri_fan_3d(NJS_POINT3COL *fan, s32 count, u32 flags) {
    Vec *p;
    NJS_TEX *uv;
    u32 *c;
    s32 i;
    load_camera_view_matrix();
    if (flags & 8) {
        if (flags & 4) {
            setup_blended_textured_draw();
        } else {
            setup_opaque_textured_draw();
        }
        load_context_texture_obj();
    } else if (flags & 4) {
        setup_blended_color_draw();
    } else {
        setup_opaque_color_draw();
    }
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT4, count);
    c = fan->col;
    p = fan->p;
    uv = fan->tex;
    for (i = 0; i < count; i++) {
        gx_write_f32x3(p->x, p->y, p->z);
        gx_write_u32(*c);
        if (flags & 8) {
            gx_write_f32x2(uv->u / 255.0f, uv->v / 255.0f);
            uv++;
        }
        p++;
        c++;
    }
    draw_2d_stub();
    end_primitive_draw();
}

void draw_polygon_2d(NJS_POINT2COL *poly, s32 count, u32 flags, f32 depth) {
    NJS_POINT2COL tmp;
    NJS_POINT2 v[2];
    NJS_COLOR c[2];
    u32 tex;
    NJS_POINT2 *pts;
    s32 i;
    NJS_COLOR *cols;
    if (!(flags & 2)) {
        tmp.p = v;
        tmp.col = c;
        tmp.tex = poly->tex;
        tmp.num = 2;
        draw_color_lines(poly, count, flags | 0x10, depth);
        v[0] = poly->p[0];
        v[1] = poly->p[poly->num - 1];
        copy_u32(&c[0].color, &poly->col[0].color);
        copy_u32(&c[1].color, &poly->col[poly->num - 1].color);
        draw_color_lines(&tmp, 2, flags, depth);
        return;
    }
    load_screen_space_matrix();
    tex = flags & 8;
    if (tex) {
        if (flags & 4) {
            setup_blended_textured_draw();
        } else {
            setup_opaque_textured_draw();
        }
    } else if (flags & 4) {
        setup_blended_color_draw();
    } else {
        setup_opaque_color_draw();
    }
    GXBegin(GX_TRIANGLEFAN, GX_VTXFMT4, count);
    pts = poly->p;
    cols = poly->col;
    for (i = 0; i < count; pts++, cols++, i++) {
        gx_write_f32x3(pts->x * depth, pts->y * depth, depth);
        gx_write_u32(cols->color);
        if (tex) {
            gx_write_f32x2((f32)cols->tex.u / 255.0f, (f32)cols->tex.v / 255.0f);
        }
    }
    draw_2d_stub();
}

void draw_strip_swap_color(NJS_POINT2COL *poly, s32 count, s32 flags, f32 scale) {
    s32 i;
    u32 x;
    NJS_COLOR *p;
    if (!(flags & 2)) {
        draw_polygon_2d(poly, count, flags, scale);
        return;
    }
    p = poly->col;
    for (i = 0; i < count; i++) {
        x = p->color;
        p->color = (x << 8) | (x >> 24);
        p++;
    }
    draw_polygon_2d(poly, count, flags, scale);
    {
        NJS_COLOR *q = poly->col;
        u32 y;
        for (i = 0; i < count; i++) {
            y = q->color;
            q->color = (y >> 8) | (y << 24);
            q++;
        }
    }
}

void set_line_width(int a0) {
    current_line_width = a0;
}

void reset_line_width(void) {
    current_line_width = 12;
}

void draw_line_list(NJS_POINT3COL *l, s32 count, u32 flags) {
    Vec *p;
    u32 *c;
    load_camera_view_matrix();
    if (flags & 4) {
        setup_blended_color_draw();
    } else {
        setup_opaque_color_draw();
    }
    GXSetLineWidth((u8)current_line_width, GX_TO_ZERO);
    if (flags & 0x10) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT4, count * 2);
    } else {
        GXBegin(GX_LINES, GX_VTXFMT4, count * 2);
    }
    p = l->p;
    c = l->col;
    while (count > 0) {
        gx_write_f32x3(p->x, p->y, p->z);
        gx_write_u32((*c << 8) | (*c >> 24));
        c++;
        p++;
        gx_write_f32x3(p->x, p->y, p->z);
        gx_write_u32((*c << 8) | (*c >> 24));
        if (!(flags & 0x10)) {
            p++;
            c++;
        }
        count--;
    }
    draw_2d_stub();
    reset_line_width();
}

void draw_color_lines(NJS_POINT2COL *l, s32 count, s32 flags, f32 scale) {
    u32 c;
    load_screen_space_matrix();
    if (flags & 4) {
        setup_blended_color_draw();
    } else {
        setup_opaque_color_draw();
    }
    GXSetLineWidth(0xC, GX_TO_ZERO);
    if (flags & 0x10) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT4, count);
    } else {
        GXBegin(GX_LINES, GX_VTXFMT4, count);
    }
    while (count > 0) {
        count--;
        gx_write_f32x3(scale * l->p[count].x, scale * l->p[count].y, scale);
        c = l->col[count].color;
        gx_write_u32((c << 8) | (c >> 24));
    }
    draw_2d_stub();
}

void draw_window_vertices(NJS_TEXTURE_VTX *vertices, s32 count, u32 surface_id, s32 blended) {
    select_texture_by_surface_id(surface_id);
    draw_screen_textured_strip(vertices, count, blended);
}

void camera_renderer_setup_nop(NJS_CAMERA *camera, s32 angle) {}

void set_screen_center(f32 x, f32 y) {
    viewport_scissor_origin_x = x;
    camera_viewport_center_y = y;
}

void set_viewport_scissor(int mode, const TileRect *r) {
    f32 adj;
    f32 x;
    f32 y;
    f32 ox;
    f32 w;
    f32 h;
    f32 oy;
#ifndef __MWERKS__
    // The game leaves adj unset when the centre is above 240 (the upper views of a split screen).
    adj = 0.0f;
#endif
    if (mode == 2) {
        x = 32.0f * r->x0;
        y = 32.0f * r->y0;
        w = 32.0f * (r->x1 - r->x0);
        h = 32.0f * (1.0f + (r->y1 - r->y0));
        if (h >= 480.0f) {
            h = 480.0f;
        }
        if (w >= 640.0f) {
            w = 640.0f;
        }
        ox = viewport_scissor_origin_x - 320.0f;
        oy = camera_viewport_center_y - 240.0f;
        if (oy >= 0.0f) {
            adj = -oy;
            oy = 0.0f;
        }
        GXSetScissor(x - ox, y + adj, w, h - oy);
    } else {
        GXSetScissor(0, 0, 640, 480);
    }
}

void draw_shadow_quad(NJS_SPRITE *sprite, s32 frame, s32 flags) {
    ParticleStripVertex v[4];
    f32 ey, ex, cx, cy, z;
    f32 u0, v0, u1, v1;

    set_texture_list(sprite->tlist);
    set_texture_num(sprite->tanim->texid);
    u0 = 0.01f;
    u1 = 0.99f;
    v0 = u0;
    v1 = u1;
    if (flags & 4) {
        u0 = u1;
        u1 = v0;
    }
    if (flags & 8) {
        v0 = 0.99f;
        v1 = 0.01f;
    }
    cx = sprite->p.x + 0.5f * (f32)sprite->tanim->sx;
    cy = sprite->p.y + 0.5f * (f32)sprite->tanim->sy;
    ex = 0.5f * (f32)sprite->tanim->sx - (f32)sprite->tanim->cx;
    ey = 0.5f * (f32)sprite->tanim->sy - (f32)sprite->tanim->cy;
    v[0].x = cx - ex;
    v[0].y = cy - ey;
    v[1].x = cx - ex;
    v[1].y = cy + ey;
    v[2].x = cx + ex;
    v[2].y = cy - ey;
    v[3].x = cx + ex;
    v[3].y = cy + ey;
    v[0].u = u0;
    v[0].v = v0;
    v[1].u = u0;
    v[1].v = v1;
    v[2].u = u1;
    v[2].v = v0;
    v[3].u = u1;
    v[3].v = v1;
    z = sprite->p.z;
    v[0].z = z;
    v[0].color = 0xFF000000;
    v[1].z = z;
    v[1].color = 0xFF000000;
    v[2].z = z;
    v[2].color = 0xFF000000;
    v[3].z = z;
    v[3].color = 0xFF000000;
    draw_particle_strip(v, 4, 1);
}

void draw_with_camera(NJS_SPRITE *sprite, s32 frame_index, s32 flags, f32 depth) {
    TCameraCtrl::restore_full_screen_view();
    draw_screen_sprite(sprite, frame_index, flags, depth);
    TCameraCtrl::restore_saved_view();
}

void set_copy_clear_color_argb(u32 argb, s32, s32) {
    GXColor c;
    c.a = argb >> 24;
    c.r = argb >> 16;
    c.g = argb >> 8;
    c.b = argb;
    GXSetCopyClear(c, GX_MAX_Z24);
}

void end_effect_render() {
    enable_scene_fog();
    apply_scene_fog();
}

void begin_effect_render() {
    disable_scene_fog();
    apply_scene_fog();
}

void render_matrix_chain(NJS_OBJECT *model) {
    Mtx34 normal_matrix;
    Mtx34 inverse;
    NJS_OBJECT *node;

    node = model;
    do {
        push_matrix();
        compose_motion_node_matrix(node);
        if (model_node_callback != NULL) {
            model_node_callback(node);
        }
        if ((node->model != NULL) && !(node->evalflags & NJD_EVAL_HIDE)) {
            GXLoadPosMtxImm(*current_matrix, GX_PNMTX0);
            PSMTXInverse(*current_matrix, inverse);
            PSMTXTranspose(inverse, normal_matrix);
            GXLoadNrmMtxImm(normal_matrix, GX_PNMTX0);
            model_draw_context->draw(node->model);
        }
        if (node->child != NULL) {
            render_matrix_chain(node->child);
        }
        pop_matrix();
        node = node->sibling;
    } while (node != NULL);
}

void draw_ginja_motion(NJS_OBJECT *model, NJS_MOTION *motion, f32 frame) {
    bind_motion_context(motion, frame);
    model_draw_context->draw = draw_ginja_model_lists;
    prepare_ginja_model();
    render_matrix_chain(model);
    end_ginja_model_draw();
}

void render_model_tree(NJS_OBJECT *model) {
    Mtx34 normal_matrix;
    Mtx34 inverse;
    NJS_OBJECT *node;

    node = model;
    do {
        push_matrix();
        apply_motion_node_transform(node);
        if (model_node_callback != NULL) {
            model_node_callback(node);
        }
        if ((node->model != NULL) && !(node->evalflags & NJD_EVAL_HIDE)) {
            GXLoadPosMtxImm(*current_matrix, GX_PNMTX0);
            PSMTXInverse(*current_matrix, inverse);
            PSMTXTranspose(inverse, normal_matrix);
            GXLoadNrmMtxImm(normal_matrix, GX_PNMTX0);
            model_draw_context->draw(node->model);
        }
        if (node->child != NULL) {
            render_model_tree(node->child);
        }
        pop_matrix();
        node = node->sibling;
    } while (node != NULL);
}

void draw_ginja_motion_link(NJS_OBJECT *model, NJS_MOTION_LINK *link, f32 frame) {
    bind_motion_blend_channels(link, frame);
    ModelDrawContext *g = model_draw_context;
    g->draw = draw_ginja_model_lists;
    prepare_ginja_model();
    render_model_tree(model);
    end_ginja_model_draw();
}
