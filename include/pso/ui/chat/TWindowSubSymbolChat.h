#ifndef PSO_UI_CHAT_TWINDOWSUBSYMBOLCHAT_H
#define PSO_UI_CHAT_TWINDOWSUBSYMBOLCHAT_H

#include "types.h"
#include "pso/system/task/TObject.h"

struct TWindowMainMenu;
class TWindowCheckBox;
struct SymbolChatPreset;
struct TWindowChatSymbol;
struct TWindowMenu;
struct TWindowMessageYesNo;
class TKeyBoardControl;
struct TWindowSubSymbolChatFaceType;
struct TWindowSubSymbolChatParts;
struct TWindowSubSymbolChatPartsSet;
struct TWindowCallBack;
struct TWindowSubSymbolChatHelp;

// TWindowSubSymbolChat::selected_value, which holds the window's state. The menus' entry values are
// states: run_task stores the selected value. An OPEN_ state builds its window and falls into the next
// one.
enum symbol_chat_state_id {
    SYMBOL_CHAT_INIT = 0,
    SYMBOL_CHAT_OPEN_PRESET_LIST = 1,
    SYMBOL_CHAT_PRESET_LIST = 2,
    SYMBOL_CHAT_PRESET_SELECTED = 3, // a preset was picked
    SYMBOL_CHAT_OPEN_MAIN_MENU = 4,
    SYMBOL_CHAT_MAIN_MENU = 5,
    SYMBOL_CHAT_OPEN_FACE_TYPE_MENU = 6, // the main menu's "Face Type"
    SYMBOL_CHAT_FACE_TYPE_MENU = 7,
    SYMBOL_CHAT_OPEN_FACE_TYPE_CHANGE = 8, // "Change"
    SYMBOL_CHAT_FACE_TYPE_CHANGE = 9,
    SYMBOL_CHAT_OPEN_NEW_PARTS_MENU = 10, // "New Parts"
    SYMBOL_CHAT_NEW_PARTS_MENU = 11,
    SYMBOL_CHAT_OPEN_FACE_PARTS_LIST = 12, // "Face Parts": up to 12, placed freely
    SYMBOL_CHAT_FACE_PARTS_LIST = 13,
    SYMBOL_CHAT_OPEN_FACE_PARTS_PLACE = 14,
    SYMBOL_CHAT_FACE_PARTS_PLACE = 15,
    SYMBOL_CHAT_OPEN_OBJECT_PARTS_LIST = 16, // "Object Parts": one per corner
    SYMBOL_CHAT_OBJECT_PARTS_LIST = 17,
    SYMBOL_CHAT_OPEN_OBJECT_PARTS_PLACE = 18,
    SYMBOL_CHAT_OBJECT_PARTS_PLACE = 19,
    SYMBOL_CHAT_OPEN_PARTS_EDIT_MENU = 20, // "Parts Edit"
    SYMBOL_CHAT_PARTS_EDIT_MENU = 21,
    SYMBOL_CHAT_OPEN_MOVE_PARTS_LIST = 22, // "Move Parts"
    SYMBOL_CHAT_PARTS_EDIT_LIST = 23,      // for both Move Parts and Delete Parts
    SYMBOL_CHAT_OPEN_MOVE_PARTS_PLACE = 24,
    SYMBOL_CHAT_MOVE_PARTS_PLACE = 25,
    SYMBOL_CHAT_OPEN_DELETE_PARTS_LIST = 26,   // "Delete Parts"
    SYMBOL_CHAT_DELETE_PARTS_LIST_UNUSED = 27, // shares PARTS_EDIT_LIST's case
    SYMBOL_CHAT_DELETE_ALL_PARTS = 28,         // "Delete All"
    SYMBOL_CHAT_DELETE_ALL_PARTS_APPLY = 29,
    SYMBOL_CHAT_OPEN_COPY_LIST = 30, // "Copy"
    SYMBOL_CHAT_COPY_LIST = 31,
    SYMBOL_CHAT_USE_CAPTURE = 32, // "Capture": take the captured symbol chat
    SYMBOL_CHAT_USE_CAPTURE_APPLY = 33,
    SYMBOL_CHAT_OPEN_SE_MENU = 34, // "Change SE"
    SYMBOL_CHAT_SE_MENU = 35,
    SYMBOL_CHAT_OPEN_SE_CONFIRM = 36, // "Is this SE okay?"
    SYMBOL_CHAT_SE_CONFIRM = 37,
    SYMBOL_CHAT_OPEN_CAPTURE_OPTION = 38, // the main menu's "Capture": TRUE / FALSE
    SYMBOL_CHAT_CAPTURE_OPTION = 39,
    SYMBOL_CHAT_OPEN_NAME_KEYBOARD = 40, // "Register Symbols": the name entry
    SYMBOL_CHAT_NAME_KEYBOARD = 41,
    SYMBOL_CHAT_CLOSED = 42,
};

