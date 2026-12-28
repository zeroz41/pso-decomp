#include "pso/system/TextGroup.h"
#include "pso/ui/chat/SymbolChatPreset.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "pso/system/SoundEffect.h"
#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/chat/TWindowSubSymbolChatFaceType.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/chat/TWindowChatSymbol.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/HeadingEntry.h"

#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/vector.h"
#include "ArrayCount.h"
#include "pso/system/ControllerInputState.h"

const char *TWindowSubSymbolChatPartsSet::class_name = "TWindowSubSymbolChatPartsSet";
static const NJS_POINT2 parts_set_window_size = { 178.0f, 188.0f };

TWindowSubSymbolChatPartsSet::TWindowSubSymbolChatPartsSet(const NJS_POINT2 *position, s16 index, s32 *flip_u,
                                                           s32 *flip_v)
    : TWindowChatSymbol(position, &parts_set_window_size) {
    m_name = class_name;
    set_depth(50030.0f);
    result_flags = 0;
    cursor_x = 0;
    cursor_y = 0;
    part_id = index;
    color_out = NULL;
    flip_u_out = flip_u;
    flip_v_out = flip_v;
    WindowHeading *heading =
        new WindowHeading(TWindowSubStatusDisp::get_message_10(TEXT_MENU_PARTS_SET_TITLE), client_index);
    heading_display = heading;
    offset_x = 21.0f;
    offset_y = 49.0f;
    scale = 1.0f;
    window_flags |= 0x40;
    set_selection(TWindowSubSymbolChat::get_instance());
}

TWindowSubSymbolChatPartsSet::~TWindowSubSymbolChatPartsSet() {
    delete heading_display;
}

void TWindowSubSymbolChatPartsSet::run_task() {
    if (!(this->window_flags & 2)) {
        this->open_tick = 0x01000000;
    }
    if (!this->is_active()) {
        handle_cursor_input();
        if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_A) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_A)) {
            handle_decide();
        }
        if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_B) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
            handle_cancel();
        }
    }
    toggle_selected_part();
    this->update_part_sprites();
    if ((f32)this->open_tick >= 7.5f) {
        this->heading_display->update();
    }
    update_window();
    this->update_window_entry_list(&entry_list);
}

void TWindowSubSymbolChatPartsSet::render() {
    NJS_POINT2 saved_pos;
    NJS_POINT2 saved_scale;
    f32 ctx;
    WindowDrawContext *c_arg;

    c_arg = reinterpret_cast<WindowDrawContext *>(draw_default_entry());
    copy_vec2(&saved_pos, &c_arg->inner_x);
    copy_vec2(&saved_scale, c_arg->scale);
    if (c_arg->open_tick < 0) {
        c_arg->scale[0] = (f32)this->open_tick / 7.5f;
        c_arg->scale[1] = c_arg->scale[0];
    }
    draw_quest_message_frame(c_arg);
    c_arg->inner_x += this->offset_x;
    c_arg->inner_y += this->offset_y;
    c_arg->scale[0] *= this->scale;
    ctx = c_arg->scale[1];
    c_arg->scale[1] = ctx * this->scale;
    draw_visible_window_entries(this, &this->entry_list, c_arg);
    this->draw_selected_part_cursor(c_arg);
    copy_vec2(&c_arg->inner_x, &saved_pos);
    copy_vec2(c_arg->scale, &saved_scale);
    this->heading_display->render(c_arg);
}

