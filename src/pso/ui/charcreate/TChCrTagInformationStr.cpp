#include "pso/ui/charcreate/TChCrTagInformationStr.h"
#include "pso/camera/TCameraCtrl.h"
#include <ginja/AngleLookup.h>
#include "pso/render/render_util.h"
#include "pso/math/TMath.h"
#include "pso/ui/MenuText.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/system/task/TObject.h"
#include "AngleUnits.h"
#include "pso/system/TextGroup.h"
#include "types.h"
#include "pso/ui/charcreate/CharCreationTagSelect.h"

const char *TChCrTagInformationStr::class_name = "TChCrTagInformationStr";
s32 char_creation_tag_info_selected_index = -1;

TChCrTagInformationStr::TChCrTagInformationStr(TObject *parent, s32 tag_index) : TObject(parent) {
    m_name = class_name;
    this->tag_index = tag_index;
    if (this->tag_index <= 2) {
        text_group = TEXT_GROUP_CLASS_TYPE_DESCRIPTIONS;
        first_text_entry = this->tag_index * 7;
    } else {
        text_group = TEXT_GROUP_CLASS_DESCRIPTIONS;
        first_text_entry = (this->tag_index - 3) * 7;
    }
    frame = 0;
    delay = 5;
    alpha = 0.0f;
    state = TAG_INFORMATION_STR_DELAY;
}

TChCrTagInformationStr::~TChCrTagInformationStr() {}

void TChCrTagInformationStr::run_task() {
    s32 remaining;
    frame += 1;
    if (state != TAG_INFORMATION_STR_FADE_OUT && tag_index != char_creation_tag_info_selected_index) {
        state = TAG_INFORMATION_STR_FADE_OUT;
    }
    switch (state) {
    case TAG_INFORMATION_STR_DELAY:
        remaining = delay - 1;
        delay = remaining;
        if (remaining <= 0) {
            delay = 0;
            state = TAG_INFORMATION_STR_FADE_IN;
            break;
        }
        break;
    case TAG_INFORMATION_STR_FADE_IN:
        alpha += 0.026666667f;
        if (alpha > 1.0f) {
            alpha = 1.0f;
            break;
        }
        break;
    case TAG_INFORMATION_STR_FADE_OUT:
        if (char_creation_tag_info_selected_index == -1) {
            alpha += -0.13333334f;
        } else {
            alpha += -0.033333335f;
        }
        if (alpha <= 0.0f) {
            alpha = 0.0f;
            queue_destruction();
        }
        break;
    }
}

// Seven lines of text; while fading in, each line also gets rings of faint copies that close in on it.
void TChCrTagInformationStr::render() {
    if (alpha != 0.0f) {
        TCameraCtrl::restore_full_screen_view();
        set_depth_buffer_settings_1();
        vec2f pos = { 315.0f, 280.0f }; // the first line; each line goes 20 below the last
        f32 radius_step;
        f32 spread;
        f32 sq;
        f32 a = alpha;
        u32 color;
        u32 glow_color;
        sq = a * a;
        color = ((u32)(255.0f * sq) << 24) | 0xFFFFFF;
        spread = 1.0f - sq;
        glow_color = ((u32)(16.0f * alpha * sin_table_lookup(32768.0f * a)) << 24) | 0xFFFFFF;
        radius_step = 1.5f * spread;
        s32 line;
        for (line = 0; line < 7; line++) {
            const char *text = get_localized_text_entry(text_group, first_text_entry + line);
            draw_menu_text(pos.x, pos.y, text, color);
            if (spread > 0.0f) {
                s32 ring;
                for (ring = 1; ring < 5; ring++) {
                    f32 radius = ring * radius_step;
                    s32 angle;
                    for (angle = 0; angle < ANGLE_DEGREES(360); angle += ANGLE_DEGREES(360) / (ring * 4)) {
                        f32 dx = radius * sin_table_lookup(angle);
                        f32 dy = radius * cos_table_lookup(angle);
                        draw_menu_text(pos.x + dx, pos.y + dy, text, glow_color);
                    }
                }
            }
            pos.y += 20.0f;
        }
        restore_saved_depth_alpha_state();
        TCameraCtrl::restore_saved_view();
    }
}

TChCrTagInformationStr *TChCrTagInformationStr::create(TObject *parent, s32 index) {
    return new TChCrTagInformationStr(parent, index);
}

void clear_char_creation_tag_selection_2(void) {
    char_creation_tag_info_selected_index = -1;
}

void clear_char_creation_tag_selection(void) {
    char_creation_tag_info_selected_index = -1;
}

void select_char_creation_tag_info(TObject *o, s32 index) {
    if (index == char_creation_tag_info_selected_index || index < -1 || index >= 15) {
        return;
    }
    char_creation_tag_info_selected_index = index;
    if (index != -1) {
        TChCrTagInformationStr::create(o, index);
    }
}
