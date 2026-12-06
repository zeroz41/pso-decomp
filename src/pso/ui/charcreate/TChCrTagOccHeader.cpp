#include "types.h"
#include "pso/ui/UISprite.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/charcreate/TChCrTag.h"
#include "pso/ui/charcreate/TChCrTagOccHeader.h"
#include "pso/ui/charcreate/TChCrCharSelect.h"
#include <ginja/AngleLookup.h>

const char *chcr_tag_occ_header_class_name = "TChCrTagOccHeader";

void create_all_ch_cr_tag_headers(void) {
    s32 i;
    for (i = 0; i < 15; i++) {
        create_ch_cr_tag_occ_header(i);
    }
}

TChCrTagOccHeader *create_ch_cr_tag_occ_header(s32 index) {
    return new TChCrTagOccHeader(tl_03, index);
}

TChCrTagOccHeader::TChCrTagOccHeader(TObject *parent, s32 index) : TChCrTag(parent, index) {
    m_name = chcr_tag_occ_header_class_name;
    m_fade_in_step = 0.33333334f;
    m_fade_out_step = -0.11111111f;
    m_highlight_in_step = 0.33333334f;
    m_highlight_out_step = -0.11111111f;
}

TChCrTagOccHeader::~TChCrTagOccHeader() {}

s32 TChCrTagOccHeader::is_selected() {
    switch (TChCrCharSelect::get_selected_index()) {
    case CHAR_SELECT_INPUT_CURSOR:
        if (this->m_index < 3 && this->m_index == TChCrCharSelect::get_selected_char()) {
            return 1;
        }
        break;
    default:
        if (this->m_index >= 3 && this->m_index - 3 == TChCrCharSelect::get_instance()) {
            return 1;
        }
        break;
    }
    return 0;
}

void TChCrTagOccHeader::run_task() {
    TChCrTag::run_task();
    m_frame = m_frame + 1;
}

void TChCrTagOccHeader::render() {
    draw_header();
}

void TChCrTagOccHeader::draw_header() {
    vec2f pos = { 393.0f, 82.0f };
    vec2f scale;
    f32 intensity;
    f32 alpha;
    f32 depth;
    s32 n;
    s32 id;
    intensity = (m_fade) * (m_highlight);
    if (intensity <= 0.0f) {
        return;
    }
    if (is_selected()) {
        depth = -2.4375f;
    } else {
        depth = -3.0625f;
    }
    alpha = intensity / 0.4f;
    alpha = alpha * alpha;
    if (alpha > 1.0f) {
        alpha = 1.0f;
    }
    scale.y = 1.0f;
    scale.x = 1.0f;
    if (intensity < 0.4f) {
        f32 t = (0.4f - intensity) / 0.4f;
        f32 k = 0.15f * t;
        scale.x = 1.0f + k;
        scale.y = scale.x;
    }
    n = m_index;
    if (n < 3) {
        id = n + 0x63;
    } else {
        id = ((n - 3) / 4) + 0x63;
    }
    draw_ui_sprite_shaded(id, &pos, &scale, depth, alpha, 1.0f);
    if (!is_selected() || intensity <= 0.4f) {
        return;
    }
    intensity = (intensity - 0.4f) / 0.6f;

    if ((m_index) < 3) {
        id = (m_index) + 0xad;
    } else {
        id = (m_index) + 0xad;
    }
    intensity = intensity;
    if (is_selected()) {
        f32 s = sin_table_lookup((m_frame) << 9);
        intensity = __fmadds(0.25f, s, intensity);
        if (intensity < 0.0f) {
            intensity = 0.0f;
        } else if (intensity > 1.0f) {
            intensity = 1.0f;
        }
    }
    draw_ui_sprite_shaded(id, &pos, &scale, -2.125f, intensity, 1.0f);
}
