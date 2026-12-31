#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/charcreate/TChCrTagPlBack.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/UISprite.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/vector.h"

const char *TChCrTagPlBack::name = "TChCrTagPlBack";

extern const NJS_POINT2 tag_back_top_left;
extern const NJS_POINT2 tag_back_top_right;
extern const NJS_POINT2 tag_back_bottom_left;
extern const NJS_POINT2 tag_back_bottom_right;
extern const NJS_POINT2 tag_back_scale;
extern const NJS_POINT2 tag_back_inner_top;
extern const NJS_POINT2 tag_back_inner_bottom;
extern const NJS_POINT2 tag_back_origin;

TChCrTagPlBack *TChCrTagPlBack::create_default() {
    return create(0);
}

TChCrTagPlBack *TChCrTagPlBack::create(s32 index) {
    return new TChCrTagPlBack(tl_03, index);
}

TChCrTagPlBack::TChCrTagPlBack(TObject *parent, s32 index) : TChCrTag(parent, index) {
    m_name = name;
    m_fade_in_step = 0.06666667f;
    m_fade_out_step = -0.06666667f;
    m_highlight_in_step = 0.06666667f;
    m_highlight_out_step = -0.06666667f;
}

TChCrTagPlBack::~TChCrTagPlBack() {}

s32 TChCrTagPlBack::is_selected() {
    return 0;
}

void TChCrTagPlBack::render() {
    draw_frame();
}

void TChCrTagPlBack::draw_frame() {
    f32 a = 1.0f;
    if (m_fade < 0.5f) {
        a = m_fade / 0.5f;
    }
    NJS_POINT2 p1 = tag_back_top_left;
    draw_ui_sprite(126, &p1, -3.375f, a);
    NJS_POINT2 p2 = tag_back_top_right;
    draw_ui_sprite(128, &p2, -3.375f, a);
    NJS_POINT2 p3 = tag_back_bottom_left;
    draw_ui_sprite(132, &p3, -3.375f, a);
    NJS_POINT2 p4 = tag_back_bottom_right;
    draw_ui_sprite(134, &p4, -3.375f, a);
    NJS_POINT2 scale = tag_back_scale;
    NJS_POINT2 p5 = tag_back_inner_top;
    draw_ui_sprite_scaled(0x7F, &p5, &scale, -3.375f, a);
    NJS_POINT2 p6 = tag_back_inner_bottom;
    draw_ui_sprite_scaled(0x85, &p6, &scale, -3.375f, a);
    NJS_POINT2 base = tag_back_origin;
    NJS_POINT2 cur;
    for (; base.y <= 396.0f; base.y += 8.0f) {
        cur = base;
        draw_ui_sprite(129, &cur, -3.375f, a);
        cur.x += 32.0f;
        draw_ui_sprite_scaled(0x82, &cur, &scale, -3.375f, a);
        cur.x = 575.0f;
        draw_ui_sprite(131, &cur, -3.375f, a);
    }
}

// The frame sprites' positions (and the edge scale), defined after their use so
// draw_frame addresses each one on its own.
const NJS_POINT2 tag_back_top_left = { 307.0f, 100.0f };
const NJS_POINT2 tag_back_top_right = { 575.0f, 100.0f };
const NJS_POINT2 tag_back_bottom_left = { 307.0f, 396.0f };
const NJS_POINT2 tag_back_bottom_right = { 575.0f, 396.0f };
const NJS_POINT2 tag_back_scale = { 7.375f, 1.0f };
const NJS_POINT2 tag_back_inner_top = { 339.0f, 100.0f };
const NJS_POINT2 tag_back_inner_bottom = { 339.0f, 396.0f };
const NJS_POINT2 tag_back_origin = { 307.0f, 132.0f };
