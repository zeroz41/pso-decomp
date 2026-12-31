#include <ginja/FloatRound.h>
#include "pso/system/TextGroup.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include "types.h"
#include "pso/ui/window/WindowScrollBar.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowChoiceSetting.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/HeadingEntry.h"

#include <stddef.h>
#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/ui/chat/TWindowSubSymbolChatParts.h"
#include "pso/ui/chat/TWindowSubSymbolChatFaceType.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowHelpItem.h"

#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/SoundEffect.h"
#include "ArrayCount.h"
#include "fused.h"

const char *TWindowSubSymbolChatParts::class_name = "TWindowSubSymbolChatParts";

// clang-format off
SymbolChatPartsWindowLayout symbol_chat_parts_layout_entries = {
    3,
    1,
    {
        { LAYOUT_RECORD_SPRITE_PART, { 89.0f, 14.0f }, { 50.0f, 40.0f }, 178.0f, 168.0f, 0.4f, 0xFFFFFFFF, &hud_texlist, 0xA, 4 },
        { LAYOUT_RECORD_SPRITE_PART, { 14.0f, 14.0f }, { 32.0f, 32.0f }, 0.0f, 192.0f, 0.5f, 0xFFFFFFFF, &hud_texlist, 0xA, 4 },
        { LAYOUT_RECORD_SPRITE_PART, { 94.0f, 14.0f }, { 32.0f, 32.0f }, 128.0f, 208.0f, 0.6f, 0xFFFFFFFF, &hud_texlist, 0xA, 4 },
    },
};
// clang-format on
WindowDescriptor symbol_chat_parts_window_layout = {
    { 178.0f, 188.0f },
    50050.0f,
    &symbol_chat_parts_layout_entries,
    0xC3,
};

TWindowSubSymbolChatParts::TWindowSubSymbolChatParts(const NJS_POINT2 *position, s32 *flip_u_flag, s32 *flip_v_flag)
    : TWindowAddition(&symbol_chat_parts_window_layout, 4, position) {
    NJS_POINT2 v;
    WindowHeading *p;

    m_name = class_name;
    result_flags = 0;
    cursor_col = 0;
    cursor_row = 0;
    item_count = 0;
    flip_u = flip_u_flag;
    flip_v = flip_v_flag;
    p = new WindowHeading(TWindowSubStatusDisp::get_message_10(TEXT_MENU_PARTS_LIST_TITLE), client_index);
    heading = p;
    v.x = 0.0f;
    v.y = 0.0f;
    scrollbar = new WindowScrollBar(&v);
}

TWindowSubSymbolChatParts::~TWindowSubSymbolChatParts() {
    delete scrollbar;
    delete heading;
}

void TWindowSubSymbolChatParts::run_task() {
    ControllerInputContext *pad;

    if (!(window_flags & 2)) {
        open_tick = 0x01000000;
    }
    if (!is_confirmed()) {
        update_cursor_input();
        pad = &controller_input_state.controllers[0];
        if (test_pressed_buttons_with_cstick(pad, BUTTON_A) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_A)) {
            handle_add();
        }
        if (test_pressed_buttons_with_cstick(pad, BUTTON_X)) {
            add_part();
        }
        if (test_pressed_buttons_with_cstick(pad, BUTTON_B) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
            handle_cancel();
        }
    }
    scroll_to_cursor_row();
    if ((f32)open_tick >= 7.5f) {
        heading->update();
        scrollbar->increment_counter();
    }
    this->update_window();
}

void TWindowSubSymbolChatParts::render() {
    WindowDrawContext *ctx;

    ctx = get_draw_context();
    draw_window_frame(ctx);
    switch ((s8)view_mode) {
    case SYMBOL_CHAT_PARTS_VIEW_FACE_PARTS:
        draw_part_icons(ctx);
        break;
    case SYMBOL_CHAT_PARTS_VIEW_OBJECT_PARTS:
        draw_part_choices(ctx);
        break;
    case SYMBOL_CHAT_PARTS_VIEW_PRESET_PARTS:
        draw_preset_parts(ctx);
        break;
    }
    draw_window_scrollbar(scrollbar, ctx, scroll_offset);
    draw_selected_cursor(ctx);
    heading->render(ctx);
}

