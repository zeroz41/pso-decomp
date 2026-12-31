#include "pso/ui/window/WindowScrollBar.h"
#include "pso/system/SoundEffect.h"
#include "types.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMenuInfomation.h"
#include "pso/ui/window/TWindowChoiceSetting.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowItemWriteMessage.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/ui/window/HeadingEntry.h"

#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/TWindowItemCursor.h"
#include "fused.h"

const char *TWindowMenuInfomation::class_name = "TWindowMenuInfomation";
static const NJS_POINT2 choice_setting_popup_extent = { 425.0f, 188.0f };

ChoiceSettingPopupLayout choice_setting_popup_layout_entries = { 1, 0, { LAYOUT_RECORD_LABEL_VALUE_ROW } };
WindowDescriptor choice_setting_popup_window_descriptor = {
    { 0.0f, 0.0f },
    50050.0f,
    &choice_setting_popup_layout_entries,
    3,
};

int TWindowItemWriteMessage::is_grayed_out() {
    return flags & 0x80;
}

s32 TWindowItemWriteMessage::get_entry_id() {
    return id;
}

TWindowMenuInfomation::TWindowMenuInfomation(const NJS_POINT2 *position, s32 rows)
    : TWindowAddition(&choice_setting_popup_window_descriptor, 4, position) {
    init_entries((u32)rows);
}

TWindowMenuInfomation::~TWindowMenuInfomation() {
    delete scroll_bar;
    delete this->heading;
}

void TWindowMenuInfomation::run_task() {
    WindowHeading *heading_window;
    WindowScrollBar *scroll;
    ControllerInputContext *input;
    ControllerInputContext *pad;
    ControllerInputContext *context;
    if (!this->is_selected() && !this->is_decided()) {
        if (state_flags & STATE_FLAG_CURSOR_IGNORES_MAIN_STICK) {
            input = &controller_input_state.controllers[0];
            if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_UP, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
                this->move_cursor_prev();
            }
            if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_DOWN, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
                this->move_next_choice();
            }
        } else {
            pad = &controller_input_state.controllers[0];
            if (test_buttons_press_or_repeat_with_sticks(pad, BUTTON_UP, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
                this->move_cursor_prev();
            }
            if (test_buttons_press_or_repeat_with_sticks(pad, BUTTON_DOWN, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
                this->move_next_choice();
            }
        }
        context = &controller_input_state.controllers[0];
        if (test_pressed_buttons_with_cstick(context, BUTTON_A) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_A)) {
            this->decide();
        }
        if (test_pressed_buttons_with_cstick(context, BUTTON_B) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
            this->cancel();
        }
    }
    if ((f32)open_tick >= 7.5f) {
        heading_window = heading;
        if (heading_window != NULL) {
            heading_window->update();
        }
        scroll = scroll_bar;
        if (scroll != NULL) {
            scroll->increment_counter();
        }
    }
    update_window();
    this->step_window_tween();
    this->update_scroll_offset();
    this->clamp_scroll();
    update_window_entry_list(&entry_list);
}

void TWindowMenuInfomation::render() {
    WindowDrawContext *draw_context;

    draw_context = get_draw_context();
    this->draw_window_frame(draw_context);
    draw_visible_window_entries(this, &entry_list, draw_context);
    draw_setting(draw_context);
    if (this->heading != 0) {
        this->heading->render(draw_context);
    }
    if (scroll_bar != NULL) {
        draw_window_scrollbar(scroll_bar, draw_context, scroll_offset);
    }
}

void set_choice_setting_popup_size(const NJS_POINT2 *extent, s32 rows) {
    choice_setting_popup_window_descriptor.size.x = extent->x;
    choice_setting_popup_window_descriptor.size.y = extent->y;
    choice_setting_popup_layout_entries.rows = rows;
}

TWindowMenuInfomation *create_information_counter_window(s32 rows) {
    TWindowMenuInfomation *window;

    set_choice_setting_popup_size(&choice_setting_popup_extent, rows);
    window = new TWindowMenuInfomation(get_window_layout_position(174), rows);
    window->create_sub_window("Information Counter");
    return window;
}

