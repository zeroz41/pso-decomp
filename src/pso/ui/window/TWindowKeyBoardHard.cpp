#include "types.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/TWindowKeyBoardBase.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/keyboard/KeyboardCharacterMaps.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/ui/window/TWindowKeyBoardSoft.h"
#include "pso/ui/Language.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/network/TPacket.h"

const char *TWindowKeyBoardHard::class_name = "TWindowKeyBoardHard";
u8 keyboard_dead_key_layout_masks[4] = { 0x1D, 0x1F, 0x07, 0x00 };
// The vowels and N/Y that take an accent, upper and lower case in pairs.
const u8 *keyboard_accent_base_chars = (const u8 *)"AaEeIiOoUuNnYy";

WindowDescriptor keyboard_hard_window_descriptor = { { 0.0f, 0.0f }, 50030.0f, NULL, 0x823 };
u8 keyboard_dead_key_codes[7] = { 0x60, 0xB4, 0x5E, 0x7E, 0xA8, 0xB0, 0xB8 };
u8 keyboard_accent_language_masks[7][7] = {
    { 0x07, 0x07, 0x07, 0x07, 0x07, 0x00, 0x00 }, { 0x07, 0x07, 0x07, 0x00, 0x07, 0x00, 0x00 },
    { 0x07, 0x07, 0x07, 0x00, 0x07, 0x00, 0x00 }, { 0x07, 0x07, 0x07, 0x07, 0x07, 0x00, 0x00 },
    { 0x07, 0x07, 0x07, 0x00, 0x07, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0x07, 0x00, 0x00, 0x00 },
    { 0x00, 0x07, 0x00, 0x00, 0x07, 0x00, 0x00 },
};
u8 keyboard_accent_composed_chars[7][7] = {
    { 0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0x00 }, { 0xC8, 0xC9, 0xCA, 0x00, 0xCB, 0x00, 0x00 },
    { 0xCC, 0xCD, 0xCE, 0x00, 0xCF, 0x00, 0x00 }, { 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0x00, 0x00 },
    { 0xD9, 0xDA, 0xDB, 0x00, 0xDC, 0x00, 0x00 }, { 0x00, 0x00, 0x00, 0xD1, 0x00, 0x00, 0x00 },
    { 0x00, 0xDD, 0x00, 0x00, 0xDF, 0x00, 0x00 },
};

#include "pso/ui/window/WindowTextDraw.h"

#include "pso/ui/window/TWindowDD.h"
#include "pso/system/NinjaTypes.h"

#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/KeyboardKey.h"

int TWindowKeyBoardHard::is_input_paused() {
    return this->input_flags & INPUT_FLAG_PAUSED;
}

int TWindowKeyBoardHard::is_uppercase_only() {
    return (this->input_flags & INPUT_FLAG_UPPERCASE_ONLY) != 0;
}

int TWindowKeyBoardHard::is_ascii_only() {
    return (this->input_flags & INPUT_FLAG_ASCII_ONLY) != 0;
}

void TWindowKeyBoardHard::save_full_width_alnum_flag(s32 client_id, s32 value) {
    set_saved_option_bits(client_id, value << 5, ~SAVED_OPTION_KEYBOARD_FULL_WIDTH_ALNUM);
}

void TWindowKeyBoardHard::save_japanese_input_flag(s32 client_id, s32 value) {
    set_saved_option_bits(client_id, value << 4, ~SAVED_OPTION_KEYBOARD_JAPANESE_INPUT);
}

void TWindowKeyBoardHard::save_romaji_flag(s32 client_id, s32 value) {
    set_saved_option_bits(client_id, value << 6, ~SAVED_OPTION_KEYBOARD_ROMAJI);
}

void TWindowKeyBoardHard::save_katakana_flag(s32 client_id, s32 value) {
    set_saved_option_bits(client_id, value << 7, ~SAVED_OPTION_KEYBOARD_KATAKANA);
}

