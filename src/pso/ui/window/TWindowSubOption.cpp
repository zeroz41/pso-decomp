#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowSubQuestBoard.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubOption.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowCheckBox.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/PadRumble.h"
#include "pso/ui/frontend/TAdDialingSelectGC.h"
#include "pso/network/TPacket.h"
#include "pso/system/scene/OfflineGameScene.h"

// The {width, height} of the option value window create_option_value_window opens.
static const NJS_POINT2 option_value_window_size = { 302.0f, 148.0f };

void set_map_direction_option(s32 client_id, s32 value) {
    set_saved_option_bits(client_id, value, ~SAVED_OPTION_MAP_DIRECTION);
}

void set_button_config_option(s32 client_id, s32 value) {
    set_saved_option_bits(client_id, value * 2, ~SAVED_OPTION_BUTTON_CONFIG);
}

void set_cursor_position_option(s32 client_id, s32 value) {
    set_saved_option_bits(client_id, value * 4, ~SAVED_OPTION_CURSOR_POSITION);
}

void set_rumble_option(s32 client_id, s32 value) {
    set_saved_option_bits(client_id, value * 8, ~SAVED_OPTION_RUMBLE);
}

void set_message_speed_option(s32 client_id, s32 value) {
    set_saved_option_bits(client_id, value << 8, ~SAVED_OPTION_MESSAGE_SPEED_MASK);
}

void set_auto_disconnect_option(s32 client_id, s32 value) {
    set_saved_option_bits(client_id, value << 10, ~SAVED_OPTION_AUTO_DISCONNECT_MASK);
}

TWindowSubOption::TWindowSubOption(TWindowMainMenu *parent, s32 client) : TObject(parent) {
    this->parent = parent;
    client_id = client;
    menu = create_option_menu_window();
    value_window = 0;
    state = STATE_INIT;
}

TWindowSubOption::~TWindowSubOption() {
    if (value_window != 0) {
        value_window->close();
        value_window = 0;
    }
    if (menu != NULL) {
        menu->close();
        menu = NULL;
    }
}

void TWindowSubOption::run_task() {
    s32 t;
    switch (state) {
    case STATE_INIT:
    case STATE_OPEN_MENU:
        if (value_window != NULL) {
            value_window->close();
            value_window = NULL;
        }
        menu->clear_flag_and_release();
        state = STATE_MENU;
    case STATE_MENU:
        if (menu->is_cancelled()) {
            parent->on_submenu_closed();
            state = STATE_CLOSED;
            break;
        }
        if (menu->is_decided()) {
            state = STATE_OPEN_VALUE_WINDOW;
        }
        break;
    case STATE_OPEN_VALUE_WINDOW:
        t = menu->get_selected_value();
        value_window = create_option_value_window(t);
        state = STATE_VALUE_WINDOW;
    case STATE_VALUE_WINDOW:
        this->update_rumble_preview();
        apply_option_value();
        if (value_window->is_cancelled()) {
            state = STATE_OPEN_MENU;
        }
        break;
    }
}

void TWindowSubOption::render() {}

TWindowMenu *TWindowSubOption::create_option_menu_window() {
    TWindowMenu *titled_window_menu;

    titled_window_menu = create_titled_window_menu(
        get_window_layout_position(21), 6, TWindowSubStatusDisp::get_message_10(TEXT_MENU_OPTIONS_TITLE), client_id);
    if (!is_split_screen()) {
        titled_window_menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAP_DIRECTION), 6,
                                           GAME_OPTION_MAP_DIRECTION);
    }
    titled_window_menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_BUTTON_CONFIG), 6,
                                       GAME_OPTION_BUTTON_CONFIG);
    titled_window_menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CURSOR_POSITION), 6,
                                       GAME_OPTION_CURSOR_POSITION);
    titled_window_menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED), 6,
                                       GAME_OPTION_MESSAGE_SPEED);
    titled_window_menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_RUMBLE), 6, GAME_OPTION_RUMBLE);
    if (!is_split_screen()) {
        titled_window_menu->add_text_entry(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT), 6,
                                           GAME_OPTION_AUTO_DISCONNECT);
    }
    titled_window_menu->set_cursor_ignores_main_stick();
    titled_window_menu->update_layout_height(195.0f);
    titled_window_menu->align_menu_entry_positions();
    titled_window_menu->set_depth(get_main_menu_layer_depth(parent, 0));
    return titled_window_menu;
}

