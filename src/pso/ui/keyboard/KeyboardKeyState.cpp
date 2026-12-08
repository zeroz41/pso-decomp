#include "types.h"
#include "pso/system/ControllerInput.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include <keyboard/KeyboardDeviceDriver.h>
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowKeyBoardBase.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/ui/window/TWindowKeyBoardSoft.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowLockOn.h"
#include "pso/ui/window/TWindowMakeTeam.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include <keyboard/SiPolling.h>
#include "ArrayCount.h"
#include "pso/system/KeyboardKey.h"

KeyboardKeyState hardware_keyboard_state;

// One bit per key code 0x00-0x7F: the codes that enter the key buffer (name inferred).
static u32 valid_key_mask[4] = { 0xFFFF00C0, 0xFFFFFFFF, 0xFF0FFFFF, 0xC0000003 };

void KeyboardKeyState::reset_global_keys_b() {
    hardware_keyboard_state.clear_key_state();
    hardware_keyboard_state.reset_keys();
}

void KeyboardKeyState::reset_global_keys_a() {
    hardware_keyboard_state.clear_key_state();
    hardware_keyboard_state.reset_keys();
}

void KeyboardKeyState::reset_input() {
    init_pad_states();
    reset_state();
    set_si_polling_callback(append_next_char_global);
}

void KeyboardKeyState::reset_state() {
    s32 i;
    port = 4;
    layout = KEYBOARD_LAYOUT_US;
    clear_key_state();
    reset_keys();
    for (i = 0; i < 4; i++) {
        reset_port_if_connected(i);
    }
}

void KeyboardKeyState::reset_port_if_connected(u8 chan) {
    u8 key_buf[4];
    if (poll_keyboard_port(chan, key_buf) == 0) {
        reset_keyboard_port(chan, NULL);
    }
}

void KeyboardKeyState::clear_key_state() {
    s32 i;
    pending_count = 0;
    for (i = 0; i < ARRAY_COUNT(pending); i++) {
        pending[i] = 0;
    }
    for (i = 0; i < ARRAY_COUNT(repeat); i++) {
        repeat[i].key = 0;
        repeat[i].timer = 35;
    }
    for (i = 0; i < ARRAY_COUNT(pressed); i++) {
        pressed[i] = 0;
    }
}

void KeyboardKeyState::reset_keys() {
    s32 i;
    reports = 0;
    raw_count = 0;
    for (i = 0; i < ARRAY_COUNT(raw); i++) {
        raw[i] = 0;
    }
}

void KeyboardKeyState::process_key_reports() {
    u32 bits[4];
    s32 i;
    if (reports <= 0) {
        pending_count = 0;
        return;
    }
    reports = 0;
    if (port >= 4) {
        clear_key_state();
        reset_keys();
        return;
    }
    pending_count = 0;
    for (i = 0; i < ARRAY_COUNT(bits); i++) {
        bits[i] = 0;
    }
    for (i = 0; i < raw_count; i++) {
        process_raw_key(this, raw[i], bits);
        raw[i] = 0;
    }
    raw_count = 0;
    for (i = 0; i < ARRAY_COUNT(pressed); i++) {
        pressed[i] = bits[i];
    }
    reset_inactive_keys();
}

void KeyboardKeyState::process_raw_key(KeyboardKeyState *kb, u8 key, u32 *pressed) {
    if (key != 0) {
        s32 code = key & 0x7F;
        s32 word = code / 32;
        u32 bit = 1 << (code % 32);
        s32 valid = bit & valid_key_mask[word];
        if (!(key & 0x80)) {
            if (valid != 0) {
                if (!(bit & (kb->pressed[word] | pressed[(u32)word]))) {
                    kb->push_key_to_buffer(key);
                }
                kb->tick_key_repeat_timer(key);
            }
            pressed[word] |= bit;
        }
    }
}

void KeyboardKeyState::tick_key_repeat_timer(u8 key) {
    KeyboardKeyRepeat *p = repeat;
    KeyboardKeyRepeat *q;
    s32 i;
    for (i = 0; i < ARRAY_COUNT(repeat); i++, p++) {
        if (p->key == key) {
            p->timer--;
            if (p->timer <= 0) {
                push_key_to_buffer(key);
                p->timer += 6;
            }
            return;
        }
    }
    q = repeat;
    for (i = 0; i < ARRAY_COUNT(repeat); i++, q++) {
        if (q->key == 0) {
            q->key = key;
            q->timer = 35;
        }
    }
}

void KeyboardKeyState::reset_inactive_keys() {
    s32 i = 0;
    KeyboardKeyRepeat *p = repeat;
    do {
        if (!is_key_pressed(p->key)) {
            p->key = 0;
            p->timer = 35;
        }
        i += 1;
        p += 1;
    } while (i < ARRAY_COUNT(repeat));
}

