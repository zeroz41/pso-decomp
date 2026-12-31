#include "types.h"
#include "pso/ui/frontend/TitleBackground.h"
#include "pso/ui/frontend/TTitleBack.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/TitleTextureResources.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/player/TObjPlayer.h"
#include "pso/render/render_util.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include <ginja/AngleLookup.h>
#include "ArrayCount.h"
#include "fused.h"

int lobby_global_flags;

static const f32 ring_offsets[3][2] = { { -137.0f, -79.0f }, { 137.0f, -79.0f }, { 0.0f, 156.0f } };
static const f32 ring_center[2] = { 320.0f, 220.0f };

void load_title_background_resources() {}

void free_title_background_resources() {}

void set_global_flags(s32 global_flags) {
    lobby_global_flags |= global_flags;
}

void clear_lobby_global_flags(void) {
    lobby_global_flags = 0;
}

void free_lobby_global_flags() {}

// The original leaves frame unset: it starts with the word the object heap's block held. On the console that word is
// negative, so the pulse and the rings' flash, drawn while frame % 300 is near 150, do not show. Elsewhere it is set so.
TTitleBack::TTitleBack(TTitle *scene) : TObject((TObject *)scene) {
    this->scene = scene;
#ifndef __MWERKS__
    frame = (s32)0x80000000;
#endif
}

TTitleBack::~TTitleBack() {}

void TTitleBack::run_task() {
    frame++;
}

void TTitleBack::render() {
    if (TMainTask::get_render_pass() != 0) {
        begin_effect_render();
        TCameraCtrl::restore_full_screen_view();
        render_logo_with_default(get_title_texture_list(), 13, -1, -150.0f);
        draw_title_background_pulse(-140.0f, frame);
        draw_title_background_layer(get_title_texture_list(), 3, -1, -130.0f);
        draw_title_rings(-120.0f, frame);
        TCameraCtrl::restore_saved_view();
        end_effect_render();
    }
}

void TTitleBack::draw_title_rings(f32 depth, s32 frame) {
    TitleQuad q;
    f32 pos[2];
    s32 angle;
    s32 i;
    u32 color;

    if (lobby_global_flags & 2) {
        angle = (s32)((frame << 16) / 450.0f);
    } else {
        angle = (u32)(frame << 16) / 900;
    }
    if (lobby_global_flags & 1) {
        angle = -angle;
    }
    color = calc_pulse_flash_color(0, 0x58, 0x73, frame, 300, 150, 165, 180);
    q.ux = 0.0f;
    q.vx = 0.0f;
    set_additive_blend();
    begin_screen_draw(1);
    bind_title_texture_list();
    set_draw_texture_and_color(11, color);
    q.u = 0.0f;
    q.v = 0.0f;
    q.uw = 0.83984375f;
    q.vh = 0.83984375f;
    q.z = -1.0f / depth;
    rotate_title_background_quad(&q, const_cast<f32 *>(ring_center), -angle, 430.0f);
    draw_rotated_quad(&q.x);
    set_draw_texture_and_color(12, color);
    q.u = 0.0f;
    q.v = 0.0f;
    q.uw = 0.34765625f;
    q.vh = 0.34765625f;
    q.z = -1.0f / (1.0f + depth);
    rotate_title_background_quad(&q, const_cast<f32 *>(ring_center), angle, 178.0f);
    draw_rotated_quad(&q.x);
    q.u = 0.349609375f;
    q.v = 0.0f;
    q.uw = 0.203125f;
    q.vh = 0.203125f;
    for (i = 0; i < ARRAY_COUNT(ring_offsets); i++) {
        pos[0] = __fmadds(ring_offsets[i][1], sin_table_lookup(angle),
                          __fnmsubs(ring_offsets[i][0], cos_table_lookup(angle), ring_center[0]));
        pos[1] = __fmadds(ring_offsets[i][1], cos_table_lookup(angle),
                          __fmadds(ring_offsets[i][0], sin_table_lookup(angle), ring_center[1]));
        q.z = -1.0f / (2.0f + depth);
        rotate_title_background_quad(&q, pos, -angle * 2, 104.0f);
        draw_rotated_quad(&q.x);
    }
    end_screen_draw();
    set_default_alpha_blend();
}

void TTitleBack::rotate_title_background_quad(TitleQuad *q, f32 *center, s32 angle, f32 radius) {
    f32 sin_r = radius * sin_table_lookup(angle);
    f32 cos_r = radius * cos_table_lookup(angle);
    q->x = __fmadds(0.5f, sin_r - cos_r, center[0]);
    q->y = __fnmsubs(0.5f, sin_r + cos_r, center[1]);
    q->bx = cos_r;
    q->by = sin_r;
    q->cx = -sin_r;
    q->cy = cos_r;
}

#pragma push
#pragma fp_contract on

void TTitleBack::draw_title_background_pulse(f32 depth, s32 frame) {
    TitlePulseQuad q;
    f32 t;
    u8 c;
    s32 n = frame % 300;
    if (n >= 150 && n <= 170) {
        t = (n - 150) / 20.0f;
        set_additive_blend();
        begin_screen_draw(1);
        bind_title_texture_list();
        c = (s32)(255.0f * FUSED_ADD_MUL(1.0f, -1.0f, t));
        set_draw_texture_and_color(12, 0xFF000000 | (c << 16) | (c << 8) | c);
        q.x0 = 320.0f - 0.5f * (128.0f * (4.2f * t));
        q.y0 = 200.0f - 0.5f * (128.0f * (4.2f * t));
        q.x1 = 320.0f + 0.5f * (128.0f * (4.2f * t));
        q.y1 = 200.0f + 0.5f * (128.0f * (4.2f * t));
        q.u0 = 0.57421875f;
        q.v0 = 0.0f;
        q.u1 = 0.82421875f;
        q.v1 = 0.25f;
        draw_textured_quad_at_depth((f32 *)&q, -1.0f / depth);
        end_screen_draw();
        set_default_alpha_blend();
    }
}

#pragma pop
