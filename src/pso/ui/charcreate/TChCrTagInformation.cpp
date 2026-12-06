#include "types.h"
#include "pso/ui/UISprite.h"
#include "pso/render/render_util.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/charcreate/TChCrTag.h"
#include "pso/ui/charcreate/CharCreationTagSelect.h"
#include "pso/ui/charcreate/CharCreationTagClear.h"
#include "pso/ui/charcreate/TChCrTagInformation.h"
#include "pso/ui/charcreate/TChCrCharSelect.h"
#include "pso/ui/charcreate/TObjCMAssignMenu.h"

const char *TChCrTagInformation::class_name = "TChCrTagInformation";

int TChCrCharSelect::get_instance() {
    return TChCrCharSelect::selected_slot_index;
}

int TChCrCharSelect::get_selected_char() {
    return TChCrCharSelect::selected_char_index;
}

TChCrTagInformation *TChCrTagInformation::create_default() {
    return TChCrTagInformation::create(0);
}

TChCrTagInformation *TChCrTagInformation::create(s32 index) {
    return new TChCrTagInformation(tl_03, index);
}

TChCrTagInformation::TChCrTagInformation(TObject *parent, s32 index) : TChCrTag(parent, index) {
    m_name = TChCrTagInformation::class_name;
    m_fade_in_step = 0.06666667f;
    m_fade_out_step = -0.06666667f;
    m_highlight_in_step = 0.06666667f;
    m_highlight_out_step = -0.06666667f;
    clear_char_creation_tag_selection_2();
}

TChCrTagInformation::~TChCrTagInformation() {
    clear_char_creation_tag_selection();
}

s32 TChCrTagInformation::is_selected() {
    return 0;
}

void TChCrTagInformation::run_task() {
    TChCrTag::run_task();
    update_selected_char();
}

void TChCrTagInformation::update_selected_char() {
    s32 c;
    if (m_fade < 1.0f) {
        select_char_creation_tag_info(this, -1);
        return;
    }
    switch (TChCrCharSelect::get_selected_index()) {
    case CHAR_SELECT_INPUT_CURSOR:
        c = TChCrCharSelect::get_selected_char();
        if (c >= 0) {
            select_char_creation_tag_info(this, c);
        }
        break;
    default:
        select_char_creation_tag_info(this, get_char_select_class_id(TChCrCharSelect::get_instance()) + 3);
        break;
    }
}

void TChCrTagInformation::render() {
    draw_char_info_sprites();
}

void TChCrTagInformation::draw_char_info_sprites() {
    f32 alpha;
    s32 c;
    alpha = 0.0f;
    if (m_fade >= 0.5f) {
        alpha = (m_fade - 0.5f) / 0.5f;
    }
    vec2f a = { 310.0f, 255.0f };
    c = TChCrCharSelect::get_selected_char();
    if (c >= 0) {
        draw_ui_sprite(c + 0x87, &a, -1.8125f, alpha);
    }
    vec2f b = { 310.0f, 274.0f };
    vec2f bs = { 9.1875f, 4.6875f };
    set_depth_buffer_settings_1();
    draw_ui_sprite_scaled(0x8A, &b, &bs, -1.8125f, 0.5f * alpha);
    restore_saved_depth_alpha_state();
    vec2f d = { 307.0f, 272.0f };
    draw_ui_sprite(71, &d, -1.8125f, alpha);
    vec2f e = { 599.0f, 272.0f };
    draw_ui_sprite(72, &e, -1.8125f, alpha);
    vec2f f = { 307.0f, 420.0f };
    draw_ui_sprite(69, &f, -1.8125f, alpha);
    vec2f g = { 599.0f, 420.0f };
    draw_ui_sprite(70, &g, -1.8125f, alpha);
    vec2f hs = { 35.5f, 1.0f };
    vec2f h = { 315.0f, 272.0f };
    draw_ui_sprite_scaled(0x41, &h, &hs, -1.8125f, alpha);
    vec2f i = { 315.0f, 420.0f };
    draw_ui_sprite_scaled(0x42, &i, &hs, -1.8125f, alpha);
    vec2f js = { 1.0f, 17.5f };
    vec2f j = { 307.0f, 280.0f };
    draw_ui_sprite_scaled(0x3F, &j, &js, -1.8125f, alpha);
    vec2f k = { 599.0f, 280.0f };
    draw_ui_sprite_scaled(0x40, &k, &js, -1.8125f, alpha);
}

char_select_input_mode_id TChCrCharSelect::get_selected_index() {
    return TChCrCharSelect::input_mode;
}