void TWindowSubSymbolChatPartsSet::handle_cursor_input() {
    s16 x;
    ControllerInputContext *camera_ctrl = &controller_input_state.controllers[0];
    if (test_held_buttons_with_cstick(camera_ctrl, BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT) ||
        test_held_buttons_with_sticks(&controller_input_state.keyboard,
                                      BUTTON_UP | BUTTON_DOWN | BUTTON_LEFT | BUTTON_RIGHT)) {
        if (test_held_buttons_with_cstick(camera_ctrl, BUTTON_RIGHT) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_RIGHT)) {
            this->cursor_x += 1;
        }
        if (test_held_buttons_with_cstick(camera_ctrl, BUTTON_LEFT) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_LEFT)) {
            this->cursor_x -= 1;
        }
        if (test_held_buttons_with_cstick(camera_ctrl, BUTTON_UP) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_UP)) {
            this->cursor_y -= 1;
        }
        if (test_held_buttons_with_cstick(camera_ctrl, BUTTON_DOWN) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_DOWN)) {
            this->cursor_y += 1;
        }
        switch (selection_mode) {
        case SYMBOL_CHAT_PARTS_SET_ADD_FACE_PART:
        case SYMBOL_CHAT_PARTS_SET_MOVE_FACE_PART:
            if (cursor_x < 0) {
                cursor_x = 0;
            }
            if (cursor_x >= 64) {
                cursor_x = 63;
            }
            if (cursor_y < 0) {
                cursor_y = 0;
            }
            if (cursor_y >= 64) {
                cursor_y = 63;
            }
            break;
        case SYMBOL_CHAT_PARTS_SET_ADD_OBJECT_PART:
        case SYMBOL_CHAT_PARTS_SET_MOVE_OBJECT_PART:
            if (cursor_x < 0) {
                cursor_x = 0;
            }
            if (cursor_x >= 2) {
                cursor_x = 1;
            }
            if (cursor_y < 0) {
                cursor_y = 0;
            }
            if (cursor_y >= 2) {
                cursor_y = 1;
            }
            x = cursor_x;
            first_part_index = x + cursor_y * 2;
            update_visibility();
            break;
        }
    }
}

void TWindowSubSymbolChatPartsSet::toggle_selected_part() {
    switch (selection_mode) {
    case SYMBOL_CHAT_PARTS_SET_ADD_FACE_PART:
    case SYMBOL_CHAT_PARTS_SET_MOVE_FACE_PART:
        if ((u32)second_part_index < 12 &&
            test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_X)) {
            if (*mirror_mode_out != 0) {
                *mirror_mode_out = 0;
            } else {
                *mirror_mode_out = 1;
            }
        }
        break;
    case SYMBOL_CHAT_PARTS_SET_ADD_OBJECT_PART:
        break;
    case SYMBOL_CHAT_PARTS_SET_MOVE_OBJECT_PART:
        break;
    }
}

void TWindowSubSymbolChatPartsSet::update_part_sprites() {
    TWindowItemTexture *e2;
    TWindowItemTexture *b3;
    TWindowItemTexture *a1;
    TWindowItemTexture *a3;
    TWindowItemTexture *b1;
    TWindowItemTexture *e;
    TWindowItemTexture *c;
    switch (selection_mode) {
    case SYMBOL_CHAT_PARTS_SET_ADD_FACE_PART:
    case SYMBOL_CHAT_PARTS_SET_MOVE_FACE_PART:
        e = get_entry_offset_d(first_part_index);
        set_pos(e, cursor_x, cursor_y);
        set_part_sprite(e, part_id, *flip_u_out, *flip_v_out);
        if (*mirror_mode_out != 0) {
            e2 = get_entry_offset_d((u32)second_part_index);
            e2->flags &= ~2;
            set_pos(e2, (s16)(64 - cursor_x), cursor_y);
            set_part_sprite(e2, part_id, *flip_u_out == 0, *flip_v_out);
        } else if ((u32)second_part_index < 12) {
            get_entry_offset_d((u32)second_part_index)->flags |= 2;
        }
        break;
    case SYMBOL_CHAT_PARTS_SET_MOVE_OBJECT_PART:
        a3 = get_part_sprite((u32)second_part_index);
        b3 = get_parts_entry(second_part_index);
        c = get_shortcut_icon_entry(this, second_part_index);
        setup_part_sprites(a3, b3, c, 0xFF, 0, 0, 0, 0);
    case SYMBOL_CHAT_PARTS_SET_ADD_OBJECT_PART:
        a1 = get_part_sprite(first_part_index);
        b1 = get_parts_entry(first_part_index);
        c = get_shortcut_icon_entry(this, first_part_index);
        setup_part_sprites(a1, b1, c, part_id, *color_out, *flip_u_out, *flip_v_out, first_part_index);
        break;
    }
}

void TWindowSubSymbolChatPartsSet::handle_decide() {
    play_sound_effect(0x52D01, 0, 0, 0);
    this->result_flags |= 1;
    this->heading_display->set_state(HEADING_STATE_DECIDED);
}

void TWindowSubSymbolChatPartsSet::handle_cancel() {
    if (!is_active()) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->result_flags |= 2;
    }
}