void TWindowSubSymbolChatParts::show_face_parts(s32 *mirror_mode) {
    TWindowItemTexture *e2;
    TWindowItemTexture *e0;
    this->mirror_mode = mirror_mode;
    *this->mirror_mode = 0;
    e2 = static_cast<TWindowItemTexture *>(get_array_entry(2));
    e0 = static_cast<TWindowItemTexture *>(get_array_entry(0));
    e2->flags |= 2;
    e0->set_sprite_dimensions(32.0f, 32.0f);
    e0->set_sprite_uv_from_pixels(185.0f, 22.0f);
    e0->texture = 0;
    item_count = 68;
    update_row_count();
    view_mode = SYMBOL_CHAT_PARTS_VIEW_FACE_PARTS;
}

void TWindowSubSymbolChatParts::show_object_parts(s8 *color) {
    this->color = color;
    item_count = 192;
    update_row_count();
    view_mode = SYMBOL_CHAT_PARTS_VIEW_OBJECT_PARTS;
}

void TWindowSubSymbolChatParts::show_preset_parts() {
    item_count = TWindowSubSymbolChat::count_placed_parts();
    update_row_count();
    view_mode = SYMBOL_CHAT_PARTS_VIEW_PRESET_PARTS;
}

void TWindowSubSymbolChatParts::draw_part_icons(WindowDrawContext *ctx) {
    s32 i;
    s32 j;
    TWindowItemTexture *e0;
    s32 row;
    TWindowItemTexture *e1;
    f32 y;
    f32 off;
    f32 x;
    f32 h;
    row = 0;
    e1 = static_cast<TWindowItemTexture *>(get_array_entry(1));
    e0 = static_cast<TWindowItemTexture *>(get_array_entry(0));
    h = 32.0f;
    for (i = 0; i < item_count; row++) {
        off = 40.0f * (f32)row;
        y = ctx->inner_position.y;
        y += off;
        if (h + y < ctx->clip_y0 || y > ctx->clip_y1) {
            i += 4;
        } else {
            x = 9.0f + off;
            for (j = 0; j < 4; j++, i++) {
                if (i >= item_count)
                    break;
                e0->pos.x = __fmadds(40.0f, (f32)j, 10.0f);
                e0->pos.y = x;
                e1->pos.x = 16.0f + e0->pos.x;
                e1->pos.y = 16.0f + e0->pos.y;
                TWindowSubSymbolChatPartsSet::set_part_sprite(e1, (s16)i, *flip_u, *flip_v);
                draw_visible_window_entries(this, &entry_list, ctx);
            }
        }
    }
}

void TWindowSubSymbolChatParts::draw_part_choices(WindowDrawContext *ctx) {
    f32 sc;
    f32 y;
    f32 x;
    f32 hi;
    f32 off;
    s32 i;
    s32 row;
    f32 lo;
    TWindowItemTexture *a;
    TWindowItemTexture *b;
    TWindowItemTexture *c;
    int k;

    row = 0;
    a = static_cast<TWindowItemTexture *>(get_array_entry(1));
    b = static_cast<TWindowItemTexture *>(get_array_entry(2));
    c = static_cast<TWindowItemTexture *>(get_array_entry(0));
    i = 0;
    lo = 8.0f;
    hi = 32.0f;
    sc = 40.0f;
    for (; i < item_count; row++) {
        off = sc * (f32)row;
        y = ctx->inner_position.y;
        y += off;
        if (lo + (hi + y) < ctx->clip_y0 || y - lo > ctx->clip_y1) {
            i += 4;
        } else {
            x = 9.0f + off;
            for (k = 0; k < 4; k++, i++) {
                if (i >= item_count) {
                    break;
                }
                a->pos.x = __fmadds(40.0f, (f32)k, 10.0f);
                a->pos.y = x;
                TWindowSubSymbolChatPartsSet::setup_part_sprites(a, b, c, (u16)i, *color, *flip_u, *flip_v, 0);
                draw_visible_window_entries(this, &entry_list, ctx);
            }
        }
    }
}

