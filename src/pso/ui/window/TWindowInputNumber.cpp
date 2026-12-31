#include "pso/system/SoundEffect.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowItemNumber.h"
#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/TWindowInputNumber.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/TWindowSubMag.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowChoiceSetting.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include <ginja/TextureState.h>
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/ControllerInput.h"
#include <ginja/ScreenQuadDraw.h>
#include "pso/ui/window/HeadingEntry.h"

const char *TWindowInputNumber::class_name = "TWindowInputNumber";
// Value of one step at each digit position (1 .. 1000000).
static const s32 number_input_decimal_place_values[7] = { 1, 10, 100, 1000, 10000, 100000, 1000000 };

InputNumberWindowLayout window_input_number_layout_entries = {
    1,
    6,
    { LAYOUT_RECORD_NUMBER, { 52.0f, 18.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
};

WindowDescriptor window_input_number_layout = {
    { 104.0f, 74.0f },
    50050.0f,
    &window_input_number_layout_entries,
    3,
};

static const ArrowUVs arrow_uvs = { { { 224.0f, 0.0f }, { 240.0f, 0.0f } } };

s32 TWindowInputNumber::test_keyboard_press_or_repeat(s32 buttons) {
    if (this->inputFlags & INPUT_FLAG_KEYBOARD_IGNORED) {
        return 0;
    }
    return test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, buttons, 6, 1);
}

s32 TWindowInputNumber::test_keyboard_pressed(s32 buttons) {
    if (this->inputFlags & INPUT_FLAG_KEYBOARD_IGNORED) {
        return 0;
    }
    return test_pressed_buttons_with_sticks(&controller_input_state.keyboard, buttons);
}

TWindowInputNumber::TWindowInputNumber(const NJS_POINT2 *position, s32 low, s32 high, s32 initial, s16 client)
    : TWindowBase(&window_input_number_layout, client, position) {
    m_name = class_name;
    client_index = client;
    inputFlags = 0;
    selectedDigit = 0;
    minimum = low;
    maximum = high;
    value = initial;
    heading = 0;
    scaleX = 1.0f;
    scaleY = 1.0f;
    calc_digit_count();
    refresh_digit_entries();
    align_digits();
}

TWindowInputNumber::~TWindowInputNumber() {
    if (heading != NULL) {
        delete heading;
    }
}

void TWindowInputNumber::run_task() {
    s32 port;
    WindowHeading *heading_window;
    ControllerInputContext *input;
    ControllerInputContext *pad;
    ControllerInputContext *context;

    port = is_player_input_active(client_index);
    if (!(window_flags & 2)) {
        open_tick = 0x01000000;
    }
    if (!is_confirmed() && !(inputFlags & INPUT_FLAG_INPUT_DISABLED) && is_open_and_unblocked()) {
        if (inputFlags & INPUT_FLAG_CURSOR_IGNORES_MAIN_STICK) {
            input = &controller_input_state.controllers[port];
            if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_UP, 6, 1) ||
                test_keyboard_press_or_repeat(BUTTON_UP)) {
                increment_digit();
            }
            if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_DOWN, 6, 1) ||
                test_keyboard_press_or_repeat(BUTTON_DOWN)) {
                decrement_digit();
            }
            if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_LEFT, 6, 1) ||
                test_keyboard_press_or_repeat(BUTTON_LEFT)) {
                move_cursor_left();
            }
            if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_RIGHT, 6, 1) ||
                test_keyboard_press_or_repeat(BUTTON_RIGHT)) {
                move_cursor_right();
            }
        } else {
            pad = &controller_input_state.controllers[port];
            if (test_buttons_press_or_repeat_with_sticks(pad, BUTTON_UP, 6, 1) ||
                test_keyboard_press_or_repeat(BUTTON_UP)) {
                increment_digit();
            }
            if (test_buttons_press_or_repeat_with_sticks(pad, BUTTON_DOWN, 6, 1) ||
                test_keyboard_press_or_repeat(BUTTON_DOWN)) {
                decrement_digit();
            }
            if (test_buttons_press_or_repeat_with_sticks(pad, BUTTON_LEFT, 6, 1) ||
                test_keyboard_press_or_repeat(BUTTON_LEFT)) {
                move_cursor_left();
            }
            if (test_buttons_press_or_repeat_with_sticks(pad, BUTTON_RIGHT, 6, 1) ||
                test_keyboard_press_or_repeat(BUTTON_RIGHT)) {
                move_cursor_right();
            }
        }
        context = &controller_input_state.controllers[port];
        if (test_pressed_buttons_with_cstick(context, BUTTON_A) || test_keyboard_pressed(4)) {
            confirm_input();
        }
        if (test_pressed_buttons_with_cstick(context, BUTTON_B) || test_keyboard_pressed(2)) {
            cancel();
        }
    }
    heading_window = heading;
    if ((heading_window != NULL) && ((f32)open_tick >= 7.5f)) {
        heading_window->update();
    }
    update_window();
    update_fade();
    update_window_entry_list(&entry_list);
}