TWindowKeyBoardHard::TWindowKeyBoardHard(TWindowKeyBoardBase *control)
    : TWindowBase(&keyboard_hard_window_descriptor, 4, get_window_layout_position(185)) {
    this->m_name = class_name;
    this->input_flags = 0;
    m_control = control;
    this->m_64 = 0;
    this->mode_label_timer = 0;
    this->accent_index = 7;
    this->release_keyboard();
}

TWindowKeyBoardHard::~TWindowKeyBoardHard() {}

void TWindowKeyBoardHard::run_task() {
    s32 delay;

    if (m_control != NULL) {
        if (!is_input_paused() && !m_control->is_confirmed()) {
            if (has_non_modifier_key()) {
                if (current_language == LANGUAGE_JAPANESE) {
                    this->mode_label_timer = 60;
                }
                this->input_flags &= ~INPUT_FLAG_WAITING_FOR_KEY;
                m_control->composition_flags &= ~TWindowKeyBoardBase::COMPOSITION_FLAG_COMMITS_EACH_CHARACTER;
                if (!(this->input_flags & INPUT_FLAG_ASCII_ONLY)) {
                    m_control->load_input_mode_options();
                }
            }
            update_modifier_flags();
            process_all_key_states();
        }
        delay = this->mode_label_timer;
        if (delay > 0) {
            this->mode_label_timer = (delay - 1);
        }
        update_window();
        update_fade();
    }
}

void TWindowKeyBoardHard::render() {
    if ((mode_label_timer > 0) && !is_input_paused()) {
        WindowDrawContext *context = draw_default_entry();
        draw_status_text(context);
    }
}

void TWindowKeyBoardHard::draw_status_text(WindowDrawContext *ctx) {
    s32 flags;
    if (m_control != NULL && current_language == LANGUAGE_JAPANESE) {
        f32 inv = -1.0f / ctx->depth;
        NJS_POINT2 pt;
        pt.x = ctx->inner_position.x;
        pt.y = ctx->inner_position.y;
        set_text_draw_params(ctx, 0, 0, inv, 100000.0f);
        flags = m_control->composition_flags;
        if (!(flags & TWindowKeyBoardBase::COMPOSITION_FLAG_JAPANESE_INPUT)) {
            draw_window_text((f32 *)&pt, "\x94\xBC\x89\x70\x90\x94", -1, 0, 1000000.0f); // 半英数
        } else if (flags & TWindowKeyBoardBase::COMPOSITION_FLAG_FULL_WIDTH_ALNUM) {
            draw_window_text((f32 *)&pt, "\x91\x53\x89\x70\x90\x94", -1, 0, 1000000.0f); // 全英数
        } else if (flags & TWindowKeyBoardBase::COMPOSITION_FLAG_ROMAJI) {
            if (flags & TWindowKeyBoardBase::COMPOSITION_FLAG_KATAKANA) {
                // 全ローマカナ
                draw_window_text((f32 *)&pt, "\x91\x53\x83\x8D\x81\x5B\x83\x7D\x83\x4A\x83\x69", -1, 0, 1000000.0f);
            } else {
                // 全ローマかな
                draw_window_text((f32 *)&pt, "\x91\x53\x83\x8D\x81\x5B\x83\x7D\x82\xA9\x82\xC8", -1, 0, 1000000.0f);
            }
        } else if (flags & TWindowKeyBoardBase::COMPOSITION_FLAG_KATAKANA) {
            draw_window_text((f32 *)&pt, "\x91\x53\x83\x4A\x83\x69", -1, 0, 1000000.0f); // 全カナ
        } else {
            draw_window_text((f32 *)&pt, "\x91\x53\x82\xA9\x82\xC8", -1, 0, 1000000.0f); // 全かな
        }
    }
}

void TWindowKeyBoardHard::release_keyboard() {
    if (m_control != NULL) {
        m_control->load_input_mode_options();
    }
}

