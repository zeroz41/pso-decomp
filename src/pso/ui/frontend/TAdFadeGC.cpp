#include "pso/render/NinjaUtil.h"
#include "pso/render/Draw2D.h"
#include "pso/render/ColorLineList.h"
#include "pso/ui/frontend/TAdFadeGC.h"

#include "types.h"
#include "pso/system/task/TObject.h"
#include <ginja/ModelDrawContext.h>

f32 fade_line_depth;
s8 fade_line_depth_ready;
extern const char TAdFadeGC_class_name_string[] = "TAdFadeGC";
const char *TAdFadeGC::name = TAdFadeGC_class_name_string;

TAdFadeGC::TAdFadeGC(TObject *parent, s32 mode) : TObject(parent) {
    m_name = name;
    elapsed_frames = -1;
    wipe_width = 0.0f;
    fade_mode = mode;
    start_fade(fade_mode);
}

TAdFadeGC::~TAdFadeGC() {}

void TAdFadeGC::start_fade(s32 mode) {
    switch (mode) {
    case MODE_WIPE:
        break;
    case MODE_TO_WHITE:
        opacity = 0.0f;
        fade_color = 0;
        opacity_step = 0.025f;
        break;
    case MODE_FROM_BLACK:
        opacity = 1.0f;
        fade_color = 0;
        opacity_step = -0.06666667f;
        break;
    }
}

void TAdFadeGC::run_task() {
    f32 new_opacity;
    if (all_parents_unqueued_for_destruction()) {
        elapsed_frames = (elapsed_frames + 1);
        switch (fade_mode) {
        case MODE_WIPE:
            wipe_width += 60.0f;
            wipe_width = (wipe_width > 640.0f) ? 640.0f : wipe_width;
            return;
        case MODE_TO_WHITE: {
            opacity += opacity_step;
            if (opacity > 1.0f) {
                opacity = 1.0f;
                queue_destruction();
                return;
            }
            fade_color = ((s32)(255.0f * (opacity)) << 24) | 0xFF0000 | 0xFFFF;
            return;
        }
        case MODE_FROM_BLACK: {
            opacity += opacity_step;
            new_opacity = opacity;
            if (new_opacity < 0.0f) {
                opacity = 0.0f;
                queue_destruction();
                return;
            }
            fade_color = (s32)(255.0f * new_opacity) << 24;
            break;
        }
        }
    }
}

void TAdFadeGC::render() {
    if (all_parents_unqueued_for_destruction()) {
        draw_fade();
    }
}

void TAdFadeGC::draw_fade() {
    NJS_POINT2 pos[4];
    NJS_POINT2COL d;
    NJS_COLOR col[4];
    u32 i;
    f32 y;
    f32 y2;
    u32 c;

    d.p = pos;
    d.col = col;
    d.tex = NULL;
    d.num = 4;
    switch (fade_mode) {
    case MODE_WIPE:
        set_color_blending_mode(0, 11);
        set_color_blending_mode(1, 4);
        for (i = 0; i < 120; i++) {
            d.p[0].x = 0.0f;
            y = 8.0f * (f32)i;
            d.p[0].y = y;
            d.col[0].color = 0x0FFFFFFF;
            d.p[1].x = wipe_width;
            d.p[1].y = y;
            d.col[1].color = 0xFFFFFFFF;
            d.p[2].x = 640.0f;
            y2 = 4.0f + y;
            d.p[2].y = y2;
            d.col[2].color = 0xFFFFFFFF;
            d.p[3].x = 640.0f - wipe_width;
            d.p[3].y = y2;
            d.col[3].color = 0xFFFFFFFF;
            if (fade_line_depth_ready == 0) {
                fade_line_depth_ready = 1;
                fade_line_depth = -1.0f;
            }
            draw_color_lines(&d, 4, 7, fade_line_depth);
        }
        set_color_blending_mode(0, 8);
        set_color_blending_mode(1, 6);
        break;
    case MODE_TO_WHITE:
    case MODE_FROM_BLACK:
        d.p[0].x = 0.0f;
        d.p[0].y = 0.0f;
        c = fade_color;
        d.col[0].color = (c << 8) | (c >> 24);
        d.p[1].x = 0.0f;
        d.p[1].y = 480.0f;
        c = fade_color;
        d.col[1].color = (c << 8) | (c >> 24);
        d.p[2].x = 640.0f;
        d.p[2].y = 480.0f;
        c = fade_color;
        d.col[2].color = (c << 8) | (c >> 24);
        d.p[3].x = 640.0f;
        d.p[3].y = 0.0f;
        c = fade_color;
        d.col[3].color = (c << 8) | (c >> 24);
        draw_polygon_2d(&d, 4, 7, -1.0f);
        break;
    }
}