void KeyboardKeyState::push_key_to_buffer(u8 key) {
    u8 count;
    if ((hardware_keyboard_state.get_layout() != KEYBOARD_LAYOUT_JP && key == KEYBOARD_KEY_MENU) ||
        (u8)(key - KEYBOARD_KEY_LEFT_SHIFT) <= KEYBOARD_KEY_LEFT_CONTROL - KEYBOARD_KEY_LEFT_SHIFT ||
        key == KEYBOARD_KEY_ALT) {
        return;
    }
    count = pending_count;
    if (count < ARRAY_COUNT(pending)) {
        pending_count = count + 1;
        pending[count] = key;
    }
}

u8 KeyboardKeyState::get_layout() {
    return layout;
}

s32 KeyboardKeyState::is_key_pressed(u8 key) {
    return (pressed[key / 32] & (1 << (key % 32))) != 0 ? 1 : 0;
}

u8 KeyboardKeyState::get_pending_count() {
    return pending_count;
}

u8 KeyboardKeyState::get_pending_key(u8 index) {
    if (index >= pending_count) {
        return 0;
    }
    return pending[index];
}

s32 KeyboardKeyState::has_any_key_pressed() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(pressed); i++) {
        if (pressed[i] != 0) {
            return 1;
        }
    }
    return 0;
}

s32 KeyboardKeyState::is_shift_held() {
    if (is_key_pressed(KEYBOARD_KEY_LEFT_SHIFT) || is_key_pressed(KEYBOARD_KEY_RIGHT_SHIFT)) {
        return 1;
    }
    return 0;
}

#pragma push
#pragma bool off

s32 KeyboardKeyState::is_alt_held() {
    return is_key_pressed(KEYBOARD_KEY_ALT) != 0;
}

s32 KeyboardKeyState::is_menu_key_held() {
    if ((hardware_keyboard_state.get_layout() == KEYBOARD_LAYOUT_JP) ||
        (hardware_keyboard_state.get_layout() == KEYBOARD_LAYOUT_US)) {
        return 0;
    }
    return is_key_pressed(KEYBOARD_KEY_MENU) != 0;
}

s32 KeyboardKeyState::is_control_held() {
    if (is_key_pressed(KEYBOARD_KEY_LEFT_CONTROL)) {
        return 1;
    }
    if (hardware_keyboard_state.get_layout() == KEYBOARD_LAYOUT_JP) {
        return 0;
    }
    if ((hardware_keyboard_state.get_layout() == KEYBOARD_LAYOUT_FR) ||
        (hardware_keyboard_state.get_layout() == KEYBOARD_LAYOUT_ES) ||
        (hardware_keyboard_state.get_layout() == KEYBOARD_LAYOUT_DE)) {
        return 0;
    }
    return is_key_pressed(KEYBOARD_KEY_MENU) != 0;
}

#pragma pop

s32 KeyboardKeyState::check_input_ready() {
    if (is_shift_held()) {
        return 0;
    }
    if (is_alt_held()) {
        return 0;
    }
    if (is_control_held()) {
        return 0;
    }
    return 1;
}

void KeyboardKeyState::disable_disconnected_ports() {
    u8 unused_buf[4];
    s32 status;
    s32 chan = 0;
    do {
        status = poll_keyboard_port(chan, unused_buf);
        if ((status == -1) || (status == -0x80)) {
            reset_keyboard_port(chan, NULL);
        }
        chan += 1;
    } while (chan < 4);
}

void KeyboardKeyState::append_next_char_global() {
    hardware_keyboard_state.append_next_char();
}

void KeyboardKeyState::append_next_char() {
    s32 i = 0;
    reports += 1;
    do {
        if (append_char(i) != 0) {
            return;
        }
        i++;
    } while (i < 4);
    port = 4;
}

s32 KeyboardKeyState::append_char(s8 port_index) {
    s32 err;
    u8 *p;
    if (raw_count >= 124) {
        return 1;
    }
    err = poll_keyboard_port(port_index, &raw[raw_count]);
    if (err == -1) {
        return 0;
    }
    if (err == 0) {
        p = raw;
        while (*p != 0) {
            p++;
            raw_count++;
        }
    }
    layout = get_keyboard_port_layout(port_index);
    port = port_index;
    return 1;
}

void TWindowKeyBoardBase::set_flag62_bit8() {
    request_flags |= 0x8;
}

int TWindowKeyBoardBase::is_confirmed() {
    return state_flags & 0x1;
}

int TWindowKeyBoardBase::is_cancelled() {
    return (state_flags & 0x20) != 0;
}

void TWindowKeyBoardBase::set_flag62_bit2() {
    request_flags |= 0x2;
}

int TWindowKeyBoardHard::is_key_held() {
    return (input_flags & 0x100) != 0;
}

void TWindowKeyBoardHard::clear_flag60_bit200() {
    input_flags &= ~0x200;
}

void TWindowKeyBoardHard::set_flag60_bit200() {
    input_flags |= 0x200;
}

void load_keyboard_resources(void) {}

void free_keyboard_resources(void) {}
