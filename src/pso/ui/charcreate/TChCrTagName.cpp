#pragma defer_codegen off
#include "pso/ui/charcreate/TChCrTag.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/charcreate/TChCrTagName.h"
#include "types.h"
#include "pso/ui/UISprite.h"
#include "pso/math/TMath.h"
#include "pso/ui/charcreate/TChCrCharSelect.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include <ginja/AngleLookup.h>
#include "pso/system/vector.h"
#include "fused.h"

__declspec(section ".rodata") extern const char TChCrTagName_class_name_string[] = "TChCrTagName";
const char *TChCrTagName::class_name = TChCrTagName_class_name_string;
extern const vec2f name_tag_back_scale;
extern const vec2f name_tag_edge_scale;
extern const vec2f name_tag_corner_scale;
extern const vec2f name_tag_side_scale;
extern const vec2f name_tag_cap_scale;
extern const vec2f name_tag_label_scale;

#pragma fp_contract on

void TChCrTagName::draw_tag_sprites() {
    s32 id;
    f32 s;
    f32 depth;
    f32 t;
    f32 bright;
    f32 t2;
    f32 alpha;
    vec2f pos;
    vec2f scale = name_tag_label_scale;
    if (this->m_fade > this->m_slide_end) {
        t = (this->m_fade - this->m_slide_end) / (1.0f - this->m_slide_end);
    } else {
        return;
    }
    s = calc_highlight_scale();
    if (is_selected()) {
        depth = -1.8125f;
    } else {
        depth = FUSED_MUL_ADD(0.3125f, s, -2.125f);
    }
    bright = FUSED_MUL_ADD(0.75f, s * s, 0.25f);
    t2 = t * t;
    copy_vec2((&pos), &this->pos);
    pos.x += 5.0f;
    pos.y += 9.0f;
    alpha = t2;
    id = this->m_index + 0x4B;
    if (is_selected()) {
        alpha = __fmadds(0.25f, sin_table_lookup(this->m_frame << 9), t2);
        if (alpha < 0.0f) {
            alpha = 0.0f;
        } else if (alpha > 1.0f) {
            alpha = 1.0f;
        }
    }
    draw_ui_sprite_shaded(id, &pos, &scale, depth, alpha, bright);
    copy_vec2((&pos), &this->pos);
    pos.x = 169.0f;
    pos.y += 3.0f;
    draw_ui_sprite_shaded(this->m_index + 87, &pos, &scale, depth, t2, bright);
}

#pragma fp_contract reset

void TChCrTagName::draw_tag_frame() {
    f32 s;
    f32 depth;
    f32 t = 1.0f;
    f32 bright;
    if (this->m_fade < this->m_slide_end) {
        t = (this->m_fade - this->m_slide_start) / (this->m_slide_end - this->m_slide_start);
    }
    s = calc_highlight_scale();
    if (is_selected()) {
        depth = -2.125f;
    } else {
        depth = __fmadds(0.3125f, s, -2.4375f);
    }
    bright = __fmadds(0.75f, s * s, 0.25f);
    t = t * t;
    {
        vec2f scale = name_tag_edge_scale;
        vec2f pos;
        copy_vec2((&pos), &this->pos);
        draw_ui_sprite_shaded(65, &pos, &scale, depth, t, bright);
        pos.y += 22.0f;
        draw_ui_sprite_shaded(66, &pos, &scale, depth, t, bright);
    }
    {
        vec2f scale = name_tag_corner_scale;
        vec2f pos;
        copy_vec2((&pos), &this->pos);
        pos.x += 226.0f;
        draw_ui_sprite_shaded(this->m_index == 0 ? 0x44 : 0x48, &pos, &scale, depth, t, bright);
        pos.y += 22.0f;
        draw_ui_sprite_shaded(this->m_index == 11 ? 0x46 : 0x4A, &pos, &scale, depth, t, bright);
    }
    {
        vec2f scale = name_tag_side_scale;
        vec2f pos;
        copy_vec2((&pos), &this->pos);
        pos.x += 226.0f;
        pos.y += 8.0f;
        draw_ui_sprite_shaded(64, &pos, &scale, depth, t, bright);
    }
    if (this->m_fade < 1.0f) {
        vec2f scale = name_tag_cap_scale;
        vec2f pos;
        copy_vec2((&pos), &this->pos);
        pos.x -= 3.0f;
        draw_ui_sprite_shaded(63, &pos, &scale, depth, t, bright);
    }
}