void TWindowSubSymbolChatParts::draw_preset_parts(WindowDrawContext *ctx) {
    s32 n;
    s32 i;
    s32 col;
    s32 row;
    TWindowItemTexture *e1;
    TWindowItemTexture *e2;
    TWindowItemTexture *e0;
    SymbolChatPayload *chat;
    SymbolChatPart *slot;
    u16 v;
    u8 flip;

    col = 0;
    row = 0;
    chat = &TWindowSubSymbolChat::get_instance()->payload;
    e1 = static_cast<TWindowItemTexture *>(get_array_entry(1));
    e2 = static_cast<TWindowItemTexture *>(get_array_entry(2));
    e0 = static_cast<TWindowItemTexture *>(get_array_entry(0));
    e1->texture = 10;
    e1->color = -1;
    e0->color = -1;
    e0->size.x = 32.0f;
    e0->size.y = 32.0f;
    e0->set_sprite_uv_from_pixels(185.0f, 22.0f);
    e0->texture = 0;
    e0->depth = 0.5f;
    e0->show();
    slot = chat->parts;
    n = TWindowSubSymbolChat::count_face_parts();
    e2->hide();
    for (i = 0; i < n; i++, slot++) {
        e0->pos.x = __fmadds(40.0f, (f32)col, 10.0f);
        e0->pos.y = __fmadds(40.0f, (f32)row, 9.0f);
        e1->pos.x = 16.0f + e0->pos.x;
        e1->pos.y = 16.0f + e0->pos.y;
        flip = slot->flags & 1;
        TWindowSubSymbolChatPartsSet::set_part_sprite(e1, slot->id, flip, (slot->flags >> 1) & 1);
        draw_visible_window_entries(this, &entry_list, ctx);
        if (++col >= 4) {
            col = 0;
            row++;
        }
    }
    i -= n;
    e0->texture = 10;
    for (; i < ARRAY_COUNT(chat->object_parts); i++) {
        v = chat->object_parts[i];
        if ((u8)v != 0xFF) {
            e1->pos.x = __fmadds(40.0f, (f32)col, 10.0f);
            e1->pos.y = __fmadds(40.0f, (f32)row, 9.0f);
            TWindowSubSymbolChatPartsSet::setup_part_sprites(e1, e2, e0, (u8)v, (v >> 8) & 7, (v >> 11) & 1,
                                                             (v >> 12) & 1, i);
            draw_visible_window_entries(this, &entry_list, ctx);
            if (++col >= 4) {
                col = 0;
                row++;
            }
        }
    }
}

void TWindowSubSymbolChatParts::draw_selected_cursor(WindowDrawContext *ctx) {
    NJS_POINT2 corner;
    corner.x = __fmadds(40.0f, (f32)(s8)this->cursor_col, 10.0f) - 3.0f;
    corner.y = __fmadds(40.0f, (f32)(s8)this->cursor_row, 9.0f) - 3.0f;
    draw_selection_corners(ctx, &corner.x, 38.0f, 0.1f);
}

void TWindowSubSymbolChatParts::update_cursor_input() {
    u8 col;
    u8 col_now;
    u8 row;
    u8 row_now;
    s8 rows;
    ControllerInputContext *input;
    input = &controller_input_state.controllers[0];
    if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT, 6, 1) ||
        test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard,
                                                 BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT, 6, 1)) {
        play_sound_effect(0x54100, 0, 0, 0);
        if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_RIGHT, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_RIGHT, 6, 1)) {
            cursor_col += 1;
        }
        if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_LEFT, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_LEFT, 6, 1)) {
            cursor_col -= 1;
        }
        col = cursor_col;
        if ((s8)col < 0) {
            cursor_col = (col + 4);
        }
        col_now = cursor_col;
        if ((s8)col_now >= 4) {
            cursor_col = (col_now - 4);
        }
        if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_UP, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
            cursor_row -= 1;
        }
        if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_DOWN, 6, 1) ||
            test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
            cursor_row += 1;
        }
        row = cursor_row;
        if ((s8)row < 0) {
            cursor_row = row + row_count;
        }
        row_now = cursor_row;
        rows = row_count;
        if ((s8)row_now >= rows) {
            cursor_row = row_now - rows;
        }
    }
}

