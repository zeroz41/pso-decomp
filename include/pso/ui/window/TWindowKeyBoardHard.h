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
    u32 input_flags;
    u32 m_64;
    s32 mode_label_timer; // frames the input-mode label stays drawn after a key press (60 in Japanese)
    u32 accent_index;
    TWindowKeyBoardBase *m_control;
    void release_keyboard();
    virtual void render();
    // Game options from the character save record (get_rumble_option: 1 = rumble off).
    static s32 get_button_config_option(s32 client_id);
    static s32 get_rumble_option(s32 client_id);
    virtual void run_task();
    static void set_bits_shift7(s32 client_id, s32 value);
    static void update_card_window_page_flags(s32 client_id, s32 value);
    static void clear_card_window_flag(s32 client_id, s32 value);
    static void set_card_window_flag(s32 client_id, s32 value);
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
int test_keyboard_card_flag_64(s32 client);
int test_keyboard_card_flag_32(s32 client);
int test_keyboard_card_flag_16(s32 client);
// The map direction option (GAME_OPTION_MAP_DIRECTION): mask 1 of the same flags (TRaderMapCore::update_target,
// TWindowSubOption).

LAYOUT_ASSERT(TWindowKeyBoardHard_size, sizeof(TWindowKeyBoardHard) == 0x74);

inline int TWindowKeyBoardHard::is_key_held() {
    return (input_flags & 0x100) != 0;
}

inline void TWindowKeyBoardHard::resume_input() {
    input_flags &= ~0x200;
}

inline void TWindowKeyBoardHard::pause_input() {
    input_flags |= 0x200;
}

#endif
