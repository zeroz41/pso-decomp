#include "pso/ui/frontend/TAdGameStartSubGC.h"

#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include "pso/player/TObjPlayer.h"
#include "pso/object/ending/TObjOnlineEndingHexLine.h"
#include "pso/system/vector.h"
#include <ginja/GinjaMaterialState.h>
#include <ginja/ModelDrawContext.h>
#include <ginja/ScreenQuadDraw.h>
#include "fused.h"

__declspec(section ".rodata") extern const char TAdGameStartSubGC_class_name_string[] = "TAdGameStartSubGC";
extern const char *game_start_sub_class_name[2];

NJS_TEXLIST *game_start_player_instance;

TAdGameStartSubGC::TAdGameStartSubGC(TObject *parent, GameStartLetterLayout *layout) : TObject(parent) {
    s32 color;
    m_name = game_start_sub_class_name[0];
    m_cell = layout->cell;
    copy_vec2(&m_origin, &layout->x);
    color = layout->color;
    m_color = color;
    m_frame = -1;
    m_scale_x = 3.0f;
    m_scale_y = 3.0f;
    m_alpha = 0xFF;
    game_start_player_instance = get_multiplay_texture_list();
    m_rest.x0 = __fmadds(64.0f, (f32)m_cell, m_origin.x);
    m_rest.y0 = m_origin.y;
    m_rest.x1 = __fmadds(64.0f, m_cell + 1, m_origin.x);
    m_rest.y1 = 128.0f + m_origin.y;
    m_center_x = __fmadds(0.5f, m_rest.x1 - m_rest.x0, m_rest.x0);
    m_center_y = __fmadds(0.5f, m_rest.y1 - m_rest.y0, m_rest.y0);
    m_quad.u0 = 64.0f * (f32)m_cell / 512.0f;
    m_quad.v0 = 0.0f;
    m_quad.u1 = __fmsubs(64.0f, m_cell + 1, 1.0f) / 512.0f;
    m_quad.v1 = 0.25f;
}

TAdGameStartSubGC::~TAdGameStartSubGC() {}

#pragma push
#pragma fp_contract on

void TAdGameStartSubGC::run_task() {
    f32 center;
    s32 frame;
    s32 alpha;
    m_frame = (m_frame + 1);
    frame = m_frame;
    if (frame < 4) {
        m_scale_x = (f32)FUSED_SUB_MUL(3.0f, 0.6666667f, (f32)frame);
        m_scale_y = (f32)__fnmsubs(0.6666667f, (f32)m_frame, 3.0f);
    } else if (frame > 28) {
        m_scale_x = (f32)FUSED_SUB_MUL(1.0f, -0.6666667f, frame - 29);
        m_scale_y = (f32)__fnmsubs(-0.6666667f, m_frame - 29, 1.0f);
        if ((s32)m_frame > 29) {
            m_alpha = (m_alpha - 0x55);
        }
        alpha = m_alpha;
        if (alpha < 0) {
            alpha = 0;
        }
        m_alpha = alpha;
    }
    center = m_center_x;
    m_quad.x0 = (f32)__fmadds(m_scale_x, m_rest.x0 - center, center);
    center = m_center_y;
    m_quad.y0 = (f32)__fmadds(m_scale_y, m_rest.y0 - center, center);
    center = m_center_x;
    m_quad.x1 = (f32)__fmadds(m_scale_x, m_rest.x1 - center, center);
    center = m_center_y;
    m_quad.y1 = (f32)__fmadds(m_scale_y, m_rest.y1 - center, center);
}

#pragma pop

void TAdGameStartSubGC::render() {
    if (TMainTask::get_render_pass() != 1) {
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 10);
        draw_background();
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 6);
    }
}

#pragma push
#pragma fp_contract on

void TAdGameStartSubGC::draw_background() {
    begin_screen_draw(1);
    set_texture_list(game_start_player_instance);
    set_draw_texture_and_color(0, ((m_alpha << 24) | 0xFF0000 | 0xFFFF));
    draw_textured_quad_at_depth(&m_quad.x0, FUSED_MUL_ADD(0.01f, (f32)m_cell, 0.8f));
    end_screen_draw();
}

#pragma pop

const char *game_start_sub_class_name[2] = { TAdGameStartSubGC_class_name_string, 0 };