struct TWindowSubSymbolChat : public TObject {
    static void *instance;
    TWindowSubSymbolChat(TObject *parent, s32 client);
    virtual ~TWindowSubSymbolChat();
    static const char *class_name;
    void add_part_at_cursor();
    void set_face_part_from_cursor();
    u8 selected_value;
    u8 _pad1D[0x1];
    s16 symbol_index;
    s32 selected_list_index;
    u32 client_id;
    SymbolChatPreset *selected_preset;
    TWindowMainMenu *parent_menu;
    TWindowChatSymbol *symbol_window;
    TWindowChatSymbol *second_symbol_window;
    TWindowMenu *symbol_list;
    TWindowMenu *main_menu;
    TWindowMessageYesNo *confirm_window;
    TWindowCheckBox *option_window;
    TWindowSubSymbolChatFaceType *face_type_window;
    TWindowSubSymbolChatParts *parts;
    TWindowSubSymbolChatPartsSet *parts_set;
    TWindowSubSymbolChatHelp *help_window;
    TKeyBoardControl *keyboard;
    TWindowCallBack *close_callback;
    static s32 compute_total_height();
    static s32 calc_remaining_slots();
    static unsigned char get_pending_symbol_chat_count();
    static s32 count_instance_empty_slots();
    static s32 update_layout();
    static void update_symbol_chat_result(s32 index);
    static void play_symbol_sound(s32 sound_index);
    u8 *get_symbol_chat_data();
    static SymbolChatPreset *get_instance();
    int is_initialized();
    static void close_child(void *window, void *frame_context);
    s32 is_card_confirmed();
    void update_sub_window();
    void update_state();
    void draw_selected_entry();
    TKeyBoardControl *create_keyboard_control();
    TWindowCheckBox *create_confirm_window();
    TWindowMessageYesNo *open_confirm_prompt();
    TWindowMenu *create_menu();
    static TWindowMenu *create_menu(TWindowSubSymbolChat *chat);
    TWindowSubSymbolChatPartsSet *create_parts_set();
    TWindowSubSymbolChatParts *create_parts();
    void open_menu(TWindowMenu *menu);
    TWindowMenu *open_edit_menu();
    TWindowMenu *open_main_menu();
    void apply_symbol();
    TWindowMenu *create_symbol_list_card();
    TWindowChatSymbol *create_chat_symbol_window(s32 index);
    virtual void render();
    virtual void run_task();
    static void set_flag_bit1(s32 *flags);
    TWindowSubSymbolChat *commit(s32 *src);
    // The "New Parts" menu.
    TWindowMenu *create_new_parts_menu();
};

LAYOUT_ASSERT(TWindowSubSymbolChat_size, sizeof(TWindowSubSymbolChat) == 0x60);

SymbolChatPreset *get_symbol_chat_receive_buffer(void);
void send_selected_symbol_chat(s32 *preset_index);

// 0x58-byte record held in symbol_chat_receive_buffer; its compiler-generated operator=
// copies the char array at +4 with __copy and the word array at +0x1C as a block.
struct SymbolChatPresetCopy {
    s32 value;
    u8 pad_4[0x17];
    u32 pad_1C[0xF];
};

#endif