void TWindowSubSymbolChatPartsSet::draw_selected_part_cursor(WindowDrawContext *ctx) {
    NJS_POINT2 corner;
    TWindowItemTexture *e;
    switch (selection_mode) {
    case SYMBOL_CHAT_PARTS_SET_ADD_OBJECT_PART:
    case SYMBOL_CHAT_PARTS_SET_MOVE_OBJECT_PART:
        e = get_part_sprite(first_part_index);
        corner.x = e->x - 3.0f;
        corner.y = e->y - 3.0f;
        draw_selection_corners(ctx, &corner.x, 38.0f, 0.1f);
        break;
    case SYMBOL_CHAT_PARTS_SET_ADD_FACE_PART:
    case SYMBOL_CHAT_PARTS_SET_MOVE_FACE_PART:
        return;
    }
}

void TWindowSubSymbolChatPartsSet::start_face_part_placement(s32 *mirror_mode) {
    s32 sel;
    TWindowItemTexture *parts_entry;
    TWindowItemTexture *second_entry;
    TWindowItemTexture *third_entry;
    SymbolChatPreset *instance;
    mirror_mode_out = mirror_mode;
    scale = 2.0f;
    if (((s32)*mirror_mode) == 1) {
        cursor_x = 20;
        cursor_y = 32;
    } else {
        cursor_x = 32;
        cursor_y = 32;
    }
    sel = 0;
    do {
        parts_entry = this->get_part_sprite(sel);
        second_entry = this->get_parts_entry(sel);
        third_entry = get_shortcut_icon_entry(this, sel);
        sel += 1;
        parts_entry->flags |= 2;
        second_entry->flags |= 2;
        third_entry->flags |= 2;
    } while (sel < 4);
    instance = TWindowSubSymbolChat::get_instance();
    first_part_index = instance->find_free_entry(0);
    second_part_index = instance->find_free_entry((first_part_index) + 1);
    selection_mode = SYMBOL_CHAT_PARTS_SET_ADD_FACE_PART;
    update_part_sprites();
}

void TWindowSubSymbolChatPartsSet::start_object_part_placement(s8 *color) {
    first_part_index = 0;
    color_out = color;
    selection_mode = SYMBOL_CHAT_PARTS_SET_ADD_OBJECT_PART;
    update_part_sprites();
}

s32 TWindowSubSymbolChatPartsSet::start_part_move(s8 *color, s32 *mirror_mode) {
    SymbolChatPayload *data_ptr;
    s32 i;
    s16 part_index;
    s32 face_part_count;
    s32 skip;
    s32 j;
    TWindowItemTexture *part_flags;
    TWindowItemTexture *second_entry;
    TWindowItemTexture *third_entry;
    u16 object_part;
    u32 sign;
    const SymbolChatPart *part;
    SymbolChatPreset *instance;
    mirror_mode_out = mirror_mode;
    *(mirror_mode_out) = 0;
    instance = TWindowSubSymbolChat::get_instance();
    data_ptr = instance->get_data_ptr();
    face_part_count = TWindowSubSymbolChat::count_face_parts();
    part_index = part_id;
    if (face_part_count > part_index) {
        scale = 2.0f;
        part = &data_ptr->parts[part_index];
        first_part_index = (s32)part_id;
        second_part_index = instance->find_free_entry(0);
        i = 0;
        part_id = (s16)part->id;
        cursor_x = (s16)part->x;
        cursor_y = (s16)part->y;
        *flip_u_out = part->flags & 1;
        *flip_v_out = (part->flags >> 1U) & 1;
        do {
            part_flags = get_part_sprite(i);
            second_entry = get_parts_entry(i);
            third_entry = get_shortcut_icon_entry(this, i);
            i += 1;
            part_flags->flags |= 2;
            second_entry->flags |= 2;
            third_entry->flags |= 2;
        } while (i < 4);
        selection_mode = SYMBOL_CHAT_PARTS_SET_MOVE_FACE_PART;
        return 0;
    }
    color_out = color;
    selection_mode = SYMBOL_CHAT_PARTS_SET_MOVE_OBJECT_PART;
    skip = part_id - face_part_count;
    for (j = 0; j < ARRAY_COUNT(data_ptr->object_parts); j++) {
        if (is_object_part_set(instance, j)) {
            if (skip-- <= 0) {
                sign = (u32)j >> 31U;
                object_part = data_ptr->object_parts[j];
                first_part_index = j;
                second_part_index = j;
                cursor_x = ((j & 1) ^ sign) - sign;
                cursor_y = j / 2;
                part_id = (s16)(u8)object_part;
                *color_out = (object_part >> 8U) & 7;
                *flip_u_out = (object_part >> 11U) & 1;
                *flip_v_out = (object_part >> 12U) & 1;
                return 1;
            }
        }
    }
    return 1;
}
