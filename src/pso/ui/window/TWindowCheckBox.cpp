#include "types.h"
#include "pso/ui/window/TWindowItemIconLine.h"
#include "pso/ui/window/TWindowCheckBox.h"
#include "pso/ui/window/TWindowItem.h"
#include "pso/ui/window/WindowScrollBar.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowChoiceSetting.h"
#include "pso/ui/frontend/TAdMultiPlyChrSelectGC.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/task/TObject.h"
#include "pso/network/client_id.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/HeadingEntry.h"

const char *TWindowCheckBox::class_name = "TWindowCheckBox";

int TWindowMenuIconLine::is_input_disabled() {
    return (this->state_flags & STATE_FLAG_INPUT_DISABLED) != 0;
}

int TWindowItem::has_content() const {
    return flags & 0x4;
}

s32 TWindowItemIconLine::get_item() {
    return item;
}

TWindowCheckBox::TWindowCheckBox(const NJS_POINT2 *position, s32 client) : TWindowMenuIconLine(position, 5, client) {
    init_check_box(client);
}

TWindowCheckBox::~TWindowCheckBox() {}

void TWindowCheckBox::run_task() {
    s32 controller_index = is_player_input_active((s32)this->client_index);
    WindowHeading *status;
    WindowScrollBar *window_scroll_bar;
    ControllerInputContext *input;
    ControllerInputContext *input2;
    ControllerInputContext *context;
    if (!this->is_input_disabled() && !this->is_decided() && this->is_open_and_unblocked()) {
        if (state_flags & STATE_FLAG_CURSOR_IGNORES_MAIN_STICK) {
            input = &controller_input_state.controllers[controller_index];
            if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_UP, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
                this->move_cursor_prev();
            }
            if (test_buttons_press_or_repeat_with_cstick(input, BUTTON_DOWN, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
                this->move_cursor_next();
            }
        } else {
            input2 = &controller_input_state.controllers[controller_index];
            if (test_buttons_press_or_repeat_with_sticks(input2, BUTTON_UP, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_UP, 6, 1)) {
                this->move_cursor_prev();
            }
            if (test_buttons_press_or_repeat_with_sticks(input2, BUTTON_DOWN, 6, 1) ||
                test_buttons_press_or_repeat_with_cstick(&controller_input_state.keyboard, BUTTON_DOWN, 6, 1)) {
                this->move_cursor_next();
            }
        }
        context = &controller_input_state.controllers[controller_index];
        if (test_pressed_buttons_with_cstick(context, BUTTON_A) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_A)) {
            this->sync_level_field();
        }
        if (test_pressed_buttons_with_cstick(context, BUTTON_B) ||
            test_pressed_buttons_with_sticks(&controller_input_state.keyboard, BUTTON_B)) {
            this->cancel();
        }
    }
    this->center_list_selection();
    if ((f32)open_tick >= 7.5f) {
        status = status_display;
        if (status != NULL) {
            status->update();
        }
        window_scroll_bar = scroll_bar;
        if (window_scroll_bar != NULL) {
            window_scroll_bar->increment_counter();
        }
    }
    update_window();
    this->update_fade();
    update_window_entry_list(&entry_list);
}

void TWindowCheckBox::render() {
    WindowDrawContext *context = get_draw_context();
    draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
    draw_selected_list_entry(context);
    if (status_display != NULL) {
        status_display->render(context);
    }
    if (scroll_bar != NULL) {
        draw_window_scrollbar(scroll_bar, context, scroll_offset);
    }
}

TWindowCheckBox *create_check_box_window_for_local_client(const NJS_POINT2 *layout_position, const void *position) {
    return TWindowCheckBox::create(layout_position, (const NJS_POINT2 *)position, local_client_id);
}

TWindowCheckBox *TWindowCheckBox::create(const NJS_POINT2 *position, const NJS_POINT2 *size, s32 client) {
    set_menu_icon_line_params(size, 5);
    return new TWindowCheckBox(position, client);
}

TWindowCheckBox *create_check_box_window_on_layer(const NJS_POINT2 *position, const NJS_POINT2 *size, s32 client) {
    TWindowCheckBox *window;

    set_menu_icon_line_flags(0x23);
    window = TWindowCheckBox::create(position, size, client);
    set_menu_icon_line_flags(3);
    return window;
}

void TWindowCheckBox::init_check_box(s32 client) {
    this->m_name = class_name;
    this->client_index = client;
}

void TWindowCheckBox::sync_level_field() {
    s16 cursor;

    if (selected_index != (cursor = this->cursor)) {
        selected_index = cursor;
        advance_all_entries(1);
    }
}

void TWindowCheckBox::dispatch_without_flags(const char *text, s32 item) {
    append_entry(0, text, item, 0, 0);
}

void TWindowCheckBox::draw_status(const char *text, s32 item) {
    append_entry(0, text, item, 0, 1);
}

void TWindowCheckBox::add_menu_item(const char *text, s32 item) {
    append_entry(0, text, item, 1, 0);
}

void TWindowCheckBox::advance_matching_entries(s32 finalize, s32 item) {
    s32 i;
    TWindowItemIconLine *e;
    for (i = 0; i < entry_capacity; i++) {
        e = static_cast<TWindowItemIconLine *>(get_array_entry(i));
        if (e != NULL && e->has_content() && item == e->get_item()) {
            if (finalize != 0) {
                e->finalize_state();
            } else {
                e->advance_state();
            }
        }
    }
}

void TWindowCheckBox::set_item_color(u32 color, s32 item) {
    s32 i;
    TWindowItemIconLine *e;
    for (i = 0; i < entry_capacity; i++) {
        e = static_cast<TWindowItemIconLine *>(get_array_entry(i));
        if (e != NULL && e->has_content() && item == e->get_item()) {
            e->category_style = color;
            e->style = color;
        }
    }
}

void TWindowCheckBox::set_selected_index(s16 selected_index) {
    this->selected_index = selected_index;
    cursor = selected_index;
    refresh_selected_entry(0);
}

s32 TWindowCheckBox::update_selected_item() {
    return static_cast<TWindowItemIconLine *>(get_array_entry(selected_index))->get_item();
}
