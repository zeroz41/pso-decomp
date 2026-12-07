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

struct TWindowSubShortCut : public TObject {
    // The states of run_task. The register and delete entries of the menu carry the state they start as their value.
    enum state_id {
        STATE_INIT = 0,
        STATE_OPEN_SHORTCUT_LIST = 1,
        STATE_SHORTCUT_LIST = 2,
        STATE_OPEN_MENU = 3,
        STATE_MENU = 4,
        STATE_REGISTER = 5,
        STATE_CHAT_INPUT = 6,
        STATE_OPEN_REGISTER_CONFIRM = 7,
        STATE_REGISTER_CONFIRM = 8,
        STATE_DELETE = 9,
        STATE_DELETE_CONFIRM = 10,
        STATE_CLOSED = 11,
    };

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
    TWindowMessageYesNo *open_delete_confirm_prompt();
    TWindowMessageYesNo *open_register_confirm_prompt();
    TWindowMenu *open_menu();
    virtual void render();
    virtual void run_task();
};

LAYOUT_ASSERT(TWindowSubShortCut_size, sizeof(TWindowSubShortCut) == 0x94);
#endif
