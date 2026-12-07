#include "pso/system/task/TMainTask.h"
#include "pso/render/ColorLineList.h"
#include "pso/ui/charcreate/TChCrEffFade.h"
#include "types.h"
#include "clib/fp_convert.h"
#include "pso/system/vector.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include <stddef.h>
#include "pso/system/NinjaTypes.h"
#include "pso/ui/charcreate/TObjCMMainMenu.h"
#include "ArrayCount.h"

const char *TChCrEffFade::class_name = "TChCrEffFade";

// inferred: the unit hexagon the cells are scaled from
static const NJS_POINT2 hexagon[7] = {
    { 0.5f, -0.865f }, { 1.0f, 0.0f },     { 0.5f, 0.865f }, { -0.5f, 0.865f },
    { -1.0f, 0.0f },   { -0.5f, -0.865f }, { 0.0f, 0.0f },
};
// The hexagon grid covers the 640x480 screen plus a 12-unit margin.
static const NJS_POINT2 grid_start = { -12.0f, -12.0f };
static const NJS_POINT2 grid_end = { 652.0f, 492.0f };

// The 640x480 screen corners the fade strip is drawn over.
NJS_POINT2 chcr_eff_fade_strip_rect[4] = {
    { 0.0f, 0.0f },
    { 640.0f, 0.0f },
    { 640.0f, 480.0f },
    { 0.0f, 480.0f },
};

TChCrEffFade *create_fade_effect(s32 duration, s32 mode) {
    return new TChCrEffFade(1, duration, mode);
}

TChCrEffFade *TObjCMMainMenu::create_fade(s32 duration, s32 mode) {
    return new TChCrEffFade(-1, duration, mode);
}

TChCrEffFade::TChCrEffFade(s32 new_step, s32 new_length, s32 unused) : TObject(tl_fade) {
    s32 len;
    s32 direction;
    m_name = TChCrEffFade::class_name;
    step = new_step;
    length = (new_length + 3);
    len = length;
    if (len < 4) {
        length = 4;
    } else if (len > 450) {
        length = 450;
    }
    direction = step;
    if (direction == 1) {
        frame = 0;
    } else if (direction == -1) {
        frame = (s32)length;
    } else {
        step = 1;
        frame = 0;
    }
    this->update_fade();
    mode = unused;
}

TChCrEffFade::~TChCrEffFade() {}

void TChCrEffFade::run_task() {
    s32 current;

    frame = (s32)(frame + step);
    update_fade();
    current = frame;
    if ((current <= 0) || (current >= (s32)length)) {
        queue_destruction();
    }
}

void TChCrEffFade::update_fade() {
    s32 current;

    current = frame;
    if (current <= 3) {
        alpha = 1.0f;
        return;
    }
    alpha = (f32)(1.0f - ((current - 3) / (f32)(length - 3)));
}

void TChCrEffFade::render() {
    f32 alpha_now;

    TCameraCtrl::restore_full_screen_view();
    switch (mode) {
    case 0:
        draw_fade_strip(alpha);
        break;
    case 1:
        draw_hexagon_grid(this, alpha);
        alpha_now = alpha;
        draw_fade_strip(alpha_now * alpha_now);
        break;
    }
    TCameraCtrl::restore_saved_view();
}

void TChCrEffFade::draw_fade_strip(f32 alpha) {
    FadeStrip strip;
    u32 color;
    color = (u32)(255.0f * alpha) << 24;
    strip.colors[3].color = color;
    strip.colors[2].color = color;
    strip.colors[1].color = color;
    strip.colors[0].color = color;
    strip.col = strip.colors;
    strip.tex = NULL;
    strip.num = 4;
    strip.p = chcr_eff_fade_strip_rect;
    draw_strip_swap_color(&strip, 4, 6, -1.5f);
}

void draw_hexagon_grid(void *context, f32 scale) {
    NJS_POINT2 p;
    f32 s = 12.0f * scale;
    s32 odd = 1;
    copy_vec2(&p, const_cast<NJS_POINT2 *>(&grid_start));
    for (; p.y < grid_end.y; p.y += 10.38f) {
        p.x = grid_start.x;
        if (odd == 0) {
            p.x += -18.0f;
        }
        for (; p.x < grid_end.x; p.x += 36.0f) {
            draw_hexagon(context, &p, 0, s, scale);
        }
        odd ^= 1;
    }
}

void draw_hexagon(void *context, NJS_POINT2 *center, u32 color, f32 scale, f32 alpha) {
    NJS_POINT2COL prim;
    NJS_COLOR colors[6];
    NJS_POINT2 pts[6];
    s32 i;
    u32 c;
    for (i = 0; i < ARRAY_COUNT(pts); i++) {
        pts[i].x = __fmadds(scale, hexagon[i].x, center->x);
        pts[i].y = __fmadds(scale, hexagon[i].y, center->y);
    }
    c = (color & 0x00FFFFFF) | ((u32)(255.0f * alpha) << 24);
    for (i = 0; i < ARRAY_COUNT(colors); i++) {
        colors[i].color = c;
    }
    prim.col = colors;
    prim.tex = NULL;
    prim.num = 6;
    prim.p = pts;
    draw_strip_swap_color(&prim, 6, 6, -1.5f);
}
