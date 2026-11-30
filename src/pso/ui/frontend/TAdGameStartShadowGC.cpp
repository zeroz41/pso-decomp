#include "pso/ui/frontend/TAdGameStartShadowGC.h"

#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/ending/TObjOnlineEndingHexLine.h"
#include "pso/ui/window/ScreenQuadDraw.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/render/TextureState.h"
#include "pso/system/ArrayCount.h"

const char *TAdGameStartShadowGC::name = "TAdGameStartShadowGC";
NJS_TEXLIST *TAdGameStartShadowGC::texture_list;

void TAdGameStartShadowGC::draw_band() {
    u32 i;
    begin_screen_draw(1);
    set_texture_list(TAdGameStartShadowGC::texture_list);
    set_draw_texture_and_color(0, m_color);
    for (i = 0; i < ARRAY_COUNT(m_quads); i++) {
        draw_textured_quad_at_depth(&m_quads[i].x0, 0.74f);
    }
    end_screen_draw();
}

void TAdGameStartShadowGC::render() { if (TMainTask::get_render_pass() != 1) { draw_band(); } }

void TAdGameStartShadowGC::run_task() {
    s32 frame;
    s32 alpha;
    s32 faded;

    m_frame = (m_frame + 1);
    frame = m_frame;
    if (frame < 0xA) {
        m_alpha = (m_alpha + 0x19);
        alpha = m_alpha;
        if (alpha > 0xFF) {
            alpha = 0xFF;
        }
        m_alpha = alpha;
    } else if (frame > 0x1C) {
        m_alpha = (m_alpha - 0x19);
        faded = m_alpha;
        if (faded < 0) {
            faded = 0;
        }
        m_alpha = faded;
    }
    m_color = (s32) ((m_alpha << 0x18) | 0xFF0000 | 0xFFFF);
}
TAdGameStartShadowGC::~TAdGameStartShadowGC() {}
TAdGameStartShadowGC::TAdGameStartShadowGC(TObject *parent) : TObject(parent) {
    TAdGameStartShadowGC *self = this;
    u32 i;
    self->m_name = TAdGameStartShadowGC::name;
    self->m_color = -1;
    self->m_alpha = 0;
    self->m_frame = -1;
    TAdGameStartShadowGC::texture_list = get_multiplay_texture_list();
    for (i = 0; i < ARRAY_COUNT(self->m_quads); i++) {
        self->m_quads[i].x0 = 128.0f * (f32)i;
        self->m_quads[i].x1 = 128.0f + self->m_quads[i].x0;
        self->m_quads[i].y0 = 190.0f;
        self->m_quads[i].y1 = 128.0f + self->m_quads[i].y0;
    }
    self->m_quads[0].u0 = 0.0f;
    self->m_quads[0].v0 = 0.75f;
    self->m_quads[0].u1 = 0.25f;
    self->m_quads[0].v1 = 1.0f;
    for (i = 1; i < 4; i++) {
        self->m_quads[i].u0 = 0.25f;
        self->m_quads[i].v0 = 0.75f;
        self->m_quads[i].u1 = 0.5f;
        self->m_quads[i].v1 = 1.0f;
    }
    self->m_quads[4].u0 = 0.5f;
    self->m_quads[4].v0 = 0.75f;
    self->m_quads[4].u1 = 0.75f;
    self->m_quads[4].v1 = 1.0f;
}
