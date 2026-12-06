#include "pso/system/SoundEffect.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowSubTradeMessage.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/network/TradeSession.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/ControllerInputState.h"
__declspec(section ".rodata") extern const char trade_message_class_name[23] = "TWindowSubTradeMessage";
__declspec(section ".rodata") extern const f32 trade_message_window_dimensions[2] = { 282.0f, 120.0f };
__declspec(section ".sdata") const char *trade_message_names[2] = { trade_message_class_name, 0 };

TWindowSubTradeMessage::TWindowSubTradeMessage(TWindowMainMenu *parent, s32 index) : TObject(parent) {
    m_name = trade_message_names[0];
    parentWindow = parent;
    playerIndex = index;
    messageWindow = 0;
    set_trade_message_controller(this);
    state = SUB_TRADE_MESSAGE_STATE_INIT;
}

TWindowSubTradeMessage::~TWindowSubTradeMessage() {
    clear_trade_message_controller_if_owner(this);
    if (messageWindow != 0) {
        messageWindow->close();
        messageWindow = 0;
    }
}

void TWindowSubTradeMessage::run_task() {
    s32 idx = is_player_input_active(playerIndex);
    switch (state) {
    case SUB_TRADE_MESSAGE_STATE_INIT:
        state = SUB_TRADE_MESSAGE_STATE_MESSAGE;
    case SUB_TRADE_MESSAGE_STATE_MESSAGE:
        if (test_pressed_buttons_packed(&controller_input_state.controllers[idx], BUTTON_B) ||
            test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
            play_sound_effect(0x52F16, 0, 0, 0);
            parentWindow->on_submenu_closed();
            state = SUB_TRADE_MESSAGE_STATE_CLOSED;
        }
        break;
    case SUB_TRADE_MESSAGE_STATE_CLOSED:
        break;
    }
}

void TWindowSubTradeMessage::render() {}

TWindowMessage *TWindowSubTradeMessage::create_message_window(const char *text) {
    TWindowMessage *window;
    window = TWindowMessage::create(get_window_layout_position(91), trade_message_window_dimensions, 1, playerIndex);
    window->append_line(text, 0x82);
    return window;
}

void TWindowSubTradeMessage::show_message(const char *text) {
    if (messageWindow == 0)
        messageWindow = create_message_window(text);
    state = SUB_TRADE_MESSAGE_STATE_MESSAGE;
}

void TWindowSubTradeMessage::finish() {
    parentWindow->on_submenu_closed();
    state = SUB_TRADE_MESSAGE_STATE_CLOSED;
}
