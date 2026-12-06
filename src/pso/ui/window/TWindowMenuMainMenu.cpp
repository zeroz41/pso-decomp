#include <ginja/GinjaTextureHeader.h>
#include "pso/system/SoundEffect.h"
#include "types.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/system/ControllerInput.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/math/Vec2Constants.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/TWindowMenuMainMenu.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/TLanguage.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include "pso/system/vector.h"
#include "ArrayCount.h"

const char *TWindowMenuMainMenu::class_name = "TWindowMenuMainMenu";

const MainMenuLabelUV main_menu_label_uv_table[31] = {
    { 0.0f, 18.0f },  { 0.0f, 18.0f },  { 0.0f, 0.0f },   { 0.0f, 54.0f },  { 0.0f, 54.0f },  { 0.0f, 36.0f },
    { 0.0f, 72.0f },  { 0.0f, 90.0f },  { 0.0f, 90.0f },  { 0.0f, 108.0f }, { 0.0f, 108.0f }, { 0.0f, 126.0f },
    { 0.0f, 162.0f }, { 0.0f, 162.0f }, { 0.0f, 234.0f }, { 0.0f, 180.0f }, { 0.0f, 180.0f }, { 0.0f, 198.0f },
    { 0.0f, 216.0f }, { 98.0f, 0.0f },  { 98.0f, 0.0f },  { 98.0f, 18.0f }, { 98.0f, 72.0f }, { 0.0f, 144.0f },
    { 0.0f, 144.0f }, { 98.0f, 36.0f }, { 98.0f, 54.0f }, { 98.0f, 54.0f }, { 98.0f, 54.0f }, { 98.0f, 54.0f },
    { 98.0f, 54.0f },
};

WindowDescriptor window_menu_main_menu_params = {
    { 116.0f, 0.0f },
    50050.0f,
    NULL,
    0x803,
};

TWindowMenuMainMenu *TWindowMainMenu::create_menu(const NJS_POINT2 *position, s32 client) {
    return new TWindowMenuMainMenu(position, client);
}

TWindowMenuMainMenu::TWindowMenuMainMenu(const NJS_POINT2 *position, s32 client)
    : TWindowBase((u8 *)&window_menu_main_menu_params, (s16)client, (u8 *)position) {
    s32 i;
    TMainMenuEntry *entry;
    entry = entries;
    i = 0;
    m_name = TWindowMenuMainMenu::class_name;
    state_flags = 4;
    selected_slot = 0;
    parked_row_count = 0;
    client_index = client;
    do {
        entry->init_color();
        i++;
        entry++;
    } while (i < ARRAY_COUNT(entries));
    for (i = 0; i < ARRAY_COUNT(slots); i++) {
        slots[i] = 0;
    }
    update_scaled_position();
    save_position();
}

TWindowMenuMainMenu::~TWindowMenuMainMenu() {}

void TWindowMenuMainMenu::run_task() {
    s32 i;
    u8 flags;
    u8 flags_after;

    TMainMenuEntry *entry;
    flags = state_flags;
    if (flags & 8) {
        state_flags = (u8)(flags | 4);
    }
    entry = entries;
    i = 0;
    do {
        entry->update_item_tween();
        i += 1;
        entry += 1;
    } while (i < ARRAY_COUNT(entries));
    handle_navigation_input();
    update_window();
    update_slide_position();
    update_fade();
    flags_after = state_flags;
    if (flags_after & 8) {
        state_flags = (u8)(flags_after & 0xFFFFFFF3);
    }
}

void TWindowMenuMainMenu::render() {
    WindowDrawContext *frame = setup_content_frame();
    draw_frame(frame);
    draw_entries_reversed(frame);
}

void TWindowMenuMainMenu::handle_navigation_input() {
    ControllerInputContext *window_choice_setting;
    if (TWindowBase::is_window_reveal_complete() && (this->get_menu_flag() == 0) && !this->is_flag_set() &&
        !(this->state_flags & 4)) {
        window_choice_setting = &controller_input_state.controllers[is_player_input_active((this->client_index))];
        if (test_buttons_press_or_repeat(window_choice_setting, BUTTON_UP, 6, 1) ||
            test_buttons_press_or_repeat(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
            play_cursor_sound(-1);
        }
        if (test_buttons_press_or_repeat(window_choice_setting, BUTTON_DOWN, 6, 1) ||
            test_buttons_press_or_repeat(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
            play_cursor_sound(1);
        }
        if (test_pressed_buttons_packed(window_choice_setting, BUTTON_A) ||
            test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_A)) {
            this->handle_confirm();
        }
        if ((this->get_menu_flag() == 0) &&
            (test_pressed_buttons_packed(window_choice_setting, BUTTON_B) ||
             test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B))) {
            this->handle_cancel();
        }
    }
}