void TWindowMenuInfomation::init_entries(u32 rows) {
    u32 i;
    TWindowItemCursor *entry;
    m_name = class_name;
    next_entry = 0;
    index = 0;
    entry_capacity = (s16)rows;
    state_flags = 0;
    heading = NULL;
    scroll_bar = NULL;
    for (i = 0; i < rows; i++) {
        entry = static_cast<TWindowItemCursor *>(get_array_entry(i));
        entry->y = (f32)(i * 20);
    }
    set_depth(39000.0f);
}

void TWindowMenuInfomation::draw_setting(WindowDrawContext *context) {
    TWindowItemCursor *entry;

    entry = static_cast<TWindowItemCursor *>(this->get_array_entry(this->index));
    if (entry->flags & 1) {
        draw_selection_bar(context, entry, this->is_decided());
    }
}

void TWindowMenuInfomation::clamp_scroll() {
    NJS_POINT2 range;
    f32 height;
    if (scroll_bar != NULL) {
        range.x = 0.0f;
        height = this->frame_size.y - 20.0f;
        range.y = height;
        if (this->heading != 0) {
            range.y = height - 6.0f;
        }
        scroll_bar->clamp_offset(scroll_offset, &range);
    }
}

#pragma push
#pragma fp_contract on

void TWindowMenuInfomation::update_scroll_offset() {
    f32 v;
    if (scroll_bar != 0 && tween_ticks == 0) {
        v = 9.0f + (f32)(index * 20);
        FUSED_SUB_FROM(v, 0.5f, (frame_size.y - 16.0f) - 10.0f);
        scroll_offset[1] += v - scroll_offset[1];
    }
}

#pragma pop

// Dead-stripped: only its literals survive. 0.0f, 20.0f and 6.0f open the .sdata2 pool ahead of
// update_scroll_offset's 9/0.5/16/10 although their live user clamp_scroll follows it in .text, so a function
// compiled before update_scroll_offset built the same scroll clip. The body follows clamp_scroll's clip.
static void get_scroll_clip(TWindowMenuInfomation *window, f32 *clip) {
    clip[0] = 0.0f;
    clip[1] = window->frame_size.y - 20.0f;
    if (window->heading != 0) {
        clip[1] -= 6.0f;
    }
}

void TWindowMenuInfomation::create_sub_window(const char *title) {
    WindowHeading *heading;

    if (this->heading == NULL) {
        heading = new WindowHeading(title, this->client_index);
        this->heading = heading;
        this->window_flags |= 0x40;
    }
}

void TWindowMenuInfomation::move_cursor_prev() {
    s16 candidate;

    play_sound_effect(0x54100, 0, 0, 0);
    candidate = this->index;
    for (;;) {
        candidate -= 1;
        if (candidate < 0) {
            if (this->state_flags & STATE_FLAG_NO_WRAP) {
                return;
            }
            candidate = entry_capacity - 1;
        }
        if (candidate == (s16)this->index) {
            return;
        }
        if (is_entry_selectable(candidate)) {
            this->index = candidate;
            return;
        }
    }
}

void TWindowMenuInfomation::move_next_choice() {
    s16 candidate;

    play_sound_effect(0x54100, 0, 0, 0);
    candidate = this->index;
    for (;;) {
        candidate += 1;
        if (candidate >= entry_capacity) {
            if (this->state_flags & STATE_FLAG_NO_WRAP) {
                return;
            }
            candidate = 0;
        }
        if (candidate == (s16)this->index) {
            return;
        }
        if (is_entry_selectable(candidate)) {
            this->index = candidate;
            return;
        }
    }
}

void TWindowMenuInfomation::decide() {
    if (!static_cast<TWindowItemWriteMessage *>(get_array_entry(this->index))->is_grayed_out()) {
        play_sound_effect(0x52D01, 0, 0, 0);
        this->state_flags = (u16)(this->state_flags | STATE_FLAG_DECIDED);
        if (this->heading != 0) {
            this->heading->set_state(HEADING_STATE_DECIDED);
        }
    }
}

void TWindowMenuInfomation::cancel() {
    if (!(this->state_flags & STATE_FLAG_CANCEL_DISABLED) && !is_decided()) {
        play_sound_effect(0x52F16, 0, 0, 0);
        this->state_flags = (u16)(this->state_flags | STATE_FLAG_CANCELLED);
    }
}