void TWindowKeyBoardHard::set_ascii_only() {
    if (m_control != NULL) {
        input_flags |= INPUT_FLAG_ASCII_ONLY;
        m_control->set_ascii_only();
        switch (current_language) {
        case LANGUAGE_JAPANESE:
        case LANGUAGE_ENGLISH:
            break;
        case LANGUAGE_GERMAN:
        case LANGUAGE_FRENCH:
        case LANGUAGE_SPANISH:
            accent_index = 7;
            break;
        }
    }
}

void TWindowKeyBoardHard::set_uppercase_only() {
    if (m_control != NULL) {
        input_flags |= INPUT_FLAG_UPPERCASE_ONLY;
        m_control->set_uppercase_only();
        set_ascii_only();
    }
}

void TWindowKeyBoardHard::set_alnum_only() {
    if (m_control != NULL) {
        input_flags |= INPUT_FLAG_ALNUM_ONLY;
        m_control->set_alnum_only();
        set_ascii_only();
    }
}

void TWindowKeyBoardHard::set_digits_only() {
    if (m_control != NULL) {
        input_flags |= INPUT_FLAG_DIGITS_ONLY;
        m_control->set_digits_only();
        set_ascii_only();
    }
}

void TWindowKeyBoardHard::update_modifier_flags() {
    if (hardware_keyboard_state.get_layout() != KEYBOARD_LAYOUT_JP) {
        if (hardware_keyboard_state.is_key_pressed(KEYBOARD_KEY_LEFT_CONTROL) ||
            hardware_keyboard_state.is_key_pressed(KEYBOARD_KEY_MENU)) {
            input_flags |= INPUT_FLAG_CONTROL_HELD;
        } else {
            input_flags &= ~INPUT_FLAG_CONTROL_HELD;
        }
    }
    if (hardware_keyboard_state.is_control_held()) {
        input_flags |= INPUT_FLAG_CONTROL_HELD;
    } else {
        input_flags &= ~INPUT_FLAG_CONTROL_HELD;
    }
    if (hardware_keyboard_state.is_alt_held()) {
        input_flags |= INPUT_FLAG_ALT_HELD;
    } else {
        input_flags &= ~INPUT_FLAG_ALT_HELD;
    }
    if (hardware_keyboard_state.is_menu_key_held()) {
        input_flags |= INPUT_FLAG_MENU_KEY_HELD;
    } else {
        input_flags &= ~INPUT_FLAG_MENU_KEY_HELD;
    }
    if ((hardware_keyboard_state.get_layout() == KEYBOARD_LAYOUT_FR) ||
        (hardware_keyboard_state.get_layout() == KEYBOARD_LAYOUT_DE)) {
        input_flags |= INPUT_FLAG_FR_DE_LAYOUT;
    } else {
        input_flags &= ~INPUT_FLAG_FR_DE_LAYOUT;
    }
    if (hardware_keyboard_state.is_key_pressed(KEYBOARD_KEY_LEFT_SHIFT) ||
        hardware_keyboard_state.is_key_pressed(KEYBOARD_KEY_RIGHT_SHIFT)) {
        input_flags |= INPUT_FLAG_SHIFT_HELD;
    } else {
        input_flags &= ~INPUT_FLAG_SHIFT_HELD;
    }
    if ((input_flags & INPUT_FLAG_SHIFT_HELD) && (input_flags & INPUT_FLAG_FR_DE_LAYOUT)) {
        input_flags &= ~INPUT_FLAG_CAPS_LOCK;
    }
    if (((input_flags & INPUT_FLAG_SHIFT_HELD) && !(input_flags & INPUT_FLAG_CAPS_LOCK)) ||
        ((input_flags & INPUT_FLAG_CAPS_LOCK) && !(input_flags & INPUT_FLAG_SHIFT_HELD))) {
        input_flags |= INPUT_FLAG_UPPERCASE;
    } else {
        input_flags &= ~INPUT_FLAG_UPPERCASE;
    }
    if (input_flags & INPUT_FLAG_SHIFT_HELD) {
        m_control->composition_flags |= TWindowKeyBoardBase::COMPOSITION_FLAG_SHIFT_HELD;
        return;
    }
    m_control->composition_flags &= ~TWindowKeyBoardBase::COMPOSITION_FLAG_SHIFT_HELD;
}