void TWindowInputNumber::render() {
    WindowDrawContext *context = setup_window_draw_context(&scaleX);
    draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
    draw_arrows(context, static_cast<TWindowItemNumber *>(get_array_entry(selectedDigit)), is_confirmed());
    WindowHeading *heading_window = heading;
    if (heading_window != NULL) {
        heading_window->render(context);
    }
}

void TWindowInputNumber::draw_arrows(WindowDrawContext *ctx, TWindowItemNumber *digit, int confirmed) {
    ArrowUVs uvs = arrow_uvs;
    ArrowUV *uv;
    TexturedQuad q;
    f32 x;
    f32 y;
    f32 depth;

    if (ctx->open_tick < 0) {
        return;
    }
    uv = &uvs.uv[0];
    if (confirmed != 0) {
        uv = &uvs.uv[1];
    }
    x = __fnmsubs(0.5f, digit->width, ctx->inner_position.x + digit->x) - 7.0f - 1.0f;
    y = ctx->inner_position.y + digit->y;
    depth = -1.0f / (0.22424999f + ctx->depth);
    begin_screen_draw(1);
    set_texture_list(hud_texlist);
    set_draw_texture_and_color(0, -1);
    q.x0 = x;
    q.y0 = y - 15.0f;
    q.x1 = 14.0f + q.x0;
    q.y1 = 12.0f + q.y0;
    q.u0 = uv->u / 256.0f;
    q.v0 = uv->v / 256.0f;
    q.u1 = (14.0f + uv->u) / 256.0f;
    q.v1 = (12.0f + uv->v) / 256.0f;
    ctx->transform_quad(&q);
    draw_textured_quad_at_depth(&q.x0, depth);
    q.x0 = x;
    q.y0 = 25.0f + y;
    q.x1 = 14.0f + q.x0;
    q.y1 = 12.0f + q.y0;
    q.u0 = uv->u / 256.0f;
    q.v0 = (28.0f + uv->v) / 256.0f;
    q.u1 = (14.0f + uv->u) / 256.0f;
    q.v1 = (28.0f + (12.0f + uv->v)) / 256.0f;
    ctx->transform_quad(&q);
    draw_textured_quad_at_depth(&q.x0, depth);
    q.x0 = x;
    q.y0 = 19.0f + y;
    q.x1 = 14.0f + q.x0;
    q.y1 = 12.0f + q.y0;
    q.u0 = uv->u / 256.0f;
    q.v0 = (13.0f + uv->v) / 256.0f;
    q.u1 = (14.0f + uv->u) / 256.0f;
    q.v1 = (13.0f + (12.0f + uv->v)) / 256.0f;
    ctx->transform_quad(&q);
    draw_textured_quad_at_depth(&q.x0, depth);
    end_screen_draw();
}

