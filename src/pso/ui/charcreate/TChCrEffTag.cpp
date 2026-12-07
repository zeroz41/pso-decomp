#include "pso/ui/charcreate/TChCrEffTag.h"
#include "pso/ui/charcreate/TChCrEffTagStr.h"
#include "types.h"
#include "pso/render/render_util.h"
#include <stddef.h>
#include "pso/math/TMath.h"
#include "pso/ui/charcreate/TObjCMMainMenu.h"
#include "pso/ui/UISprite.h"
#include "pso/ui/charcreate/TChCrEffWall.h"

const char *TChCrEffTag::name = "TChCrEffTag";
TChCrEffTag::heading_id TChCrEffTag::selected_heading = TChCrEffTag::HEADING_NONE;
static const s32 heading_sprite_ids[TChCrEffTag::HEADING_COUNT] = { 0xA4, 0xA5, 0xA6, 0x9B, 0x9C, 0x9D,
                                                                    0x9E, 0x9F, 0xA0, 0xA1, 0xA2, 0xA3 };

TChCrEffTag *create_TChCrEffTag(TObject *parent) {
    return new TChCrEffTag(parent);
}

void TChCrEffTag::set_eff_tag(heading_id heading) {
    TChCrEffTag::selected_heading = heading;
}

TChCrEffTag::TChCrEffTag(TObject *parent) : TObject(parent) {
    m_name = name;
    heading = HEADING_NONE;
    TChCrEffTag::selected_heading = HEADING_NONE;
    label = NULL;
    targetWidth = 100.0f;
    width = 100.0f;
}

TChCrEffTag::~TChCrEffTag() {}

void TChCrEffTag::run_task() {
    f32 current_width;
    f32 target;
    s32 current_heading;
    if (((s32)heading) != ((s32)TChCrEffTag::selected_heading)) {
        refresh_label();
    }
    current_heading = heading;
    if (current_heading >= 0) {
        targetWidth = 15.0f + (f32)TObjCMMainMenu::get_creation_sprite_id(heading_sprite_ids[current_heading]);
    }
    target = targetWidth;
    if (width + 12.933333f < target) {
        width += 12.933333f;
    } else if (width - 12.933333f > target) {
        width -= 12.933333f;
    } else {
        width = __fmadds(0.2f, target - width, width);
    }
    current_width = width;
    if (current_width < 100.0f) {
        width = 100.0f;
        return;
    }
    if (current_width > 294.0f) {
        width = 294.0f;
    }
}

void TChCrEffTag::refresh_label() {
    vec2f pos;
    s32 heading;
    if (label != NULL) {
        label->start_fade_out();
        label = NULL;
    }
    this->heading = TChCrEffTag::selected_heading;
    heading = this->heading;
    if (heading >= 0) {
        pos.x = 27.0f;
        pos.y = 44.0f;
        label = TChCrEffTagStr::create(this, heading_sprite_ids[heading], &pos);
    }
}

void TChCrEffTag::render() {
    set_depth_buffer_settings_1();
    draw_chcr_tag_frame();
    draw_chcr_tag_heading_frame();
    restore_saved_depth_alpha_state();
}

void TChCrEffTag::draw_chcr_tag_frame() {
    vec2f position;
    vec2f scale;
    position.y = 37.0f;
    position.x = 0.0f;
    scale.x = width / 32.0f;
    scale.y = 1.0f;
    draw_ui_sprite_opaque(52, &position, &scale, -3.0625f);
    position.x = width;
    TChCrEffWall::draw_default_sprite(53, &position, -3.0625f);
}

void TChCrEffTag::draw_chcr_tag_heading_frame() {
    vec2f pos;
    pos.x = 62.0f;
    pos.y = 67.0f;
    TChCrEffWall::draw_default_sprite(54, &pos, -2.75f);
}
