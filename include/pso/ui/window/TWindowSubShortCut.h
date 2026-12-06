#ifndef PSO_UI_WINDOW_TWINDOWSUBSHORTCUT_H
#define PSO_UI_WINDOW_TWINDOWSUBSHORTCUT_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/system/CharacterSaveRecordLookup.h"

struct TWindowMainMenu;

struct TWindowSubShortCutList;
struct TWindowMenu;
struct TWindowMessageYesNo;
class TWindowChat;
struct TWindowShortCut;

// The states of run_task. The register and delete entries of the menu carry the state they start as their value.
enum TWindowSubShortCut_state {
    SUB_SHORTCUT_STATE_INIT = 0,
    SUB_SHORTCUT_STATE_OPEN_SHORTCUT_LIST = 1,
    SUB_SHORTCUT_STATE_SHORTCUT_LIST = 2,
    SUB_SHORTCUT_STATE_OPEN_MENU = 3,
    SUB_SHORTCUT_STATE_MENU = 4,
    SUB_SHORTCUT_STATE_REGISTER = 5,
    SUB_SHORTCUT_STATE_CHAT_INPUT = 6,
    SUB_SHORTCUT_STATE_OPEN_REGISTER_CONFIRM = 7,
    SUB_SHORTCUT_STATE_REGISTER_CONFIRM = 8,
    SUB_SHORTCUT_STATE_DELETE = 9,
    SUB_SHORTCUT_STATE_DELETE_CONFIRM = 10,
    SUB_SHORTCUT_STATE_CLOSED = 11,
};

struct TWindowSubShortCut : public TObject {
    TWindowSubShortCut(TObject *parent, s32 client);
    virtual ~TWindowSubShortCut();
    static const char *class_name;
    TWindowSubShortCutList *open_com_card_list();
    u8 state;
    u8 pad_1D[0x3];
    s32 client_id;
    u32 shortcut_slot;
    TWindowMainMenu *parent_menu;
    TWindowSubShortCutList *com_card_list;
    TWindowMenu *menu;
    TWindowMessageYesNo *confirm_window;
    TWindowChat *chat_window;
    TWindowShortCut *shortcut_window;
    ChatShortcut chat_submission; // written by the chat window, saved by store_chat_shortcut
    TWindowMessageYesNo *open_confirm_message();
    TWindowMessageYesNo *open_confirm_prompt();
    TWindowMenu *open_menu();
    virtual void render();
    virtual void run_task();
};

LAYOUT_ASSERT(TWindowSubShortCut_size, sizeof(TWindowSubShortCut) == 0x94);
#endif