void TWindowInputNumber::calc_digit_count() {
    s32 i = 0;
    digitCount = 0;
    while (i < 6) {
        if (maximum < number_input_decimal_place_values[i]) {
            break;
        }
        digitCount = i;
        i++;
    }
    digitCount++;
}

void TWindowInputNumber::refresh_digit_entries() {
    s32 i;
    TWindowItemNumber *entry;
    s32 rest;

    i = 0;
    rest = value;
    do {
        entry = static_cast<TWindowItemNumber *>(get_array_entry(i));
        entry->value = rest % 10;
        entry->calc_size();
        rest /= 10;
        i++;
    } while ((u32)i < 6U);
}

void TWindowInputNumber::align_digits() {
    s32 i = 0;
    f32 step;
    f32 scale = 0.5f;
    f32 pos;
    step = 12.0f;
    pos = __fmadds(scale, target_size.x - 8.0f, scale * (f32)(digitCount * 12));
    pos -= 6.0f;
    for (; i < digitCount; i++) {
        TWindowItemNumber *d = static_cast<TWindowItemNumber *>(get_array_entry(i));
        d->x = __fmadds(scale, d->width, pos);
        pos -= step;
    }
    for (; i < 6; i++) {
        TWindowItemNumber *d = static_cast<TWindowItemNumber *>(get_array_entry(i));
        d->flags |= 2;
    }
}

void TWindowInputNumber::create(const char *title) {
    WindowHeading *created;

    if (this->heading == NULL) {
        created = new WindowHeading(title, this->client_index);
        this->heading = created;
        this->window_flags |= 0x40;
        this->target_size.y += 6.0f;
    }
}

void TWindowInputNumber::set_value(f32 value) {
    this->target_size.x = value;
    save_position();
    align_digits();
}

void TWindowInputNumber::move_cursor_left() {
    s8 digits;

    play_sound_effect(0x54100, 0, 0, 0);
    this->selectedDigit += 1;
    if (this->selectedDigit >= (digits = this->digitCount)) {
        if (this->inputFlags & INPUT_FLAG_NO_WRAP) {
            this->selectedDigit = (digits - 1);
            return;
        }
        this->selectedDigit = 0;
    }
}

void TWindowInputNumber::move_cursor_right() {
    play_sound_effect(0x54100, 0, 0, 0);
    this->selectedDigit = (this->selectedDigit - 1);
    if (this->selectedDigit < 0) {
        if (this->inputFlags & INPUT_FLAG_NO_WRAP) {
            this->selectedDigit = 0;
            return;
        }
        this->selectedDigit = (this->digitCount - 1);
    }
}

void TWindowInputNumber::increment_digit() {
    play_sound_effect(0x54100, 0, 0, 0);
    this->value += number_input_decimal_place_values[this->selectedDigit];
    if (this->value > this->maximum) {
        this->value = this->minimum;
    }
    refresh_digit_entries();
    align_digits();
}

void TWindowInputNumber::decrement_digit() {
    play_sound_effect(0x54100, 0, 0, 0);
    this->value -= number_input_decimal_place_values[this->selectedDigit];
    if (this->value < this->minimum) {
        this->value = this->maximum;
    }
    refresh_digit_entries();
    align_digits();
}

void TWindowInputNumber::confirm_input() {
    s32 current;
    WindowHeading *heading_window;

    current = this->value;
    if ((current < this->minimum) || (current > this->maximum)) {
        play_sound_effect(0x53F06, 0, 0, 0);
        return;
    }
    play_sound_effect(0x52D01, 0, 0, 0);
    this->inputFlags |= INPUT_FLAG_CONFIRMED;
    heading_window = this->heading;
    if (heading_window != NULL) {
        heading_window->set_state(HEADING_STATE_DECIDED);
    }
}

void TWindowInputNumber::cancel() {
    if (!(this->inputFlags & INPUT_FLAG_CANCEL_DISABLED) && !is_confirmed()) {
        this->inputFlags |= INPUT_FLAG_CANCELLED;
    }
}
