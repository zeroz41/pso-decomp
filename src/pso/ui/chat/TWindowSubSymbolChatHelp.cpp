#include "types.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/TWindowBase.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/chat/TWindowSubSymbolChatHelp.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>

#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/WindowLayout.h"
#include "fused.h"
#include "pso/system/ControllerInputState.h"

const char *TWindowSubSymbolChatHelp::class_name = "TWindowSubSymbolChatHelp";
const HelpIconUv symbol_chat_help_icon_uv_table[6] = {
    { 216.0f, 54.0f }, { 216.0f, 70.0f }, { 216.0f, 86.0f }, { 216.0f, 102.0f }, { 216.0f, 118.0f }, { 216.0f, 134.0f },
};
const HelpEntryUv symbol_chat_help_entry_uv_table[7] = {
    { 0.0f, 0.0f },  { 0.0f, 16.0f }, { 0.0f, 32.0f }, { 0.0f, 48.0f },
    { 0.0f, 64.0f }, { 0.0f, 80.0f }, { 0.0f, 96.0f },
};

WindowDescriptor symbol_chat_help_window_layout = {
    { 242.0f, 116.0f },
    50050.0f,
    NULL,
    3,
};

TWindowSubSymbolChatHelp::TWindowSubSymbolChatHelp(s8 *color, s32 *mirror_mode_flag)
    : TWindowBase(&symbol_chat_help_window_layout, 4, get_window_layout_position(126)) {
    m_name = class_name;
    feature_flags = 0;
    color_selection = color;
    mirror_mode = mirror_mode_flag;
    flip_u = NULL;
    flip_v = NULL;
}

TWindowSubSymbolChatHelp::~TWindowSubSymbolChatHelp() {}

void TWindowSubSymbolChatHelp::run_task() {
    handle_color_input();
    handle_toggle_input();
    update_window();
}

void TWindowSubSymbolChatHelp::render() {
    WindowDrawContext *entry = draw_default_entry();
    draw_window_frame(entry);
    draw_help_entries(entry);
}

void TWindowSubSymbolChatHelp::handle_color_input() {
    if ((feature_flags & 2) && test_pressed_buttons_with_cstick(&controller_input_state.controllers[0], BUTTON_Y)) {
        ++*color_selection;
        s8 *color = color_selection;
        if (*color >= 8) {
            *color -= 8;
        }
    }
}

void TWindowSubSymbolChatHelp::handle_toggle_input() {
    s32 *flip_u_flag;
    s32 *flip_v_flag;
    ControllerInputContext *context;

    if (this->feature_flags & 4) {
        context = &controller_input_state.controllers[0];
        if (test_pressed_buttons_with_cstick(context, BUTTON_R)) {
            flip_u_flag = flip_u;
            if ((s32)*flip_u_flag != 0) {
                *flip_u_flag = 0;
            } else {
                *flip_u_flag = 1;
            }
        }
        if (test_pressed_buttons_with_cstick(context, BUTTON_L)) {
            flip_v_flag = flip_v;
            if ((s32)*flip_v_flag != 0) {
                *flip_v_flag = 0;
                return;
            }
            *flip_v_flag = 1;
        }
    }
}

void TWindowSubSymbolChatHelp::draw_help_entries(WindowDrawContext *context) {
    if (context->open_tick >= 0) {
        begin_screen_draw(1);
        set_texture_list(hud_texlist);
        set_draw_texture_and_color(2, -1);
        draw_help_icon(context, 0, -1);
        draw_help_icon(context, 1, -1);
        if (this->feature_flags & 1) {
            draw_help_icon(context, 2, -1);
        } else {
            draw_help_icon(context, 2, (s32)0xFF808080);
        }
        if (this->feature_flags & 2) {
            draw_help_icon(context, 3, -1);
        } else {
            draw_help_icon(context, 3, (s32)0xFF808080);
        }
        if (this->feature_flags & 4) {
            draw_help_icon(context, 4, -1);
            draw_help_icon(context, 5, -1);
        } else {
            draw_help_icon(context, 4, (s32)0xFF808080);
            draw_help_icon(context, 5, (s32)0xFF808080);
        }
        draw_color_palette(context);
        end_screen_draw();
        begin_screen_draw(1);
        TWindowSubStatusDisp::begin_render();
        set_draw_texture_and_color(1, -1);
        draw_help_entry(context, 0, -1);
        draw_help_entry(context, 1, -1);
        if (this->feature_flags & 1) {
            draw_help_entry(context, 2, -1);
        } else {
            draw_help_entry(context, 2, (s32)0xFF808080);
        }
        if (this->feature_flags & 2) {
            draw_help_entry(context, 3, -1);
        } else {
            draw_help_entry(context, 3, (s32)0xFF808080);
        }
        if (this->feature_flags & 4) {
            draw_help_entry(context, 4, -1);
            draw_help_entry(context, 5, -1);
        } else {
            draw_help_entry(context, 4, (s32)0xFF808080);
            draw_help_entry(context, 5, (s32)0xFF808080);
        }
        end_screen_draw();
    }
}