void TWindowKeyBoardHard::process_all_key_states() {
    s32 i;
    s32 n;
    if (!(input_flags & INPUT_FLAG_CONTROL_HELD)) {
        n = hardware_keyboard_state.get_pending_count();
        for (i = 0; i < n; i++) {
            process_key_input(hardware_keyboard_state.get_pending_key(i));
        }
    }
}

void TWindowKeyBoardHard::process_key_input(u8 key) {
    u16 ch;
    s32 mode;

    if (handle_control_key(key) != 0) {
        accent_index = 7;
        return;
    }
    mode = translate_key_char(key, &ch);
    if (ch == 0x1F) {
        accent_index = 7;
        return;
    }
    if (get_accent_layout() < 3U) {
        if (handle_dead_key(key, (u8)ch) != 0) {
            return;
        }
        ch = (u16)apply_accent((u8)ch);
    }
    if (is_uppercase_only() && ((s32)ch >= 'a') && ((s32)ch <= 'z')) {
        ch -= 'a' - 'A';
    }
    m_control->set_input_mode(mode);
    m_control->insert_character(ch);
}

s32 TWindowKeyBoardHard::handle_control_key(u8 key) {
    static void (TWindowKeyBoardBase::*control_key_handlers[26])() = {
        &TWindowKeyBoardBase::key_enter,
        &TWindowKeyBoardBase::key_escape,
        &TWindowKeyBoardBase::key_f1,
        &TWindowKeyBoardBase::key_f2,
        &TWindowKeyBoardBase::key_f3,
        &TWindowKeyBoardBase::key_f4,
        &TWindowKeyBoardBase::key_f5,
        &TWindowKeyBoardBase::key_f6,
        &TWindowKeyBoardBase::key_f7,
        &TWindowKeyBoardBase::key_f8,
        &TWindowKeyBoardBase::key_f9,
        &TWindowKeyBoardBase::key_f10,
        &TWindowKeyBoardBase::key_f11,
        &TWindowKeyBoardBase::key_f12,
        &TWindowKeyBoardBase::key_none,
        &TWindowKeyBoardBase::key_home,
        &TWindowKeyBoardBase::key_end,
        &TWindowKeyBoardBase::convert_composition,
        &TWindowKeyBoardBase::update_input_state,
        &TWindowKeyBoardBase::key_backspace,
        &TWindowKeyBoardBase::key_delete,
        &TWindowKeyBoardBase::key_right,
        &TWindowKeyBoardBase::key_left,
        &TWindowKeyBoardBase::key_up,
        &TWindowKeyBoardBase::key_down,
        &TWindowKeyBoardBase::key_space,
    };
    s32 busy;
    u32 t;
    TWindowKeyBoardBase *w;

    busy = current_language;
    switch (hardware_keyboard_state.get_layout()) {
    case KEYBOARD_LAYOUT_JP:
        key = keyboard_jp_unshifted_map[key];
        break;
    case KEYBOARD_LAYOUT_FR:
        key = keyboard_fr_unshifted_map[key];
        break;
    case KEYBOARD_LAYOUT_ES:
        key = keyboard_es_unshifted_map[key];
        break;
    case KEYBOARD_LAYOUT_DE:
        key = keyboard_de_unshifted_map[key];
        break;
    default:
        key = keyboard_us_unshifted_map[key];
        break;
    }
    if (key > 31) {
        return 0;
    }
    if (key < 26) {
        (m_control->*control_key_handlers[key])();
        return 1;
    }
    switch (key) {
    case 30:
        t = input_flags;
        if (t & INPUT_FLAG_FR_DE_LAYOUT) {
            input_flags = t | INPUT_FLAG_CAPS_LOCK;
        } else if (busy != 0 || (t & INPUT_FLAG_SHIFT_HELD)) {
            input_flags = (t & ~INPUT_FLAG_CAPS_LOCK) | ~((t & INPUT_FLAG_CAPS_LOCK) | ~INPUT_FLAG_CAPS_LOCK);
        } else {
            m_control->composition_flags |= TWindowKeyBoardBase::COMPOSITION_FLAG_FULL_WIDTH_ALNUM;
            save_full_width_alnum_flag(client_index, 1);
        }
        break;
    case 26:
        if (busy == 0 && !is_ascii_only()) {
            w = m_control;
            t = w->composition_flags;
            if (t & TWindowKeyBoardBase::COMPOSITION_FLAG_JAPANESE_INPUT) {
                w->composition_flags = t & ~TWindowKeyBoardBase::COMPOSITION_FLAG_JAPANESE_INPUT;
                save_japanese_input_flag(client_index, 0);
                m_control->init();
            } else {
                w->composition_flags = t | TWindowKeyBoardBase::COMPOSITION_FLAG_JAPANESE_INPUT;
                save_japanese_input_flag(client_index, 1);
            }
        }
        break;
    case 27:
        if (!is_ascii_only()) {
            t = input_flags;
            if ((t & (INPUT_FLAG_ALT_HELD | INPUT_FLAG_SHIFT_HELD)) != (INPUT_FLAG_ALT_HELD | INPUT_FLAG_SHIFT_HELD)) {
                u32 u;
                w = m_control;
                u = w->composition_flags;
                if (u & TWindowKeyBoardBase::COMPOSITION_FLAG_FULL_WIDTH_ALNUM) {
                    w->composition_flags = u & ~TWindowKeyBoardBase::COMPOSITION_FLAG_FULL_WIDTH_ALNUM;
                    save_full_width_alnum_flag(client_index, 0);
                } else if (t & INPUT_FLAG_ALT_HELD) {
                    w->composition_flags = (u & ~TWindowKeyBoardBase::COMPOSITION_FLAG_ROMAJI) |
                                           ~((u & TWindowKeyBoardBase::COMPOSITION_FLAG_ROMAJI) |
                                             ~TWindowKeyBoardBase::COMPOSITION_FLAG_ROMAJI);
                    if (m_control->composition_flags & TWindowKeyBoardBase::COMPOSITION_FLAG_ROMAJI) {
                        save_romaji_flag(client_index, 1);
                    } else {
                        save_romaji_flag(client_index, 0);
                    }
                    break;
                }
                if (input_flags & INPUT_FLAG_SHIFT_HELD) {
                    m_control->composition_flags |= TWindowKeyBoardBase::COMPOSITION_FLAG_KATAKANA;
                    save_katakana_flag(client_index, 1);
                } else {
                    m_control->composition_flags &= ~TWindowKeyBoardBase::COMPOSITION_FLAG_KATAKANA;
                    save_katakana_flag(client_index, 0);
                }
            }
        }
        break;
    }
    return 1;
}