void TWindowMenuMainMenu::play_cursor_sound(int delta) {
    int n;
    play_sound_effect(0x54100, 0, 0, 0);
    slots[selected_slot]->kind = MAIN_MENU_ENTRY_KIND_NORMAL;
    n = find_free_item_slot();
    selected_slot += delta;
    if (selected_slot < 0) {
        selected_slot = n - 1;
    }
    if (selected_slot > n - 1) {
        selected_slot = 0;
    }
    slots[selected_slot]->kind = MAIN_MENU_ENTRY_KIND_SELECTED;
}

void TWindowMenuMainMenu::handle_confirm() {
    TMainMenuEntry *item = slots[(s8)selected_slot];
    if (item != NULL) {
        if (item->flags & 2) {
            play_sound_effect(0x53F06, 0, 0, 0);
            return;
        }
        play_sound_effect(0x52D01, 0, 0, 0);
        state_flags |= 1;
    }
}

void TWindowMenuMainMenu::handle_cancel() {
    play_sound_effect(0x52F16, 0, 0, 0);
    this->state_flags = (u8)(this->state_flags | 2);
}

void TWindowMenuMainMenu::update_slide_position() {
    if (is_closed()) {
        set_target_y(0.0f);
        this->tween_ticks = (u32)(4.5f - (f32)this->closing_tick);
        return;
    }
    update_scaled_position();
}

WindowDrawContext *TWindowMenuMainMenu::setup_content_frame() {
    f32 v;
    WindowDrawContext *r;
    r = WindowDrawContext::open_singleton(frame_position, frame_size, (f32 *)get_one_vec2(), draw_depth, window_flags);
    if (is_not_split_screen()) {
        v = 51.0f;
    } else {
        v = 39.0f;
    }
    r->set_bounds(10.0f + r->x, r->y + v, (r->x + r->w) - 10.0f, (r->y + r->h) - 39.0f);
    r->color = ((s32)(255.0f * get_transition_progress()) << 24) | 0xFF0000 | 0xFFFF;
    return r;
}

void TWindowMenuMainMenu::draw_frame(WindowDrawContext *frame) {
    TexturedQuad q;
    f32 quad_depth;
    f32 y;
    f32 h;
    f32 step;

    quad_depth = -1.0f / (0.299f + this->draw_depth);
    y = 0.0f;
    h = frame->inner_h;
    begin_screen_draw(1);
    set_texture_list(hud_texlist);
    set_draw_texture_and_color(11, frame->color);
    if (is_not_split_screen()) {
        q.x0 = frame->x;
        q.y0 = frame->y + y;
        q.x1 = 18.0f + q.x0;
        q.y1 = 28.0f + q.y0;
        q.u0 = 230.0f / 256.0f;
        q.v0 = 0.0f;
        q.u1 = 248.0f / 256.0f;
        q.v1 = 28.0f / 256.0f;
        frame->transform_quad(&q);
        draw_textured_quad_at_depth(&q.x0, quad_depth);
        y += 28.0f;
        h -= 28.0f;
        q.x0 = frame->x;
        q.y0 = frame->y + y;
        q.x1 = q.x0 + frame->w;
        q.y1 = 23.0f + q.y0;
        q.u0 = 0.0f;
        q.v0 = 80.0f / 256.0f;
        q.u1 = 116.0f / 256.0f;
        q.v1 = 103.0f / 256.0f;
        frame->transform_quad(&q);
        draw_textured_quad_at_depth(&q.x0, quad_depth);
        y += 23.0f;
        h -= 23.0f;
    } else {
        q.x0 = frame->x;
        q.y0 = frame->y + y;
        q.x1 = q.x0 + frame->w;
        q.y1 = 3.0f + (39.0f + q.y0);
        q.u0 = 116.0f / 256.0f;
        q.v0 = 174.0f / 256.0f;
        q.u1 = 0.0f;
        q.v1 = 132.0f / 256.0f;
        frame->transform_quad(&q);
        draw_textured_quad_at_depth(&q.x0, quad_depth);
        y += 42.0f;
        h -= 42.0f;
    }
    h -= 39.0f;
    while (h >= 4.0f) {
        if (h < 16.0f) {
            step = 4.0f;
        } else {
            step = 16.0f;
        }
        q.x0 = frame->x;
        q.y0 = frame->y + y;
        q.x1 = q.x0 + frame->w;
        q.y1 = q.y0 + step;
        q.u0 = 0.0f;
        q.v0 = 103.0f / 256.0f;
        q.u1 = 116.0f / 256.0f;
        q.v1 = (103.0f + step) / 256.0f;
        frame->transform_quad(&q);
        draw_textured_quad_at_depth(&q.x0, quad_depth);
        y += step;
        h -= step;
    }
    q.x0 = frame->x;
    q.y0 = frame->y + y;
    q.x1 = q.x0 + frame->w;
    q.y1 = 39.0f + q.y0;
    q.u0 = 0.0f;
    q.v0 = 135.0f / 256.0f;
    q.u1 = 116.0f / 256.0f;
    q.v1 = 174.0f / 256.0f;
    frame->transform_quad(&q);
    draw_textured_quad_at_depth(&q.x0, quad_depth);
    end_screen_draw();
}

