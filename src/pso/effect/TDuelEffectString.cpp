#include "pso/ui/window/TWindowBase.h"
#include <math.h>
#include "types.h"
#include "pso/effect/TDuelEffectString.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/ScreenQuadDraw.h>
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/render/render_util.h"
#include "pso/system/task/TObject.h"
#include "pso/effect/sprite/TQuadSprite.h"
#include "fused.h"

const char *TDuelEffectString::class_name = "TDuelEffectString";

extern const DuelEffectQuad duel_start_banner_layout = { -96.0f, -24.0f, 192.0f, 48.0f, 64.0f, 133.0f };
extern const DuelEffectQuad duel_end_banner_layout[2] = {
    { -121.0f, -24.0f, 192.0f, 48.0f, 64.0f, 85.0f },
    { 37.0f, -24.0f, 192.0f, 48.0f, 64.0f, 181.0f },
};

f32 pow(f32 x, f32 y) {
    return (f32)pow((f64)x, (f64)y);
}

TDuelEffectString::TDuelEffectString(TObject *parent, f32 *screen_pos, s32 banner_kind) : TObject(parent) {
    m_name = class_name;
    pos[0] = screen_pos[0];
    pos[1] = screen_pos[1];
    kind = banner_kind;
    timer = 0;
}

TDuelEffectString::~TDuelEffectString() {}

void TDuelEffectString::run_task() {
    timer++;
    if (timer >= 30.0f) {
        queue_destruction();
    }
}

#pragma push
#pragma opt_common_subs off
#pragma opt_propagation off

void TDuelEffectString::render() {
    f32 scale;
    f32 alpha;
    s32 color;

    calc_scale_and_alpha(&scale, &alpha, timer);
    color = (u32)(4278190080.0f * alpha) | 0xFF0000 | 0xFFFF;
    set_additive_blend();
    begin_screen_draw(1);
    set_texture_list(hud_texlist);
    set_draw_texture_and_color(6, color);
    switch (kind) {
    case DUEL_BANNER_START:
        render_start_banner(scale);
        break;
    case DUEL_BANNER_END:
        render_end_banner(scale);
        break;
    }
    end_screen_draw();
    set_default_alpha_blend();
}

#pragma pop

#pragma push
#pragma fp_contract on

void TDuelEffectString::calc_scale_and_alpha(f32 *scale, f32 *alpha, s32 time) {
    if (time < 10) {
        *scale = FUSED_SUB_MUL(2.5f, 1.5f, ((f32)time / 10.0f));
    } else {
        *scale = FUSED_ADD_MUL(1.0f, 0.2f, ((time - 10) / 20.0f));
    }
    if (time < 5) {
        *alpha = (f32)(time / 5);
        return;
    }
    *alpha = 1.0f - ((time - 5) / 25.0f);
}

#pragma pop

void TDuelEffectString::render_start_banner(f32 scale) {
    draw_layout_quad(&duel_start_banner_layout, scale);
}

void TDuelEffectString::render_end_banner(f32 scale) {
    s32 i;
    for (i = 0; i < 2; i++) {
        draw_layout_quad(&duel_end_banner_layout[i], scale);
    }
}

void TDuelEffectString::draw_layout_quad(const DuelEffectQuad *quad, f32 scale) {
    QuadSpriteRect rect;
    f32 depth;

    depth = -1.0f / TWindowCtrlMain::get_scale(TCameraCtrl::get_camera_no());
    rect.x0 = __fmadds(quad->x, scale, pos[0]);
    rect.y0 = __fmadds(quad->y, scale, pos[1]);
    rect.x1 = __fmadds(scale, quad->x + quad->w, pos[0]);
    rect.y1 = __fmadds(scale, quad->y + quad->h, pos[1]);
    rect.u0 = quad->u;
    rect.v0 = quad->v;
    rect.u1 = quad->u + quad->w;
    rect.v1 = quad->v + quad->h;
    rect.u0 *= 0.00390625f;
    rect.v0 *= 0.00390625f;
    rect.u1 *= 0.00390625f;
    rect.v1 *= 0.00390625f;
    draw_textured_quad_at_depth(&rect.x0, depth);
}
