#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/TWindowSubAreaMapDisp.h"
#include "pso/ui/window/TWindowArea.h"
#include "pso/object/DisplayNames.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/window/WindowTextDraw.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include <ginja/TextureState.h>
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/map/FloorArea.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/object/base/TObjAction.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <string.h>
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/system/GameModeQueries.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/network/client_id.h"
#include "pso/ui/window/HeadingEntry.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/ControllerInputState.h"

WindowDescriptor TWindowSubAreaMapDisp::window_parameters = {
    { 610.0f, 188.0f },
    50150.0f,
    NULL,
    3,
};

const char *TWindowSubAreaMapDisp::class_name = "TWindowSubAreaMapDisp";

int get_window_count_ratio_value(void) {
    return TWindowArea::count_ratio_value;
}

void TRaderMapCore::clear() {
    view_mode = RADAR_VIEW_FOLLOW;
}

void TWindowCtrl::clear_area_map_open() {
    if (instance != NULL) {
        instance->flags &= ~FLAG_AREA_MAP_OPEN;
    }
}

void TWindowCtrl::set_area_map_open() {
    if (instance != NULL) {
        instance->flags |= FLAG_AREA_MAP_OPEN;
    }
}

TWindowSubAreaMapDisp::TWindowSubAreaMapDisp()
    : TWindowBase(&TWindowSubAreaMapDisp::window_parameters, (s16)local_client_id, get_window_layout_position(89)) {
    s32 title_len;
    WindowHeading *display;
    const char *str;

    this->m_name = class_name;
    if (get_game_play_mode() == GAME_PLAY_MODE_CHALLENGE) {
        text_builder_reset();
        text_builder_append(get_message_text(TEXT_GAME_MESSAGES_AREA));
        append_text_space();
        append_padded_number(get_window_count_ratio_value(), 2U);
        str = get_shared_text_buffer();
    } else {
        str = get_floor_destination_name(get_current_floor_area());
    }
    title_len = measure_string_len(str);
    title = new char[title_len + 1];
    strncpy(title, str, (u32)title_len + 1);
    display = new WindowHeading(title, client_index);
    heading = display;
    this->manual_scroll = 0;
}

TWindowSubAreaMapDisp::~TWindowSubAreaMapDisp() {
    if (title != NULL) {
        delete[] title;
        title = NULL;
    }
    if (this->manual_scroll != 0) {
        TWindowCtrl::clear_area_map_open();
        TRaderMapCore::clear();
    }
    delete heading;
}

void TWindowSubAreaMapDisp::run_task() {
    update_window();
    this->update_visibility();
    this->update_manual_scroll();
    if ((f32)this->open_tick >= 7.5f) {
        heading->update();
    }
}

void TWindowSubAreaMapDisp::render() {
    WindowDrawContext *context = draw_default_entry();
    draw_window_frame(context);
    heading->render(context);
    if (this->manual_scroll != 0) {
        draw_zoom_button_hints(context);
        draw_pan_arrows(context);
    }
}

void TWindowSubAreaMapDisp::draw_zoom_button_hints(WindowDrawContext *context) {
    NJS_POINT2 pos;
    s32 color;
    f32 scale;

    scale = -1.0f / (0.1794f + context->depth);
    if (context->open_tick < 6) {
        color = ((s32)(0.16666667f * (f32)(context->open_tick * 0xFF)) << 24) | 0xFFFFFF;
    } else {
        color = -1;
    }
    set_text_draw_params(context, 0, 0, scale, 100000.0f);
    pos.x = 487.0f + context->clip_x0;
    pos.y = 41.0f + context->clip_y0;
    draw_window_text((f32 *)&pos, TWindowSubStatusDisp::get_message_10(TEXT_MENU_L_BUTTON_ZOOM_IN), color, 0,
                     1000000.0f);
    pos.y = 97.0f + context->clip_y0;
    draw_window_text((f32 *)&pos, TWindowSubStatusDisp::get_message_10(TEXT_MENU_R_BUTTON_ZOOM_OUT), color, 0,
                     1000000.0f);
}