void TWindowSubSymbolChatHelp::draw_help_icon(WindowDrawContext *context, s32 row, s32 color) {
    TexturedQuad q;
    const HelpIconUv *uv = &symbol_chat_help_icon_uv_table[row];
    f32 scale = -1.0f / (0.1794f + context->depth);
    set_constant_material_color(color);
    q.x0 = context->inner_position.x;
    q.y0 = __fmadds(16.0f, (f32)row, context->inner_position.y);
    q.x1 = 16.0f + q.x0;
    q.y1 = 16.0f + q.y0;
    q.u0 = uv->u / 256.0f;
    q.v0 = uv->v / 256.0f;
    q.u1 = (16.0f + uv->u) / 256.0f;
    q.v1 = (16.0f + uv->v) / 256.0f;
    context->transform_quad(&q);
    draw_textured_quad_at_depth((f32 *)&q, scale);
}

void TWindowSubSymbolChatHelp::draw_help_entry(WindowDrawContext *context, s32 row, s32 color) {
    TexturedQuad q;
    const HelpEntryUv *uv;
    f32 scale;
    s32 idx = row;
    if (row == 2 && *mirror_mode == 1) {
        idx = 6;
    }
    uv = &symbol_chat_help_entry_uv_table[idx];
    scale = -1.0f / (0.1794f + context->depth);
    set_constant_material_color(color);
    q.x0 = 16.0f + context->inner_position.x;
    q.y0 = __fmadds(16.0f, (f32)row, context->inner_position.y);
    q.x1 = 231.0f + q.x0;
    q.y1 = 16.0f + q.y0;
    q.u0 = uv->u / 256.0f;
    q.v0 = uv->v / 256.0f;
    q.u1 = (231.0f + uv->u) / 256.0f;
    q.v1 = (16.0f + uv->v) / 256.0f;
    context->transform_quad(&q);
    draw_textured_quad_at_depth((f32 *)&q, scale);
}

#pragma push
#pragma fp_contract on

void TWindowSubSymbolChatHelp::draw_color_palette(WindowDrawContext *context) {
    TexturedQuad q;
    f32 scale = -1.0f / (0.1794f + context->depth);
    s32 i;
    s32 t;
    q.u0 = 0.9375f;
    q.v0 = 0.15234375f;
    q.u1 = 0.9921875f;
    q.v1 = 0.20703125f;
    for (i = 0; i < 8; i++) {
        if (feature_flags & 2) {
            t = TWindowSubSymbolChatPartsSet::get_parts_color(i);
        } else {
            t = get_chat_help_color(i);
        }
        set_constant_material_color(t);
        q.x0 = FUSED_ADD_MUL(112.0f + context->inner_position.x, 12.0f, (f32)i);
        q.y0 = 50.0f + context->inner_position.y;
        q.x1 = 14.0f + q.x0;
        q.y1 = 14.0f + q.y0;
        context->transform_quad(&q);
        draw_textured_quad_at_depth((f32 *)&q, scale);
    }
    if (feature_flags & 2) {
        set_constant_material_color(-1);
    } else {
        set_constant_material_color(0xFF808080);
    }
    q.x0 = __fmadds(12.0f, (f32)*color_selection, 112.0f + context->inner_position.x);
    q.y0 = 50.0f + context->inner_position.y;
    q.x1 = 14.0f + q.x0;
    q.y1 = 14.0f + q.y0;
    q.u0 = 0.87109375f;
    q.v0 = 0.15234375f;
    q.u1 = 0.92578125f;
    q.v1 = 0.20703125f;
    context->transform_quad(&q);
    draw_textured_quad_at_depth((f32 *)&q, scale);
}

#pragma pop
