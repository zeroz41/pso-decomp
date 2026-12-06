#ifndef PSO_UI_CHAT_TWINDOWSUBSHORTMAIL_H
#define PSO_UI_CHAT_TWINDOWSUBSHORTMAIL_H

#include <stddef.h>
#include "types.h"
#include "pso/system/task/TObject.h"

struct TWindowMainMenu;
class TWindowMenuIconLine;
struct TWindowMessage;
struct TWindowMenu;
struct TWindowComCard;
struct TWindowMessageYesNo;

class TKeyBoardControl;

// TWindowSubShortMail::state. The menus' entry values are states: run_task stores the selected
// value. An OPEN_ state builds its window and falls into the next one. 5 and 6 do nothing.
enum short_mail_state_id {
    SHORT_MAIL_INIT = 0,
    SHORT_MAIL_OPEN_MAIN_MENU = 1,
    SHORT_MAIL_MAIN_MENU = 2,
    SHORT_MAIL_OPEN_CARD_LIST = 3, // the main menu's "Send Mail"
    SHORT_MAIL_CARD_LIST = 4,
    SHORT_MAIL_OPEN_MAIL_LIST = 7, // "Received Mail"
    SHORT_MAIL_MAIL_LIST = 8,
    SHORT_MAIL_OPEN_ACTION_MENU = 9,
    SHORT_MAIL_ACTION_MENU = 10,
    SHORT_MAIL_OPEN_KEYBOARD = 11, // the action menu's "Reply"; also after picking a card
    SHORT_MAIL_KEYBOARD = 12,
    SHORT_MAIL_OPEN_SEND_CONFIRM = 13,
    SHORT_MAIL_SEND_CONFIRM = 14,
    SHORT_MAIL_SEARCH = 15, // "Search"
    SHORT_MAIL_SEARCH_DONE = 16,
    SHORT_MAIL_OPEN_DELETE_CONFIRM = 17, // "Delete"
    SHORT_MAIL_DELETE_CONFIRM = 18,
    SHORT_MAIL_ANSWER_SERVICE = 19, // the main menu's "Answer Service"
    SHORT_MAIL_OPEN_ANSWER_MENU = 20,
    SHORT_MAIL_ANSWER_MENU = 21,
    SHORT_MAIL_OPEN_ANSWER_ON_OFF = 22, // "Answer ON/OFF"
    SHORT_MAIL_ANSWER_ON_OFF = 23,
    SHORT_MAIL_OPEN_RESPONSE_KEYBOARD = 24, // "Change Response"
    SHORT_MAIL_RESPONSE_KEYBOARD = 25,
    SHORT_MAIL_OPEN_RESPONSE_CONFIRM = 26,
    SHORT_MAIL_RESPONSE_CONFIRM = 27,
    SHORT_MAIL_CLOSED = 28,
};

struct TWindowSubShortMail : public TObject {
    TWindowSubShortMail(TWindowMainMenu *parent, s32 client_id);
    virtual ~TWindowSubShortMail();
    virtual void run_task();
    virtual void render();
    TWindowMenuIconLine *create_list_item();
    static TKeyBoardControl *create_keyboard();
    static TWindowMessageYesNo *open_send_confirm_prompt(TObject *parent, int client_id);
    TWindowMessageYesNo *open_delete_confirm_prompt();
    TWindowMessageYesNo *open_response_confirm_prompt();
    void find_target_user();
    static s32 is_active();
    void close();
    void update_mail_count();
    s32 refresh_mail_list(TWindowMenuIconLine *list);
    TWindowMenu *create_menu();
    TWindowMenu *build_menu();
    TWindowMenu *create_answer_menu();
    TWindowMenu *create_answer_status_window();
    static TWindowMenu *create_answer_on_off_menu();

    static const char *class_name;

    u8 state;
    u8 pad_1d[0x3];
    s32 client_id;
    u32 mail_id;
    s32 card_index;
    s32 target_card_id;
    u32 reply_mail_id;
    TWindowMainMenu *parent;
    TWindowMenuIconLine *mail_list;
    TWindowMessage *message_window;
    TWindowMenu *main_menu;
    TWindowMenu *action_menu;
    TWindowMenu *answer_status_window;
    TWindowMenu *answer_on_off_menu;
    TWindowMessageYesNo *confirm_window;
    TWindowMenu *card_list;
    TWindowComCard *card_window;
    TKeyBoardControl *keyboard;
};

LAYOUT_ASSERT(TWindowSubShortMailKeyboardOffset, offsetof(TWindowSubShortMail, keyboard) == 0x5C);
LAYOUT_ASSERT(TWindowSubShortMail_size, sizeof(TWindowSubShortMail) == 0x60);
#endif