void TWindowMenuMainMenu::draw_entries_reversed(WindowDrawContext *context) {
    s32 drawn;
    u8 *row;
    // Walk the enclosing window's storage so the final decrement stays inside it.
    row = reinterpret_cast<u8 *>(this) + offsetof(TWindowMenuMainMenu, entries) + 7 * sizeof(TMainMenuEntry);
    drawn = 0;
    do {
        reinterpret_cast<TMainMenuEntry *>(row)->draw_item_labels(context);
        ++drawn;
        row -= sizeof(TMainMenuEntry);
    } while (drawn < 8);
}

void TWindowMenuMainMenu::update_scaled_position() {
    set_target_y(16.0f * (f32)count_active_items());
}

void TWindowMenuMainMenu::set_target_y(f32 target_y) {
    if (is_not_split_screen()) {
        target_y += 51.0f;
    } else {
        target_y += 42.0f;
    }
    target_y += 39.0f;
    if (target_size[1] != target_y) {
        target_size[1] = target_y;
        tween_ticks = 8;
    }
}

TMainMenuEntry *TWindowMenuMainMenu::append_child_rows(int id) {
    NJS_POINT2 row;
    s32 n;
    TMainMenuEntry *slot;
    n = find_free_item_slot();
    if (n >= ARRAY_COUNT(slots)) {
        return 0;
    }
    get_row_position(&row, n + parked_row_count);
    slot = find_active_item_by_id(id);
    if (slot == 0) {
        slot = find_free_slot();
        if (slot == 0) {
            return 0;
        }
        slot->init_row_entry(&row, id, -(n * 2));
    } else {
        slot->set_row_target(&row);
    }
    slots[n] = slot;
    state_flags &= ~4;
    return slot;
}

TMainMenuEntry *TWindowMenuMainMenu::update_if_active(s32 id) {
    TMainMenuEntry *entry;

    entry = append_child_rows(id);
    if (entry != 0) {
        entry->disable_choice();
    }
    return entry;
}

s32 TWindowMenuMainMenu::is_not_split_screen() {
    return (u32)__cntlzw(is_split_screen()) >> 5;
}

void TWindowMenuMainMenu::get_row_position(NJS_POINT2 *row, int index) {
    row->x = 0.0f;
    row->y = 16.0f * (f32)index;
}

s32 TWindowMenuMainMenu::count_active_items() {
    s32 counter;
    TMainMenuEntry *entry;

    entry = entries;
    for (counter = 0; counter < 8; counter++, entry++) {
        if (!entry->is_item_active()) {
            return counter;
        }
    }
    return 8;
}

int TWindowMenuMainMenu::find_free_item_slot() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(slots); i++) {
        if (slots[i] == 0)
            return i;
    }
    return ARRAY_COUNT(slots);
}

TMainMenuEntry *TWindowMenuMainMenu::find_free_slot() {
    s32 counter;
    TMainMenuEntry *entry;

    entry = entries;
    for (counter = 0; counter < 8; counter++, entry++) {
        if (!entry->is_item_active()) {
            return entry;
        }
    }
    return 0;
}

TMainMenuEntry *TWindowMenuMainMenu::find_active_item_by_id(int id) {
    s32 i;
    TMainMenuEntry *entry;
    s32 icon;
    icon = id;
    if (icon == 27) {
        icon = 26;
    }
    entry = entries;
    for (i = 0; i < 8; i++, entry++) {
        if (entry->is_item_active() && ((s8)entry->icon == icon)) {
            return entry;
        }
    }
    return NULL;
}

int TWindowMenuMainMenu::get_menu_flag() {
    return this->state_flags & 0x1;
}

int TWindowMenuMainMenu::is_flag_set() {
    return (this->state_flags >> 1) & 0x1;
}

void TWindowMenuMainMenu::clear_menu_flags() {
    state_flags &= 0xfc;
}

int TWindowMenuMainMenu::get_selected_slot() {
    return selected_slot;
}

void TWindowMenuMainMenu::set_selected_slot(int slot) {
    selected_slot = slot;
    slots[selected_slot]->kind = MAIN_MENU_ENTRY_KIND_SELECTED;
}

