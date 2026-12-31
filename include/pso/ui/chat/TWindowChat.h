#ifndef PSO_UI_CHAT_TWINDOWCHAT_H
#define PSO_UI_CHAT_TWINDOWCHAT_H
#include "pso/system/task/TObject.h"
#include "types.h"

struct ChatShortcut;
struct TWindowKeyBoardBase;
struct TWindowKeyBoardHard;
struct TWindowKeyBoardSoft;

class TWindowChat : public TObject {
public:
    // inputMode (a u8): what the chat types with; X cycles through them while the text is empty.
    enum input_mode_id {
        INPUT_MODE_KEYBOARD = 0,    // the soft keyboard
        INPUT_MODE_WORD_SELECT = 1, // TWindowDD
        INPUT_MODE_SYMBOL_CHAT = 2, // TWindowChatSymbolCtrl
        INPUT_MODE_COUNT = 3,
    };

    // Bits of flags.
    enum flag_id {
        FLAG_SUSPENDED = 0x1,            // suspend: nothing runs until resume
        FLAG_INPUT_CLOSED = 0x2,         // no input window is open; Y opens one
        FLAG_HAS_TEXT = 0x4,             // the composer holds text
        FLAG_DPAD_SHORTCUTS_OFF = 0x8,   // the D-pad sends no chat shortcut
        FLAG_SUBMITTED = 0x10,           // a message was confirmed and waits in the result
        FLAG_INPUT_CANCELLED = 0x20,     // the input window was cancelled
        FLAG_PLAYER_HOLD = 0x40,         // field chat: the player is held while the input window is open
        FLAG_SYMBOL_CHAT_PREVIEW = 0x80, // a decided symbol chat is shown at once
        FLAG_CLOSE_AFTER_SEND = 0x200,
    };

    static const char *class_name;
    virtual void render();
    TWindowChat(TObject *object, ChatShortcut *result);
    virtual ~TWindowChat();
    // FLAG_PLAYER_HOLD or FLAG_CLOSE_AFTER_SEND: the chat closes once a message is sent.
    s32 closes_after_send();
    // Text is being typed, the chat is open, or the keyboard shows its status text.
    s32 is_chat_in_use();
    s32 update_word_select_window();
    s32 update_symbol_chat_window();
    virtual void run_task();

    s32 submit_keyboard_input();
    void resume();
    void handle_dpad_shortcuts();
    void close_all_children();
    void start_input();
    void reject_blank_keyboard_text();
    void set_symbol_chat_preview();
    void set_player_hold();
    void disable_dpad_shortcuts();
    void enable_dpad_shortcuts();
    // The chat closes once a message is sent (closes_after_send), without the field chat's player hold.
    void set_close_after_send();
    void open_next_input_window();

    u8 inputMode;
    u8 pad_1D;
    u16 flags;
    TWindowKeyBoardBase *composer;
    TWindowKeyBoardSoft *softKeyboard;
    TWindowKeyBoardHard *hardKeyboard;
    class TWindowBase *auxiliaryWindow;
    class TWindowChatSymbolCtrl *symbolChatWindow;
    class TWindowDD *wordSelectWindow;
    ChatShortcut *result; // what the player chose: its chat_shortcut_kind, then its payload
public:
    void suspend();
    void update_input_window();
    void handle_input_window_buttons();
    void set_submitted();
    void set_input_cancelled();
    int holds_player();
    int is_input_cancelled();
    int has_submission();
    int is_suspended();
    static struct SymbolChatPreset *open_symbol_chat(s32 *index);
    void consume_submission();
    void consume_input_cancelled();
};

#include <stddef.h>
LAYOUT_ASSERT(ChatBaseSize, sizeof(TObject) == 0x1C);
LAYOUT_ASSERT(ChatSize, sizeof(TWindowChat) == 0x3C);
#define CHAT_OFFSET(field, offset) LAYOUT_ASSERT(ChatOffset_##field, offsetof(TWindowChat, field) == offset)
CHAT_OFFSET(inputMode, 0x1C);
CHAT_OFFSET(flags, 0x1E);
CHAT_OFFSET(composer, 0x20);
CHAT_OFFSET(softKeyboard, 0x24);
CHAT_OFFSET(hardKeyboard, 0x28);
CHAT_OFFSET(auxiliaryWindow, 0x2C);
CHAT_OFFSET(symbolChatWindow, 0x30);
CHAT_OFFSET(wordSelectWindow, 0x34);
CHAT_OFFSET(result, 0x38);
#undef CHAT_OFFSET

inline void TWindowChat::set_close_after_send() {
    flags |= FLAG_CLOSE_AFTER_SEND;
}

#endif