TWindowCheckBox *TWindowSubOption::create_option_value_window(s32 option) {
    s16 value;
    TWindowCheckBox *window =
        TWindowCheckBox::create(get_window_layout_position(22), &option_value_window_size, client_id);
    s32 flag;
    switch (option) {
    case GAME_OPTION_MAP_DIRECTION:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAP_DIRECTION));
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAP_DIRECTION_FIXED), 0);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAP_DIRECTION_NON_FIXED), 1);
        value = get_map_direction_option(client_id);
        break;
    case GAME_OPTION_BUTTON_CONFIG:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_BUTTON_CONFIG));
        window->draw_status(TWindowSubStatusDisp::get_message_10(TEXT_MENU_BUTTON_CONFIG_L_CAMERA), 0);
        window->draw_status(TWindowSubStatusDisp::get_message_10(TEXT_MENU_BUTTON_CONFIG_R_CAMERA), 1);
        value = TWindowKeyBoardHard::get_button_config_option(client_id);
        break;
    case GAME_OPTION_CURSOR_POSITION:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CURSOR_POSITION));
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CURSOR_POSITION_SAVED), 0);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_CURSOR_POSITION_NON_SAVED), 1);
        value = get_cursor_position_option(client_id);
        break;
    case GAME_OPTION_RUMBLE:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_RUMBLE));
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ON), 0);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_OFF), 1);
        flag = get_rumble_option(client_id);
        vibration = flag;
        value = (s16)flag;
        break;
    case GAME_OPTION_MESSAGE_SPEED:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED));
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED_SLOW), 0);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED_NORMAL), 1);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED_FAST), 2);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESSAGE_SPEED_VERY_FAST), 3);
        value = TWindowSubStatusDisp::get_message_speed_option(client_id);
        break;
    case GAME_OPTION_AUTO_DISCONNECT:
        window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT));
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT_15_MINUTES), 0);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT_30_MINUTES), 1);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT_45_MINUTES), 2);
        window->dispatch_without_flags(TWindowSubStatusDisp::get_message_10(TEXT_MENU_AUTO_DISCONNECT_60_MINUTES), 3);
        value = get_auto_disconnect_option(client_id);
        break;
    }
    window->set_selected_index(value);
    window->set_cursor_ignores_main_stick();
    window->set_depth(get_main_menu_layer_depth(parent, 1));
    return window;
}

void TWindowSubOption::apply_option_value() {
    s32 selected_menu_value;
    s32 value;

    selected_menu_value = menu->get_selected_value();
    value = value_window->update_selected_item();
    switch (selected_menu_value) {
    case GAME_OPTION_MAP_DIRECTION:
        set_map_direction_option(client_id, value);
        return;
    case GAME_OPTION_BUTTON_CONFIG:
        set_button_config_option(client_id, value);
        return;
    case GAME_OPTION_CURSOR_POSITION:
        set_cursor_position_option(client_id, value);
        return;
    case GAME_OPTION_RUMBLE:
        set_rumble_option(client_id, value);
        return;
    case GAME_OPTION_MESSAGE_SPEED:
        set_message_speed_option(client_id, value);
        return;
    case GAME_OPTION_AUTO_DISCONNECT:
        set_auto_disconnect_option(client_id, value);
        return;
    }
}

void TWindowSubOption::update_rumble_preview() {
    s32 selected_menu_value;
    s32 value;

    selected_menu_value = menu->get_selected_value();
    value = value_window->update_selected_item();
    if ((selected_menu_value == GAME_OPTION_RUMBLE) && ((s8)vibration != value)) {
        (vibration) = (u8)value;
        if ((s8)vibration == 0) {
            start_pad_rumble_client(0xC0, 15, (s16)client_id);
        }
    }
}
