#ifndef PSO_UI_WINDOW_TWINDOWSUBINFORMATIONBOARD_H
#define PSO_UI_WINDOW_TWINDOWSUBINFORMATIONBOARD_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/network/TProtocol.h"

struct TWindowMainMenu;
struct TKeyBoardControl;
struct TWindowMenu;
struct TWindowMessage;
struct TWindowMessageYesNo;

// The states of run_task. The view and write entries of the menu carry the state they start as their value.
enum TWindowSubInformationBoard_state {
    INFO_BOARD_STATE_INIT = 0,
    INFO_BOARD_STATE_OPEN_MENU = 1,
    INFO_BOARD_STATE_MENU = 2,
    INFO_BOARD_STATE_VIEW_BOARD = 3,
    INFO_BOARD_STATE_WAIT_FOR_BOARD = 4,
    INFO_BOARD_STATE_RELEASE_BOARD = 5,
    INFO_BOARD_STATE_OPEN_BOARD_PAGES = 6,
    INFO_BOARD_STATE_BOARD_PAGES = 7,
    INFO_BOARD_STATE_CLOSE_BOARD_PAGES = 8,
    INFO_BOARD_STATE_WRITE = 9,
    INFO_BOARD_STATE_KEYBOARD = 10,
    INFO_BOARD_STATE_CLOSE_KEYBOARD = 11,
    INFO_BOARD_STATE_CLOSED = 12,
};

struct TWindowSubInformationBoard : public TObject {
    static const char *class_name;
    TWindowSubInformationBoard(TObject *parent, s32 client);
    virtual ~TWindowSubInformationBoard();
    TWindowMessage *open_card_info_window();
    u8 state;
    u8 _pad1D[0x3];
    s32 client;
    u32 shown_index; // index set_page/set_message_index last showed; -1 after a new message window
    TWindowMainMenu *parent_menu;
    TWindowMenu *menu_window;       // create_info_board_menu (TWindowMenu)
    TWindowMenu *page_menu;         // create_board_menu: one entry per info-board page, picks set_page
    TWindowMessage *message_window; // TWindowMessage::create (open_card_info_window, show_card_a7)
    TWindowMessageYesNo *dialog_window;
    TKeyBoardControl *keyboard;
    TRecvInfoBoard board; // request_info_board copies the D8 reply here
    virtual void render();
    virtual void run_task();
    static void clear_if_current(TRecvInfoBoard *board);
    void set_page(s32 page);
    void set_message_index(s32 index);
    TKeyBoardControl *open_keyboard();
    TWindowMessage *show_card_a7();
    TWindowMenu *create_info_board_menu();
    TWindowMenu *create_board_menu();
};

LAYOUT_ASSERT(TWindowSubInformationBoard_size, sizeof(TWindowSubInformationBoard) == 0x914);

#endif
