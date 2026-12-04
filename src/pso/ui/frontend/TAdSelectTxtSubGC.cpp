#include "types.h"
#include "pso/object/TObjControl.h"
#include "pso/ui/frontend/TAdSelectTxtSubGC.h"
#include "pso/ui/frontend/TAdSelectTxtGC.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include "pso/npc/TObjNpcHosa.h"
#include <ginja/ModelDrawContext.h>
#include "pso/system/task/TMainTask.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/system/task/TObject.h"
#include "pso/system/vector.h"
#include "fused.h"

const char *ad_select_txt_sub_gc_class_name = "TAdSelectTxtSubGC";
NJS_TEXLIST *status_disp_texture_handle;

NJS_TEXLIST *get_select_text_texture_handle(void) {
    return ad_select_text_texture_handle;
}

TAdSelectTxtSubGC::TAdSelectTxtSubGC(TObject *parent, TAdSelectTxtEntry *entry) : TObject(parent) {
    TAdSelectTxtSubGC *self = this;
    self->m_name = ad_select_txt_sub_gc_class_name;
    self->m_row = entry->value;
    self->m_column = entry->index;
    copy_vec2(&self->m_origin, entry->position);
    self->m_color = entry->text_id;
    self->m_frame = -1;
    self->m_scale_x = 2.0f;
    self->m_scale_y = 2.0f;
    status_disp_texture_handle = get_select_text_texture_handle();
    self->m_texture = self->m_row > 8;
    self->m_row -= (self->m_row > 8) ? 9 : 0;
    self->m_rest.x0 = __fmadds(32.0f, (f32)self->m_column, self->m_origin.x);
    self->m_rest.y0 = self->m_origin.y;
    self->m_rest.x1 = __fmadds(32.0f, self->m_column + 1, self->m_origin.x);
    self->m_rest.y1 = 27.0f + self->m_origin.y;
    self->m_center_x = __fmadds(0.5f, self->m_rest.x1 - self->m_rest.x0, self->m_rest.x0);
    self->m_center_y = __fmadds(0.5f, self->m_rest.y1 - self->m_rest.y0, self->m_rest.y0);
    self->m_quad.u0 = (32.0f * (f32)self->m_column) / 256.0f;
    self->m_quad.v0 = (28.0f * (f32)self->m_row) / 256.0f;
    self->m_quad.u1 = __fmsubs(32.0f, self->m_column + 1, 1.0f) / 256.0f;
    self->m_quad.v1 = __fmsubs(28.0f, self->m_row + 1, 1.0f) / 256.0f;
}

TAdSelectTxtSubGC::~TAdSelectTxtSubGC() {}

#pragma push
#pragma fp_contract on

void TAdSelectTxtSubGC::run_task() {
    f32 center;
    s32 frame;
    frame = m_frame;
    if (frame < 5) {
        m_frame = frame + 1;
    }
    m_scale_x = FUSED_SUB_MUL(2.0f, 0.2f, (f32)m_frame);
    m_scale_y = __fnmsubs(0.2f, (f32)m_frame, 2.0f);
    center = m_center_x;
    m_quad.x0 = __fmadds(m_scale_x, m_rest.x0 - center, center);
    center = m_center_y;
    m_quad.y0 = __fmadds(m_scale_y, m_rest.y0 - center, center);
    center = m_center_x;
    m_quad.x1 = __fmadds(m_scale_x, m_rest.x1 - center, center);
    center = m_center_y;
    m_quad.y1 = __fmadds(m_scale_y, m_rest.y1 - center, center);
}

#pragma pop

void TAdSelectTxtSubGC::render() {
    if (TMainTask::get_render_pass() != 1) {
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 10);
        render_status();
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 6);
    }
}

void TAdSelectTxtSubGC::render_status() {
    begin_screen_draw(1);
    set_texture_list(status_disp_texture_handle);
    set_draw_texture_and_color(m_texture, m_color);
    draw_textured_quad_at_depth(&m_quad.x0, 0.25f);
    end_screen_draw();
}
