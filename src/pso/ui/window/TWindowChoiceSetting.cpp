#include "pso/ui/window/WindowScrollBar.h"
#include "types.h"
#include "pso/ui/window/TWindowItemCursor.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMenuInfomation.h"
#include "pso/ui/window/TWindowChoiceSetting.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/HeadingEntry.h"
#include "fused.h"

// One TU: the class-name string comes before
// update_scroll_tween's u32->f32 double and run_task's s32->f32 double
// in .rodata, so the name is defined ahead of the functions.
const char *TWindowChoiceSetting::class_name = "TWindowChoiceSetting";

int TWindowMenuInfomation::is_selected() {
    return (this->state_flags & 0x20) != 0;
}

int TWindowMenuInfomation::is_decided() {
    return (this->state_flags & STATE_FLAG_DECIDED) != 0;
}

s16 TWindowChoiceSetting::get_index() {
    return this->index;
}

TWindowChoiceSetting::TWindowChoiceSetting(const NJS_POINT2 *position, s32 rows)
    : TWindowMenuInfomation(position, rows) {
    m_name = class_name;
    choice_flags = 0;
}

TWindowChoiceSetting::~TWindowChoiceSetting() {}

void TWindowChoiceSetting::run_task() {
    WindowScrollBar *scroll;
    ControllerInputContext *input;
    ControllerInputContext *pad;
    ControllerInputContext *context;
    if (!is_selected() && !is_decided()) {
        if (this->state_flags & STATE_FLAG_CURSOR_IGNORES_MAIN_STICK) {
            input = &controller_input_state.controllers[0];
            if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_UP, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
                move_cursor_prev();
            }
            if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_DOWN, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
                move_next_choice();
            }
        } else {
            pad = &controller_input_state.controllers[0];
            if (test_buttons_press_or_repeat_with_sticks(pad, BUTTON_UP, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
                move_cursor_prev();
            }
            if (test_buttons_press_or_repeat_with_sticks(pad, BUTTON_DOWN, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
                move_next_choice();
            }
        }
        context = &controller_input_state.controllers[0];
        if (test_pressed_buttons_with_cstick(context, BUTTON_A) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_A)) {
            decide();
        }
        if (test_pressed_buttons_with_cstick(context, BUTTON_B) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
            cancel();
        }
    }
    if ((f32)this->open_tick >= 7.5f) {
        if (this->heading != 0) {
            this->heading->update();
        }
        scroll = scroll_bar;
        if (scroll != NULL) {
            scroll->increment_counter();
        }
    }
    update_window();
    update_scroll_tween();
    step_window_tween();
    update_scroll_offset();
    clamp_scroll();
    update_window_entry_list(&entry_list);
}

void TWindowChoiceSetting::render() {
    WindowDrawContext *context = get_draw_context();
    draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
    draw_setting(context);
    if (heading != 0) {
        heading->render(context);
    }
    if (scroll_bar != NULL) {
        draw_window_scrollbar(scroll_bar, context, scroll_offset);
    }
}

void TWindowChoiceSetting::set_popup_size(const NJS_POINT2 *extent, s32 rows) {
    set_choice_setting_popup_size(extent, rows);
}

TWindowChoiceSetting *TWindowChoiceSetting::create_choice_setting_window(const NJS_POINT2 *position,
                                                                         const NJS_POINT2 *extent, s32 rows) {
    set_popup_size(extent, rows);
    return new TWindowChoiceSetting(position, rows);
}

void TWindowChoiceSetting::shrink_to_selected_entry() {
    u16 flags = choice_flags;
    TWindowItemString *entry;
    if (!(flags & 1)) {
        choice_flags = flags | 1;
        entry = (TWindowItemString *)get_array_entry(get_index());
        target_size[1] = 20.0f + entry->height;
        if (window_flags & 0x40) {
            target_size[1] += 6.0f;
        }
        tween_ticks = 3;
    }
}

void TWindowChoiceSetting::expand_to_height(f32 height) {
    u16 flags = choice_flags;
    if (flags & 1) {
        choice_flags = flags & 0xFFFE;
        target_size[1] = height;
        tween_ticks = 3;
    }
}

#pragma push
#pragma fp_contract on

void TWindowChoiceSetting::update_scroll_tween() {
    f32 target;
    u32 steps;
    TWindowItemCursor *row;

    if (this->choice_flags & 1) {
        row = static_cast<TWindowItemCursor *>(this->get_array_entry(this->get_index()));
        target = row->y;
    } else {
        target = 0.0f;
    }
    steps = this->tween_ticks;
    if (steps == 0) {
        scroll_offset[1] = target;
        return;
    }
    FUSED_ADD_TO(target, 0.5f, this->target_size[1] - this->frame_size[1]);
    scroll_offset[1] += (target - scroll_offset[1]) / (f32)steps;
}

#pragma pop