void TWindowSubAreaMapDisp::draw_pan_arrows(WindowDrawContext *context) {
    TexturedQuad r;
    s32 color;
    f32 scale;

    scale = -1.0f / (0.1794f + context->depth);
    if (context->open_tick < 6) {
        color = ((s32)(0.16666667f * (f32)(context->open_tick * 0xFF)) << 24) | 0xFFFFFF;
    } else {
        color = -1;
    }
    begin_screen_draw(1);
    set_texture_list(hud_texlist);
    set_draw_texture_and_color(0, color);
    r.x0 = 16.0f;
    r.y0 = 346.0f;
    r.x1 = 12.0f + r.x0;
    r.y1 = 14.0f + r.y0;
    r.u0 = 0.87109375f;
    r.v0 = 0.1640625f;
    r.u1 = 0.91796875f;
    r.v1 = 0.21875f;
    context->transform_quad(&r);
    draw_textured_quad_at_depth(&r.x0, scale);
    r.x0 = 484.0f;
    r.y0 = 346.0f;
    r.x1 = 12.0f + r.x0;
    r.y1 = 14.0f + r.y0;
    r.u0 = 0.9296875f;
    r.u1 = 0.9765625f;
    context->transform_quad(&r);
    draw_textured_quad_at_depth(&r.x0, scale);
    r.x0 = 249.0f;
    r.y0 = 272.0f;
    r.x1 = 14.0f + r.x0;
    r.y1 = 12.0f + r.y0;
    r.u0 = 0.9375f;
    r.v0 = 0.0f;
    r.u1 = 0.9921875f;
    r.v1 = 0.046875f;
    context->transform_quad(&r);
    draw_textured_quad_at_depth(&r.x0, scale);
    r.x0 = 249.0f;
    r.y0 = 420.0f;
    r.x1 = 14.0f + r.x0;
    r.y1 = 12.0f + r.y0;
    r.v0 = 0.109375f;
    r.v1 = 0.15625f;
    context->transform_quad(&r);
    draw_textured_quad_at_depth(&r.x0, scale);
    end_screen_draw();
}

void TWindowSubAreaMapDisp::update_visibility() {
    if (this->manual_scroll != 0) {
        if (this->is_closed()) {
            this->manual_scroll = 0;
            TWindowCtrl::clear_area_map_open();
            TRaderMapCore::clear();
        }
    } else if (!(this->window_flags & 2) && !this->is_closed()) {
        this->manual_scroll = 1;
        TRaderMapCore::open_free_map_view();
        TRaderMapCore::show_radar();
        TWindowCtrl::set_area_map_open();
        {
            f32 c = 0.0f;
            this->pan_x_speed = c;
            this->pan_y_speed = c;
            this->zoom_speed = c;
        }
    }
}

void TWindowSubAreaMapDisp::update_manual_scroll() {
    ControllerInputContext *pad;
    if (this->manual_scroll != 0) {
        pad = &controller_input_state.controllers[0];
        if (test_held_buttons_with_cstick(pad, BUTTON_UP) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_UP)) {
            this->pan_y_speed += 6.0f;
        }
        if (test_held_buttons_with_cstick(pad, BUTTON_DOWN) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_DOWN)) {
            this->pan_y_speed -= 6.0f;
        }
        if (test_held_buttons_with_cstick(pad, BUTTON_LEFT) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_LEFT)) {
            this->pan_x_speed += 6.0f;
        }
        if (test_held_buttons_with_cstick(pad, BUTTON_RIGHT) ||
            test_held_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_RIGHT)) {
            this->pan_x_speed -= 6.0f;
        }
        if (test_held_buttons_with_cstick(pad, BUTTON_L)) {
            this->zoom_speed -= 6.0f;
        }
        if (test_held_buttons_with_cstick(pad, BUTTON_R)) {
            this->zoom_speed += 6.0f;
        }
        TRaderMapCore::pan_horizontal(this->pan_x_speed);
        TRaderMapCore::pan_vertical(this->pan_y_speed);
        TRaderMapCore::add_zoom_distance(this->zoom_speed);
        this->pan_x_speed *= 0.8f;
        this->pan_y_speed *= 0.8f;
        this->zoom_speed *= 0.8f;
    }
}
