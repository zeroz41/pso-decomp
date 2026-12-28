#include "types.h"
#include <dolphin/ar.h>
#include "pso/ui/frontend/TAdWarningBaseGC.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/task/TMainTask.h"
#include "pso/system/SoundEffect.h"
#include "pso/ui/frontend/TAdBackTxtGC.h"
#include "pso/ui/frontend/TAdBackGC.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/task/TObject.h"
#include "pso/system/ControllerInputState.h"

const char *TAdWarningBaseGC_class_name = "TAdWarningBaseGC";
static const f32 warning_window_position[2] = { 46.0f, 131.0f };
static const f32 warning_window_size[2] = { 548.0f, 220.0f };

TAdWarningBaseGC::TAdWarningBaseGC(TObject *parent) : TObject(parent) {
    m_name = TAdWarningBaseGC_class_name;
    frames = 0;
    state = STATE_OPEN;
    next_state = STATE_OPEN;
    message_window = NULL;
    new TAdBackGC(this);
    new TAdBackTxtGC(this);
}

TAdWarningBaseGC::~TAdWarningBaseGC() {
    if (message_window != NULL) {
        message_window->queue_destruction();
        message_window = NULL;
    }
}

void TAdWarningBaseGC::update_state() {
    ControllerInputContext *a;
    ControllerInputContext *b;
    prev_state = state;
    switch (state) {
    case STATE_OPEN:
        message_window = create_message_window();
        state = STATE_PLAY_SOUND;
        break;
    case STATE_PLAY_SOUND:
        play_sound_effect(0x53F06, 0, 0, 0);
        state = STATE_WAIT_BUTTON;
        break;
    case STATE_WAIT_BUTTON:
        if (test_pressed_buttons_with_cstick(a = &controller_physical_port_bank.controllers[0], BUTTON_A) ||
            test_pressed_buttons_with_sticks(b = &controller_input_state.keyboard, BUTTON_A) ||
            test_pressed_buttons_with_cstick(a, BUTTON_B) || test_pressed_buttons_with_sticks(b, BUTTON_B)) {
            state = STATE_CLOSING;
            next_state = STATE_CLOSE;
        }
        break;
    case STATE_CLOSING:
        if (message_window != NULL) {
            message_window->close();
            message_window = NULL;
        }
        if ((f32)++frames > 4.5f) {
            state = next_state;
        }
        break;
    case STATE_CLOSE:
        on_close();
        break;
    }
    if (prev_state != state) {
        frames = 0;
    }
}

TWindowMessage *TAdWarningBaseGC::create_message_window() {
    TWindowMessage *r =
        create_message_window_for_size((NJS_POINT2 *)warning_window_position, (NJS_POINT2 *)warning_window_size);
    r->append_line(get_message_text(), 3);
    return r;
}

void TAdWarningBaseGC::render_dialog() {
    if (TMainTask::get_render_pass() == 1) {
        return;
    }
}
