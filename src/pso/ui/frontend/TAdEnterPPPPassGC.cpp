#include "pso/system/SoundEffect.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/memory.h"
#include "pso/network/NetworkConnect.h"
#include "pso/network/NetworkSettings.h"
#include "pso/ui/frontend/TAdSelectCurGC.h"
#include "types.h"
#include "pso/ui/frontend/TAdMultiChgGameModeGC.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowCallBack.h"
#include "pso/ui/frontend/TAdEnterPPPPassGC.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/system/task/TMainTask.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/frontend/TAdEnterBaseGC.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/quest/TQuestThread.h"
#include "pso/system/task/TObject.h"
#include "pso/system/ControllerInput.h"
#include <string.h>
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/ControllerInputState.h"

static const f32 pass_selection_positions[4][2] = {
    { 155.0f, 231.0f }, { 155.0f, 251.0f }, { 87.0f, 231.0f }, { 87.0f, 251.0f }
};
const char *TAdEnterPPPPassGC::name = "TAdEnterPPPPassGC";

typedef void (TAdEnterPPPPassGC::*StateHandler)();

char ppp_password_buffer[32] = "";

TAdEnterPPPPassGC::TAdEnterPPPPassGC(TObject *parent) : TAdEnterBaseGC(parent) {
    s32 ok;
    m_name = TAdEnterPPPPassGC::name;
    reset(SERIAL_ENTRY_FIELD_PROVIDER_PASSWORD);
    password_entry_dispatch_state = PASSWORD_ENTRY_STATE_OPEN_KEYBOARD;
    text_length = 0;
    if (load_network_info() != 0) {
        init_account_entries();
    } else {
        request_main_phase(MAIN_PHASE_MODEM_CHECK);
        queue_destruction();
        return;
    }
    ok = 0;
    if (has_broadband_adapter() != 0) {
        if (is_pppoe_selected()) {
            if (*get_ppp_password() != 0) {
                ok = 1;
            }
        } else {
            ok = 1;
        }
    } else if (has_network_adapter(NETWORK_ADAPTER_MODE_MODEM) != 0 && *get_modem_login_password() != 0) {
        ok = 1;
    }
    if (ok != 0) {
        TAdMultiChgGameModeGC::open_enter_serial_access_scene();
        queue_destruction();
        return;
    }
    create_parts();
}

TAdEnterPPPPassGC::~TAdEnterPPPPassGC() {}

void TAdEnterPPPPassGC::set_password(const char *password) {
    if ((has_broadband_adapter() != 0) && is_pppoe_selected()) {
        set_ppp_password(password);
        return;
    }
    memset(ppp_password_buffer, 0, sizeof(ppp_password_buffer));
    strncpy(ppp_password_buffer, password, sizeof(ppp_password_buffer) - 1);
}

void TAdEnterPPPPassGC::run_task() {
    this->get_title_position(password_screen_status_line_position);
    this->prev_state = password_entry_dispatch_state;
    static StateHandler tbl[5] = {
        (StateHandler)&TAdEnterPPPPassGC::open_keyboard_window,
        (StateHandler)&TAdEnterPPPPassGC::update_password_input,
        (StateHandler)&TAdEnterPPPPassGC::request_transition,
        (StateHandler)&TAdEnterPPPPassGC::forward_chg_game_mode,
        (StateHandler)&TAdEnterPPPPassGC::close_windows_and_advance,
    };
    (this->*tbl[password_entry_dispatch_state])();
    if (this->prev_state != password_entry_dispatch_state) {
        this->close_delay_ticks = 0;
    }
}

void TAdEnterPPPPassGC::open_keyboard_window(void *arg) {
    prompt_window = show_message_window(this, TEXT_SERIAL_ENTRY_ENTER_PROVIDER_PASSWORD);
    callback_window = create_default_callback();
    if (select_cursor != NULL) {
        select_cursor->reset_entries();
        select_cursor->append_entry(pass_selection_positions[2]);
        select_cursor->lock_navigation();
    }
    password_entry_keyboard_control =
        TAdEnterSerialAccessGC::create_keyboard_control(this, SERIAL_ENTRY_FIELD_PROVIDER_PASSWORD);
    password_entry_dispatch_state = PASSWORD_ENTRY_STATE_INPUT;
}

void TAdEnterPPPPassGC::update_password_input(void *arg) {
    char *buf;
    s32 cur;
    buf = password_entry_keyboard_control->realloc_buffer();
    if ((text_length == 0 && test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B)) ||
        (text_length == 0 && test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B))) {
        delete[] buf;
        TAdEnterPPPPassGC::set_password("");
        pending_dispatch_state = PASSWORD_ENTRY_STATE_BACK;
        password_entry_dispatch_state = PASSWORD_ENTRY_STATE_CLOSE;
        return;
    }
    prev_input_valid = input_valid;
    if (password_entry_keyboard_control != NULL) {
        if (password_entry_keyboard_control->is_confirmed()) {
            if (test_pressed_buttons_packed(&controller_physical_port_bank.controllers[0], BUTTON_B) ||
                test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
                password_entry_keyboard_control->clear_keyboard_flag60_bit1();
                input_valid = 0;
                if (select_cursor != NULL) {
                    select_cursor->lock_navigation();
                }
            } else if (TAdEnterSerialAccessGC::forward_input(this, SERIAL_ENTRY_FIELD_PROVIDER_PASSWORD, buf) == 0) {
                password_entry_keyboard_control->clear_keyboard_flag60_bit1();
                play_sound_effect(0x53F06, 0, 0, 0);
            } else {
                input_valid = 1;
                if (select_cursor != NULL) {
                    select_cursor->request_navigation_unlock();
                }
            }
        } else {
            input_valid = 0;
            if (select_cursor != NULL) {
                select_cursor->lock_navigation();
            }
        }
    }
    if (prev_input_valid != (cur = input_valid)) {
        if (cur != 0) {
            if (select_cursor != NULL) {
                select_cursor->reset_entries();
                select_cursor->append_entry(pass_selection_positions[3]);
            }
        } else if (select_cursor != NULL) {
            select_cursor->reset_entries();
            select_cursor->append_entry(pass_selection_positions[2]);
        }
    }
    if (select_cursor->confirmation_result() == 1 && password_entry_keyboard_control->is_confirmed()) {
        TAdEnterPPPPassGC::set_password(buf);
        pending_dispatch_state = PASSWORD_ENTRY_STATE_NEXT;
        password_entry_dispatch_state = PASSWORD_ENTRY_STATE_CLOSE;
    }
    text_length = strlen(buf);
    delete[] buf;
}

void TAdEnterPPPPassGC::request_transition(void *arg) {
    TAdMultiChgGameModeGC::open_lic_agreement_scene();
}

void TAdEnterPPPPassGC::forward_chg_game_mode(void *arg) {
    TAdMultiChgGameModeGC::open_enter_serial_access_scene();
}

void TAdEnterPPPPassGC::close_windows_and_advance(void *arg) {
    s32 tick;
    if (prompt_window != NULL) {
        prompt_window->close();
        prompt_window = NULL;
    }
    if (callback_window != NULL) {
        callback_window->close();
        callback_window = NULL;
    }
    if (password_entry_keyboard_control != NULL) {
        password_entry_keyboard_control->queue_destruction();
        password_entry_keyboard_control = NULL;
    }
    tick = close_delay_ticks + 1;
    close_delay_ticks = tick;
    if ((f32)tick > 5.5f) {
        password_entry_dispatch_state = pending_dispatch_state;
    }
}

void TAdEnterPPPPassGC::render() {
    if (TMainTask::get_render_pass() == 1) {
        return;
    }
}