void TChCrTagName::draw_tag_sprite() {
    f32 s;
    f32 depth;
    f32 t;
    vec2f pos;
    s32 id = this->m_index / 4 + 0x3C;
    vec2f scale = name_tag_back_scale;
    t = 1.0f;
    if (this->m_fade < this->m_slide_end) {
        t = (this->m_fade - this->m_slide_start) / (this->m_slide_end - this->m_slide_start);
    }
    s = calc_highlight_scale();
    if (is_selected()) {
        depth = -2.4375f;
    } else {
        depth = __fmadds(0.3125f, s, -2.75f);
    }
    copy_vec2((&pos), &this->pos);
    pos.y += 3.0f;
    draw_ui_sprite_shaded(id, &pos, &scale, depth, t * t, __fmadds(0.75f, s * s, 0.25f));
}

__declspec(section ".rodata") const vec2f name_tag_back_scale = { 9.625f, 1.0f };
__declspec(section ".rodata") const vec2f name_tag_edge_scale = { 28.25f, 1.0f };
__declspec(section ".rodata") const vec2f name_tag_corner_scale = { 1.0f, 1.0f };
__declspec(section ".rodata") const vec2f name_tag_side_scale = { 1.0f, 1.75f };
__declspec(section ".rodata") const vec2f name_tag_cap_scale = { 1.0f, 3.75f };
__declspec(section ".rodata") const vec2f name_tag_label_scale = { 1.0f, 1.0f };

void TChCrTagName::render() {
    draw_tag_sprite();
    draw_tag_frame();
    draw_tag_sprites();
}

#pragma fp_contract on

f32 TChCrTagName::calc_highlight_scale() {
    s32 r;
    switch (TChCrCharSelect::get_selected_index()) {
    case CHAR_SELECT_INPUT_CURSOR:
        r = 0;
        break;
    default:
        if (this->m_index / 4 == TChCrCharSelect::get_selected_char()) {
            r = 0;
        } else {
            r = 1;
        }
        break;
    }
    if (r != 0) {
        return this->m_highlight;
    }
    return FUSED_MUL_ADD(0.4f, this->m_highlight, 0.6f);
}

void TChCrTagName::update_slide_in() {
    f32 progress;
    f32 fade;
    f32 slide;
    f32 start;
    slide = 1.0f;
    this->pos.x = 58.0f;
    this->pos.y = FUSED_MUL_ADD(27.0f, (f32)this->m_index, 100.0f);
    fade = this->m_fade;
    progress = this->m_slide_end;
    if (fade < progress) {
        start = this->m_slide_start;
        progress = (fade - start) / (progress - start);
        slide = 0.5f * (1.0f - cos_table_lookup((s32)(32768.0f * progress)));
    }
    this->pos.x = this->pos.x + FUSED_MUL_ADD(300.0f, slide, -300.0f);
}

#pragma fp_contract reset

void TChCrTagName::run_task() {
    TChCrTag::run_task();
    update_slide_in();
    m_frame = m_frame + 1;
}

s32 TChCrTagName::is_selected() {
    switch (TChCrCharSelect::get_selected_index()) {
    case CHAR_SELECT_INPUT_CURSOR:
        if (m_index / 4 == TChCrCharSelect::get_selected_char()) {
            return 1;
        }
        break;
    case CHAR_SELECT_INPUT_MENU:
    case CHAR_SELECT_INPUT_APPLY_SELECTION:
        if (m_index == TChCrCharSelect::get_instance()) {
            return 1;
        }
        break;
    }
    return 0;
}

TChCrTagName::~TChCrTagName() {}

#pragma fp_contract on

TChCrTagName::TChCrTagName(TObject *parent, s32 index) : TChCrTag(parent, index) {
    m_name = class_name;
    m_fade_in_step = 0.033333335f;
    m_fade_out_step = -0.022222223f;
    m_highlight_in_step = 0.6666667f;
    m_highlight_out_step = -0.06666667f;
    m_slide_start = 0.0f;
    m_slide_end = FUSED_SUB_MUL(0.8f, 0.053333335f, (f32)(12 - m_index));
    update_slide_in();
    m_frame = 0;
}

#pragma fp_contract reset

TChCrTagName *TChCrTagName::create(s32 index) {
    return new TChCrTagName(tl_03, index);
}

void TChCrTagName::create_all() {
    s32 i;
    for (i = 0; i < 12; i++) {
        TChCrTagName::create(i);
    }
}