s32 TWindowKeyBoardHard::handle_dead_key(u8 key, u8 ch) {
    u32 layout;
    u32 i;

    layout = get_accent_layout();
    if (layout == 0 && key == KEYBOARD_KEY_9) {
        return 0;
    }
    for (i = 0; i < 7; i++) {
        if (ch == keyboard_dead_key_codes[i]) {
            if (!(keyboard_dead_key_layout_masks[layout] & (1 << i))) {
                return 0;
            }
            if (accent_index == i) {
                accent_index = 7;
                return 0;
            }
            accent_index = i;
            return 1;
        }
    }
    return 0;
}

u8 TWindowKeyBoardHard::apply_accent(u8 key) {
    u32 idx;
    s32 language;
    const u8 *p;
    u32 i;
    u8 language_mask;
    u8 c;

    idx = accent_index;
    if (idx >= 7) {
        return key;
    }
    accent_index = 7;
    language = get_accent_language();
    for (i = 0, p = keyboard_accent_base_chars; (s32)*p != 0; i++, p++) {
        if (key == *p) {
            language_mask = keyboard_accent_language_masks[i >> 1][idx];
            if (!(language_mask & (1 << language))) {
                return key;
            }
            c = keyboard_accent_composed_chars[i >> 1][idx];
            if (i & 1) {
                return c + 0x20;
            }
            if (c == 0xDF) {
                return key;
            }
            return c;
        }
    }
    return key;
}

