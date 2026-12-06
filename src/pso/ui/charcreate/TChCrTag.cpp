#include "types.h"
#include "pso/ui/charcreate/TChCrTag.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/charcreate/TChCrCharSelect.h"

const char *chcr_tag_class_name = "TChCrTag";

TChCrTag::TChCrTag(TObject *object, s32 index) : TObject(object) {
    m_name = chcr_tag_class_name;
    m_index = index;
    m_fade_state = CHCR_TAG_FADE_IN;
    m_fade = 0.0f;
    m_highlight = 0.0f;
    m_highlight_in_step = 0.13333334f;
    m_fade_in_step = 0.13333334f;
    m_highlight_out_step = -0.13333334f;
    m_fade_out_step = -0.13333334f;
}

TChCrTag::~TChCrTag() {}

#pragma push
#pragma opt_common_subs off

void TChCrTag::run_task() {
    f32 value;
    f32 highlight;
    f32 fade;
    if (is_selected()) {
        value = m_highlight;
        if (value < 1.0f) {
            m_highlight = value + m_highlight_in_step;
            if (m_highlight > 1.0f) {
                m_highlight = 1.0f;
            }
        }
    } else {
        highlight = m_highlight;
        if (highlight > 0.0f) {
            m_highlight = highlight + m_highlight_out_step;
            if (m_highlight < 0.0f) {
                m_highlight = 0.0f;
            }
        }
    }
    switch (m_fade_state) {
    case CHCR_TAG_FADE_IN:
        fade = m_fade;
        if (fade < 1.0f) {
            m_fade = fade + m_fade_in_step;
            if (m_fade > 1.0f) {
                m_fade = 1.0f;
            }
        }
        if (TChCrCharSelect::get_selected_index() == CHAR_SELECT_INPUT_APPLY_SELECTION) {
            m_fade_state = CHCR_TAG_FADE_OUT;
            break;
        }
        break;
    case CHCR_TAG_FADE_OUT:
        m_fade = m_fade + m_fade_out_step;
        if (m_fade <= 0.0f) {
            m_fade = 0.0f;
            queue_destruction();
        }
        break;
    }
}

#pragma pop

void TChCrTag::render() {}

s32 TChCrTag::is_selected() {
    return 0;
}
