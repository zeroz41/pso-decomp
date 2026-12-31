#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowEffectLight.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/render/render_util.h"
#include "pso/ui/window/WindowDrawContext.h"

#include "types.h"
#include "clib/fp_convert.h"
#include "pso/effect/particle/TParticleCtrl.h"
#include "pso/ui/window/TWindowKeyBoardSoft.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/vector.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include <ginja/ScreenQuadDraw.h>
#include "fused.h"
#include "pso/system/scene/OfflineGameScene.h"

const char *TWindowEffectLight::class_name = "TWindowEffectLight";

TWindowEffectLight *TWindowEffectLight::create(NJS_POINT2 *position, s16 effect_kind, u32 player_id) {
    return new TWindowEffectLight(position, effect_kind, player_id);
}

TWindowEffectLight::TWindowEffectLight(NJS_POINT2 *position, s16 kind, u32 id) : TObject(tl_window) {
    this->m_name = class_name;
    this->position = *position;
    WindowDrawContext::adjust_pos_for_split_screen(&this->position, TCameraCtrl::get_split_screen_view_index(id));
    effect_kind = kind;
    age = -1;
    player_id = id;
}

TWindowEffectLight::~TWindowEffectLight() {}

void TWindowEffectLight::run_task() {
    if (++this->age >= 8) {
        queue_destruction();
    }
}

void TWindowEffectLight::render() {
    if (is_window_display_enabled() &&
        (!is_split_screen() ||
         ((s32)this->player_id == (s32)TCameraCtrl::get_nth_view_player_id(TCameraCtrl::get_camera_no())))) {
        begin_effect_render();
        TCameraCtrl::restore_full_screen_view();
        set_additive_blend();
        begin_screen_draw(1);
        set_texture_list(hud_texlist);
        {
            switch (this->effect_kind) {
            case KIND_GREEN_OUTLINE:
                draw_outline_quad(0xAA0E);
                break;
            case KIND_RED_OUTLINE:
                draw_outline_quad(0xFF2417);
                break;
            case KIND_WHITE_OUTLINE:
                draw_outline_quad(0xFFFFFF);
                break;
            case KIND_KEY_1_COLUMN:
                draw_capped_bar(20.0f);
                break;
            case KIND_KEY_2_COLUMNS:
                draw_capped_bar(39.0f);
                break;
            case KIND_KEY_4_COLUMNS:
                draw_capped_bar(77.0f);
                break;
            case KIND_KEY_10_COLUMNS:
                draw_capped_bar(191.0f);
                break;
            }
        }
        end_screen_draw();
        set_default_alpha_blend();
        TCameraCtrl::restore_saved_view();
        end_effect_render();
    }
}

void TWindowEffectLight::draw_outline_quad(s32 color) {
    TexturedQuad q;
    f32 s;
    f32 w;
    f32 h;
    color |= this->calc_alpha();
    s = this->calc_scale();
    if (TCameraCtrl::get_camera_view_count() <= 2 && TCameraCtrl::get_camera_view_count() == 2) {
        s *= 0.7f;
    }
    set_draw_texture_and_color(2, color);
    q.x0 = position.x - 25.0f * s;
    q.y0 = position.y - 21.5f * s;
    q.x1 = position.x + 25.0f * s;
    q.y1 = position.y + 21.5f * s;
    q.u0 = 0.79296875f;
    q.v0 = 0.60546875f;
    q.u1 = 0.98828125f;
    q.v1 = 0.7734375f;
    draw_textured_quad_at_depth(&q.x0, 0.5f);
}

void TWindowEffectLight::draw_capped_bar(f32 width) {
    TexturedQuad q;
    f32 h;
    f32 dx;
    s32 color = this->calc_alpha() | 0xFFFFFF;
    f32 s = this->calc_scale();
    set_draw_texture_and_color(2, color);
    dx = 0.5f * (width - 20.0f);
    h = 10.0f * s;

    q.x0 = position.x - dx - h;
    q.y0 = position.y - h;
    q.x1 = position.x - dx;
    q.y1 = position.y + h;
    q.u0 = 0.9140625f;
    q.v0 = 0.5f;
    q.u1 = 0.953125f;
    q.v1 = 0.578125f;
    draw_textured_quad_at_depth(&q.x0, 0.5f);

    q.x0 = position.x + dx;
    q.y0 = position.y - h;
    q.x1 = q.x0 + h;
    q.y1 = position.y + h;
    q.u0 = 0.953125f;
    q.v0 = 0.5f;
    q.u1 = 0.9921875f;
    q.v1 = 0.578125f;
    draw_textured_quad_at_depth(&q.x0, 0.5f);

    if (width > 20.0f) {
        q.x0 = position.x - dx;
        q.y0 = position.y - h;
        q.x1 = position.x + dx;
        q.y1 = position.y + h;
        q.u0 = 0.953125f;
        q.v0 = 0.5f;
        q.u1 = 0.953125f;
        q.v1 = 0.578125f;
        draw_textured_quad_at_depth(&q.x0, 0.5f);
    }
}

u32 TWindowEffectLight::calc_alpha() {
    s16 frame = this->age;
    return (u32)(4278190080.0f * __fmadds(-1.0f * (f32)frame, 1.0f / 8.0f, 1.0f));
}

#pragma push
#pragma fp_contract on

f32 TWindowEffectLight::calc_scale() {
    s16 frame = this->age;
    return FUSED_DIV_ADD(0.5f * (f32)frame, 8.0f, 1.0f);
}

#pragma pop