s32 TWindowKeyBoardHard::get_accent_layout() {
    if (input_flags & INPUT_FLAG_ASCII_ONLY) {
        return 3;
    }
    switch ((s32)hardware_keyboard_state.get_layout()) {
    case KEYBOARD_LAYOUT_ES:
        return 1;
    case KEYBOARD_LAYOUT_FR:
        return 0;
    case KEYBOARD_LAYOUT_DE:
        return 2;
    default:
        return 3;
    }
}

s32 TWindowKeyBoardHard::get_accent_language() {
    if (input_flags & INPUT_FLAG_ASCII_ONLY) {
        return 3;
    }
    switch (current_language) {
    case LANGUAGE_ENGLISH:
    case LANGUAGE_FRENCH:
        return 0;
    case LANGUAGE_SPANISH:
        return 1;
    case LANGUAGE_GERMAN:
        return 2;
    case LANGUAGE_JAPANESE:
        return 3;
    }
    return reinterpret_cast<saddr>(this);
}

s32 TWindowKeyBoardHard::translate_key_char(u8 key, u16 *out_char) {
    s32 shift;
    u32 f;
    u16 c;

    f = input_flags;
    if (f & INPUT_FLAG_FR_DE_LAYOUT) {
        shift = f & INPUT_FLAG_UPPERCASE;
    } else if (is_printable_key(key)) {
        shift = input_flags & INPUT_FLAG_UPPERCASE;
    } else {
        shift = input_flags & INPUT_FLAG_SHIFT_HELD;
    }
    if (!(m_control->composition_flags & TWindowKeyBoardBase::COMPOSITION_FLAG_JAPANESE_INPUT) ||
        hardware_keyboard_state.get_layout() != KEYBOARD_LAYOUT_JP) {
        switch (hardware_keyboard_state.get_layout()) {
        case KEYBOARD_LAYOUT_JP:
            if ((input_flags & INPUT_FLAG_ALT_HELD) && current_language == LANGUAGE_JAPANESE) {
                *out_char = keyboard_jp_symbol_map[key];
            } else if (shift != 0) {
                *out_char = keyboard_jp_shifted_map[key];
            } else {
                *out_char = keyboard_jp_unshifted_map[key];
            }
            break;
        case KEYBOARD_LAYOUT_FR:
            if (input_flags & INPUT_FLAG_MENU_KEY_HELD) {
                *out_char = keyboard_fr_alternate_map[key];
            } else if (shift != 0) {
                *out_char = keyboard_fr_shifted_map[key];
            } else {
                *out_char = keyboard_fr_unshifted_map[key];
            }
            break;
        case KEYBOARD_LAYOUT_ES:
            if (input_flags & INPUT_FLAG_MENU_KEY_HELD) {
                *out_char = keyboard_es_alternate_map[key];
            } else if (shift != 0) {
                *out_char = keyboard_es_shifted_map[key];
            } else {
                *out_char = keyboard_es_unshifted_map[key];
            }
            break;
        case KEYBOARD_LAYOUT_DE:
            if (input_flags & INPUT_FLAG_MENU_KEY_HELD) {
                *out_char = keyboard_de_alternate_map[key];
            } else if (shift != 0) {
                *out_char = keyboard_de_shifted_map[key];
            } else {
                *out_char = keyboard_de_unshifted_map[key];
            }
            break;
        default:
            if (shift != 0) {
                *out_char = keyboard_us_shifted_map[key];
            } else {
                *out_char = keyboard_us_unshifted_map[key];
            }
            break;
        }
        if (m_control->composition_flags & TWindowKeyBoardBase::COMPOSITION_FLAG_JAPANESE_INPUT) {
            return (input_flags & INPUT_FLAG_SHIFT_HELD) ? 2 : 0;
        }
        return 1;
    }
    if (m_control->composition_flags & TWindowKeyBoardBase::COMPOSITION_FLAG_FULL_WIDTH_ALNUM) {
        if (input_flags & INPUT_FLAG_ALT_HELD) {
            *out_char = keyboard_jp_symbol_map[key];
        } else if (shift != 0) {
            *out_char = keyboard_jp_fullwidth_shifted_map[key];
        } else {
            *out_char = keyboard_jp_fullwidth_unshifted_map[key];
        }
        return 1;
    }
    if (m_control->composition_flags & TWindowKeyBoardBase::COMPOSITION_FLAG_ROMAJI) {
        if (is_printable_key(key)) {
            if (input_flags & INPUT_FLAG_ALT_HELD) {
                *out_char = keyboard_jp_symbol_map[key];
            } else if (shift != 0) {
                *out_char = keyboard_jp_shifted_map[key];
            } else {
                *out_char = keyboard_jp_unshifted_map[key];
            }
            return (input_flags & INPUT_FLAG_SHIFT_HELD) ? 2 : 0;
        }
        if (input_flags & INPUT_FLAG_ALT_HELD) {
            *out_char = keyboard_jp_symbol_map[key];
        } else if (shift != 0) {
            *out_char = keyboard_jp_fullwidth_shifted_map[key];
        } else {
            *out_char = keyboard_jp_fullwidth_unshifted_map[key];
        }
        return 1;
    }
    *out_char = lookup_key_char(key);
    if (!(m_control->composition_flags & TWindowKeyBoardBase::COMPOSITION_FLAG_KATAKANA)) {
        return 1;
    }
    c = *out_char;
    if (c < 0x829F) {
        return 1;
    }
    if (c > 0x82F1) {
        return 1;
    }
    if (c > 0x82DD) {
        *out_char = c + 1;
    }
    *out_char += 0xA1;
    return 1;
}

