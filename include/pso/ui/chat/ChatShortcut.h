#ifndef PSO_UI_CHAT_CHAT_SHORTCUT_H
#define PSO_UI_CHAT_CHAT_SHORTCUT_H

#include "types.h"
#include "pso/ui/window/WordSelectMessage.h"

// What a chat shortcut sends.
enum chat_shortcut_kind {
    CHAT_SHORTCUT_KIND_NONE = 0,
    CHAT_SHORTCUT_KIND_TEXT = 1,
    CHAT_SHORTCUT_KIND_WORD_SELECT = 2,
    CHAT_SHORTCUT_KIND_SYMBOL_CHAT = 3,
};

// The chat shortcuts of a character (get_chat_shortcut): four on the + Control Pad, four more with
// the control button held, and one per function key.
enum chat_shortcut_index {
    CHAT_SHORTCUT_UP = 0,
    CHAT_SHORTCUT_RIGHT = 1,
    CHAT_SHORTCUT_LEFT = 2,
    CHAT_SHORTCUT_DOWN = 3,
    CHAT_SHORTCUT_CONTROL_UP = 4,
    CHAT_SHORTCUT_CONTROL_RIGHT = 5,
    CHAT_SHORTCUT_CONTROL_LEFT = 6,
    CHAT_SHORTCUT_CONTROL_DOWN = 7,
    CHAT_SHORTCUT_F1 = 8,
    CHAT_SHORTCUT_F2 = 9,
    CHAT_SHORTCUT_F3 = 10,
    CHAT_SHORTCUT_F4 = 11,
    CHAT_SHORTCUT_F5 = 12,
    CHAT_SHORTCUT_F6 = 13,
    CHAT_SHORTCUT_F7 = 14,
    CHAT_SHORTCUT_F8 = 15,
    CHAT_SHORTCUT_F9 = 16,
    CHAT_SHORTCUT_F10 = 17,
    CHAT_SHORTCUT_F11 = 18,
    CHAT_SHORTCUT_F12 = 19,
    CHAT_SHORTCUT_COUNT = 20,
};

struct ChatShortcutKind {
    u32 value; // chat_shortcut_kind

    ChatShortcutKind &operator=(const ChatShortcutKind &src);
};

// What a chat shortcut sends, by its kind.
union ChatShortcutBody {
    char text[80];             // CHAT_SHORTCUT_KIND_TEXT
    WordSelectMessage message; // CHAT_SHORTCUT_KIND_WORD_SELECT
    s32 symbol_chat_preset;    // CHAT_SHORTCUT_KIND_SYMBOL_CHAT: index of the preset
};

// One chat shortcut of the character's save record: the kind and the text, message or symbol chat it sends.
struct ChatShortcut {
    ChatShortcutKind kind;
    ChatShortcutBody body;

    ChatShortcut &operator=(const ChatShortcut &src);
};

LAYOUT_ASSERT(ChatShortcut_size, sizeof(ChatShortcut) == 0x54);

#endif