int TWindowMenuMainMenu::get_selected_item_type() {
    TMainMenuEntry *p = slots[selected_slot];
    if (p == 0)
        return 31;
    return p->icon;
}

void TMainMenuEntry::copy_color_entry(TMainMenuEntry *src) {
    position = src->position;
    fade = src->fade;
    icon = src->icon;
    kind = src->kind;
    flags = src->flags;
    tween = src->tween;
    b5 = src->b5;
    b6 = src->b6;
    b7 = src->b7;
}

void TWindowMenuMainMenu::park_selection() {
    TMainMenuEntry buf;
    NJS_POINT2 row;
    s32 i;
    TMainMenuEntry *slot;
    buf.copy_color_entry(slots[selected_slot]);
    for (i = 0; i < ARRAY_COUNT(slots); i++) {
        if (slots[i] != NULL) {
            slots[i]->init_color();
            slots[i] = NULL;
        }
    }
    get_row_position(&row, parked_row_count);
    slot = find_free_slot();
    slot->copy_color_entry(&buf);
    slot->set_row_target(&row);
    slot->kind = MAIN_MENU_ENTRY_KIND_PARKED;
    state_flags |= 4;
    parked_row_count++;
}

void TWindowMenuMainMenu::pop_level() {
    s32 i;
    parked_row_count--;
    state_flags |= 8;
    for (i = 0; i < ARRAY_COUNT(slots); i++) {
        if (slots[i] != 0) {
            slots[i]->init_color();
            slots[i] = 0;
        }
    }
}

void TMainMenuEntry::init_color() {
    position.target[0] = 0.0f;
    position.target[1] = 0.0f;
    position.current[0] = 0.0f;
    position.current[1] = 0.0f;
    fade = 0;
    icon = -1;
    kind = MAIN_MENU_ENTRY_KIND_NORMAL;
    flags = 0;
    tween = 0;
}

void TMainMenuEntry::update_item_tween() {
    if (is_item_active()) {
        if (tween <= 0) {
            position.current[0] = position.target[0];
            position.current[1] = position.target[1];
        } else {
            position.current[0] += (position.target[0] - position.current[0]) / tween;
            position.current[1] += (position.target[1] - position.current[1]) / tween;
            tween--;
        }
        if (fade < 4) {
            fade++;
        }
    }
}

void TMainMenuEntry::init_row_entry(NJS_POINT2 *row, s8 icon, s8 fade) {
    copy_vec2(this, row);
    copy_vec2(&position.current[0], row);
    this->fade = fade;
    this->icon = icon;
    kind = MAIN_MENU_ENTRY_KIND_NORMAL;
    flags |= 1;
}

void TMainMenuEntry::set_row_target(NJS_POINT2 *row) {
    copy_vec2(this, row);
    tween = 8;
}

void TMainMenuEntry::disable_choice() {
    flags |= 2;
}

int TMainMenuEntry::is_item_active() {
    return flags & 1;
}

void TMainMenuEntry::draw_item_labels(WindowDrawContext *context) {
    TexturedQuad r;
    f32 scale;
    const MainMenuLabelUV *uv;
    u32 color;
    u32 rgb;
    f32 a;

    if (is_item_active() && fade > 0) {
        scale = -1.0f / (0.299f + context->depth);
        uv = &main_menu_label_uv_table[icon];
        TWindowSubStatusDisp::begin_render();
        switch (kind) {
        case MAIN_MENU_ENTRY_KIND_NORMAL:
            rgb = 0xFFFFFF;
            if (flags & 2) {
                rgb = 0x686868;
            }
            if (fade >= 4) {
                a = 1.0f;
            } else {
                a = (f32)fade / 4.0f;
            }
            color = rgb | ((s32)(255.0f * a) << 24);
            break;
        case MAIN_MENU_ENTRY_KIND_SELECTED:
            set_context_texture_palette_bank(2, 76);
            color = 0xFFFF6121;
            break;
        case MAIN_MENU_ENTRY_KIND_PARKED:
            set_context_texture_palette_bank(2, 76);
            color = 0xFF51EAFF;
            break;
        }
        begin_screen_draw(1);
        set_draw_texture_and_color(2, color);
        r.x0 = context->clip_x0 + position.current[0];
        r.y0 = context->clip_y0 + position.current[1];
        r.x1 = 98.0f + r.x0;
        r.y1 = 16.0f + r.y0;
        r.u0 = uv->u / 256.0f;
        r.v0 = uv->v / 256.0f;
        r.u1 = (98.0f + uv->u) / 256.0f;
        r.v1 = (16.0f + uv->v) / 256.0f;
        if (context->clip_and_transform_quad(&r) != 0) {
            draw_textured_quad_at_depth(&r.x0, scale);
        }
        end_screen_draw();
        set_context_texture_palette_bank(2, 75);
    }
}