u16 TWindowKeyBoardHard::lookup_key_char(u8 key) {
    if (input_flags & INPUT_FLAG_SHIFT_HELD) {
        return keyboard_kana_shifted_map[key];
    }
    return keyboard_kana_unshifted_map[key];
}

s32 TWindowKeyBoardHard::has_non_modifier_key() {
    u32 i;
    u32 n;
    u8 c;
    if (is_keyboard_control_held()) {
        return 0;
    }
    n = hardware_keyboard_state.get_pending_count();
    for (i = 0; i < n; i++) {
        c = hardware_keyboard_state.get_pending_key(i);
        if (c != KEYBOARD_KEY_ENTER && c != KEYBOARD_KEY_ESC && c != KEYBOARD_KEY_BACKSPACE && c != KEYBOARD_KEY_UP &&
            c != KEYBOARD_KEY_DOWN && c != KEYBOARD_KEY_LEFT && c != KEYBOARD_KEY_RIGHT) {
            return 1;
        }
    }
    if (hardware_keyboard_state.is_key_pressed(KEYBOARD_KEY_RIGHT_SHIFT)) {
        return 1;
    }
    if (hardware_keyboard_state.is_key_pressed(KEYBOARD_KEY_LEFT_SHIFT)) {
        return 1;
    }
    if (hardware_keyboard_state.is_key_pressed(KEYBOARD_KEY_LEFT_CONTROL)) {
        return 1;
    }
    return hardware_keyboard_state.is_key_pressed(KEYBOARD_KEY_ALT) ? 1 : 0;
}

s32 TWindowKeyBoardHard::is_printable_key(u8 key) {
    if (key == KEYBOARD_KEY_UNDERSCORE) {
        return 1;
    }
    if (key < (u32)KEYBOARD_KEY_A) {
        return 0;
    }
    return key <= (u32)KEYBOARD_KEY_Z ? 1 : 0;
}

void TWindowKeyBoardHard::reset_status_text() {
    mode_label_timer = 0;
    input_flags |= INPUT_FLAG_WAITING_FOR_KEY;
}