void TWindowSubSymbolChatParts::scroll_to_cursor_row() {
    NJS_POINT2 v;
    f32 target = 16.0f + __fmadds(40.0f, (f32)(s8)cursor_row, 9.0f);
    target -= 81.0f;
    scroll_offset[1] += target - scroll_offset[1];
    v.x = 0.0f;
    v.y = frame_size.y - 10.0f - 16.0f;
    scrollbar->clamp_offset(scroll_offset, &v);
}

void TWindowSubSymbolChatParts::handle_add() {
    if (this->calc_symbol_index() >= this->item_count) {
        play_sound_effect(0x53F06, 0, 0, 0);
        return;
    }
    play_sound_effect(0x52D01, 0, 0, 0);
    this->result_flags |= 1;
    this->heading->set_state(HEADING_STATE_DECIDED);
}

void TWindowSubSymbolChatParts::add_part() {
    s32 symbol_index;

    symbol_index = this->calc_symbol_index();
    if (((s8)this->view_mode != SYMBOL_CHAT_PARTS_VIEW_FACE_PARTS) || (symbol_index >= (s16)this->item_count) ||
        (TWindowSubSymbolChat::count_instance_empty_slots() < 2)) {
        play_sound_effect(0x53F06, 0, 0, 0);
        return;
    }
    play_sound_effect(0x52D01, 0, 0, 0);
    *mirror_mode = 1;
    this->result_flags |= 1;
    this->heading->set_state(HEADING_STATE_DECIDED);
}

void TWindowSubSymbolChatParts::handle_cancel() {
    if (!this->is_confirmed()) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->result_flags |= 2;
    }
}

void TWindowSubSymbolChatParts::select_index_and_scroll(s32 symbol_index) {
    NJS_POINT2 v;

    if (symbol_index >= item_count) {
        symbol_index = item_count - 1;
    }
    cursor_row = symbol_index / 4;
    cursor_col = symbol_index % 4;
    scroll_offset[1] = 16.0f + __fmadds(40.0f, (f32)(s8)cursor_row, 9.0f);
    scroll_offset[1] -= 81.0f;
    v.x = 0.0f;
    v.y = frame_size.y - 10.0f - 16.0f;
    scrollbar->clamp_offset(scroll_offset, &v);
}

s32 TWindowSubSymbolChatParts::calc_symbol_index() {
    return (s8)this->cursor_col + ((s8)this->cursor_row * 4);
}

void TWindowSubSymbolChatParts::select_symbol_chat_slot() {
    s32 j;
    s32 i;
    s32 face_part_count;
    SymbolChatPreset *preset;
    i = calc_symbol_index();
    preset = TWindowSubSymbolChat::get_instance();
    face_part_count = TWindowSubSymbolChat::count_face_parts();
    if (face_part_count > i) {
        preset->remove_slot_shift_down(i);
        return;
    }
    i -= face_part_count;
    for (j = 0; j < 4; j += 1) {
        if (is_object_part_set(preset, j)) {
            if (i-- <= 0) {
                clear_object_part(preset, j);
                return;
            }
        }
    }
}

#pragma push
#pragma fp_contract on

void TWindowSubSymbolChatParts::update_row_count() {
    NJS_POINT2 extent;
    row_count = (s8)round_away_from_zero((f32)item_count / 4.0f);
    extent.x = 170.0f;
    extent.y = FUSED_MUL_ADD(40.0f, (f32)row_count, 18.0f);
    scrollbar->set_extent(&extent);
}

#pragma pop
