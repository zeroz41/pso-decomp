#include "types.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include <keyboard/KeyboardDeviceDriver.h>
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowKeyBoardBase.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/ui/window/TWindowKeyBoardSoft.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowLockOn.h"
#include "pso/ui/window/TWindowMakeTeam.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include <keyboard/SiPolling.h>
#include "pso/system/memory.h"
#include "pso/system/NinjaTypes.h"
#include "pso/network/TLobby.h"

void load_keyboard_resources(void) {}

void free_keyboard_resources(void) {}

const char *keyboard_control_class_name = "TKeyBoardControl";

TKeyBoardControl::TKeyBoardControl(TObject *parent, u32 width, u32 lines, u8 mode, s32 client) : TObject(parent) {
    m_name = keyboard_control_class_name;
    flags = 0;
    client_index = client;
    m_base = new TWindowKeyBoardBase();
    m_base->init_keyboard_text_field(width, lines);
    m_base->disable_chat_shortcuts();
    m_hard = new TWindowKeyBoardHard(m_base);
    m_hard->reset_status_text();
    m_soft = new TWindowKeyBoardSoft(m_base, client);
    switch (mode) {
    case 0:
        flags |= 2;
        m_base->set_ascii_only();
        m_hard->set_ascii_only();
        m_soft->set_ascii_only();
        break;
    case 1:
        flags |= 2;
        flags |= 8;
        m_hard->set_uppercase_only();
        m_soft->set_uppercase_only();
        m_base->set_uppercase_only();
        break;
    case 2:
        flags |= 2;
        flags |= 0x10;
        m_hard->set_alnum_only();
        m_soft->set_alnum_only();
        m_base->set_alnum_only();
        break;
    case 3:
        flags |= 0x20;
        m_hard->set_digits_only();
        m_soft->set_digits_only();
        m_base->set_digits_only();
        break;
    }
}

TKeyBoardControl::~TKeyBoardControl() {
    if (m_soft != NULL) {
        m_soft->close();
    }
    if (m_hard != NULL) {
        m_hard->close();
    }
    if (m_base != NULL) {
        m_base->close();
    }
}

void TKeyBoardControl::run_task() {
    s32 port = is_player_input_active(client_index);
    if (flags & 1) {
        if (test_pressed_buttons_with_cstick(&controller_input_state.controllers[port], BUTTON_Y)) {
            flags &= 0xFFFE;
            m_hard->reset_status_text();
            if (m_soft != NULL) {
                m_soft->request_show();
            }
        }
    } else if (!m_hard->is_key_held()) {
        flags |= 1;
        if (m_soft != NULL) {
            m_soft->request_close();
        }
    }
}

void TKeyBoardControl::render() {}

int TKeyBoardControl::is_confirmed() {
    return m_base->is_confirmed();
}

int TKeyBoardControl::is_cancelled() {
    return m_base->is_cancelled();
}

char *TKeyBoardControl::realloc_buffer() {
    char *out;

    out = new char[m_base->measure_text_overflow()];
    m_base->export_text(out);
    return out;
}

void TKeyBoardControl::set_text(const char *s) {
    m_base->set_text(s);
}

void TKeyBoardControl::set_sub_position(NJS_POINT2 *point) {
    m_base->target_position[0] = point->x - 4.0f;
    m_base->target_position[1] = point->y - 10.0f;
    m_base->save_position();
}

void TKeyBoardControl::set_hard_position(NJS_POINT2 *point) {
    m_hard->target_position[0] = point->x;
    m_hard->target_position[1] = point->y;
    m_hard->save_position();
}

void TKeyBoardControl::set_soft_position(NJS_POINT2 *point) {
    m_soft->target_position[0] = point->x;
    m_soft->target_position[1] = point->y;
    m_soft->save_position();
}

void TKeyBoardControl::set_position(NJS_POINT2 *point) {
    m_base->target_position[0] = point->x - 4.0f;
    m_base->target_position[1] = point->y - 10.0f;
    m_base->tween_ticks = 3;
}

void TKeyBoardControl::set_depth(f32 depth) {
    m_base->set_depth(depth);
}

void TKeyBoardControl::show_window_frame() {
    m_base->show_window_frame();
}

void TKeyBoardControl::show() {
    u16 cur_flags;

    cur_flags = flags;
    if (cur_flags & 4) {
        flags = cur_flags & ~0x4;
        if (m_hard != NULL) {
            m_hard->resume_input();
        }
        if (!(flags & 1) && (m_soft != NULL)) {
            m_soft->request_show();
        }
    }
}

void TKeyBoardControl::hide() {
    u16 cur_flags;

    cur_flags = flags;
    if (!(cur_flags & 4)) {
        flags = cur_flags | 4;
        if (m_hard != NULL) {
            m_hard->pause_input();
        }
        if (m_soft != NULL) {
            m_soft->request_close();
        }
    }
}
