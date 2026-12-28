#ifndef PSO_UI_WINDOW_TWINDOWKEYBOARDHARD_H
#define PSO_UI_WINDOW_TWINDOWKEYBOARDHARD_H

#include "types.h"
#include "pso/ui/window/TWindowBase.h"

struct TWindowKeyBoardBase;

struct TWindowKeyBoardHard : public TWindowBase {
    static const char *class_name;
    TWindowKeyBoardHard(TWindowKeyBoardBase *control);
    virtual ~TWindowKeyBoardHard();
    void draw_status_text(WindowDrawContext *context);
    void update_modifier_flags();
    void process_all_key_states();
    void process_key_input(u8);
    s32 handle_control_key(u8);
    s32 handle_dead_key(u8, u8);
    u8 apply_accent(u8);
    s32 get_accent_layout();
    u16 lookup_key_char(u8);
    int is_uppercase_only();
    int is_ascii_only();

    // Bits of input_flags (0x100, which reset_status_text sets and the next typed key clears, has no name).
    enum input_flag_id {
        INPUT_FLAG_FR_DE_LAYOUT = 0x1, // the keyboard has the French or the German layout: Shift releases the caps lock
        INPUT_FLAG_CONTROL_HELD = 0x2, // no key is typed while it is held
        INPUT_FLAG_ALT_HELD = 0x4,
        INPUT_FLAG_MENU_KEY_HELD = 0x8,
        INPUT_FLAG_CAPS_LOCK = 0x10, // control key 30 sets or toggles it
        INPUT_FLAG_UPPERCASE = 0x20, // Shift or the caps lock, not both
        INPUT_FLAG_ASCII_ONLY = 0x40,
        INPUT_FLAG_SHIFT_HELD = 0x80,
        INPUT_FLAG_PAUSED = 0x200, // pause_input / resume_input
        INPUT_FLAG_UPPERCASE_ONLY = 0x400,
        INPUT_FLAG_ALNUM_ONLY = 0x800,
        INPUT_FLAG_DIGITS_ONLY = 0x1000,
    };

    u32 input_flags;
    u32 m_64;
    s32 mode_label_timer; // frames the input-mode label stays drawn after a key press (60 in Japanese)
    u32 accent_index;
    TWindowKeyBoardBase *m_control;
    void release_keyboard();
    virtual void render();
    // Game options from the character save record (get_rumble_option: 1 = rumble off).
    static s32 get_button_config_option(s32 client_id);
    virtual void run_task();
    static void save_katakana_flag(s32 client_id, s32 value);
    static void save_romaji_flag(s32 client_id, s32 value);
    static void save_japanese_input_flag(s32 client_id, s32 value);
    static void save_full_width_alnum_flag(s32 client_id, s32 value);
    // Input flag 0x200: pause_input sets it when the chat submits or hides the keyboard, resume_input clears it
    // when the keyboard opens again; while it is set run_task reads no keys and render shows no mode label.
    int is_input_paused();
    // Stops the input-mode status text and sets input flag 0x100 until the next key.
    void reset_status_text();
    // mode_label_timer counts the frames the input-mode status text stays up.
    s32 is_status_text_shown();
    s32 is_printable_key(u8 key);
    s32 has_non_modifier_key();
    s32 translate_key_char(u8 key, u16 *out_char);
    s32 get_accent_language();
    void set_ascii_only();
    void set_uppercase_only();
    void set_alnum_only();
    void set_digits_only();
    void pause_input();
    void resume_input();
    int is_key_held();
};

// The keyboard option bits of a player's character save record (the argument is the player index).
// Option bit 0x80: load_input_mode_options turns it into composition flag 8, which makes the Japanese keyboard
// convert romaji to katakana instead of hiragana.
int test_keyboard_katakana_flag(s32 client);
int test_keyboard_romaji_flag(s32 client);
int test_keyboard_full_width_alnum_flag(s32 client);
int test_keyboard_japanese_input_flag(s32 client);
// The map direction option (GAME_OPTION_MAP_DIRECTION): mask 1 of the same flags (TRaderMapCore::update_target,
// TWindowSubOption).

LAYOUT_ASSERT(TWindowKeyBoardHard_size, sizeof(TWindowKeyBoardHard) == 0x74);

inline int TWindowKeyBoardHard::is_key_held() {
    return (input_flags & 0x100) != 0;
}

inline void TWindowKeyBoardHard::resume_input() {
    input_flags &= ~INPUT_FLAG_PAUSED;
}

inline void TWindowKeyBoardHard::pause_input() {
    input_flags |= INPUT_FLAG_PAUSED;
}

#endif
