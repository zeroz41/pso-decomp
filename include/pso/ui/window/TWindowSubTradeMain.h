#ifndef PSO_UI_WINDOW_TWINDOWSUBTRADEMAIN_H
#define PSO_UI_WINDOW_TWINDOWSUBTRADEMAIN_H

#include "types.h"

class TWindowInputNumber;
class TWindowBase;
class TWindowMenuIconLine;
struct TWindowMenu;
class TWindowHelpItem;
#include "pso/system/task/TObject.h"
#include "pso/ui/chat/ChatShortcut.h"
#include "pso/system/CharacterSaveRecordLookup.h"

struct TWindowMainMenu;
struct TWindowMenu;
struct TWindowSubEquipKind;
struct TWindowMessageYesNo;
class TWindowChat;
struct NJS_POINT2;

// The states of run_task, named after the menu texts of the entries that start them (build_trade_menu,
// create_trade_menu: the entry values are states).
enum TWindowSubTradeMain_state {
    TRADE_MAIN_STATE_INIT = 0,
    TRADE_MAIN_STATE_OPEN_MENU = 1,
    TRADE_MAIN_STATE_MENU = 2,
    TRADE_MAIN_STATE_ADD_ITEM = 3,
    TRADE_MAIN_STATE_ADD_ITEM_LIST = 4,
    TRADE_MAIN_STATE_CLOSE_ADD_ITEM_LIST = 5,
    TRADE_MAIN_STATE_ADD_ITEM_DECIDED = 6,
    TRADE_MAIN_STATE_ADD_ITEM_AMOUNT = 7,
    TRADE_MAIN_STATE_ADD_ITEM_AMOUNT_CANCELLED = 8,
    TRADE_MAIN_STATE_ADD_ITEM_DONE = 9,
    TRADE_MAIN_STATE_CANCEL_CANDIDATE = 10,
    TRADE_MAIN_STATE_CANCEL_CANDIDATE_LIST = 11,
    TRADE_MAIN_STATE_CLOSE_CANCEL_CANDIDATE_LIST = 12,
    TRADE_MAIN_STATE_CANCEL_CANDIDATE_DECIDED = 13,
    TRADE_MAIN_STATE_CANCEL_CANDIDATE_AMOUNT = 14,
    TRADE_MAIN_STATE_CANCEL_CANDIDATE_AMOUNT_CANCELLED = 15,
    TRADE_MAIN_STATE_CANCEL_CANDIDATE_DONE = 16,
    TRADE_MAIN_STATE_VERIFY_ITEMS = 17,
    TRADE_MAIN_STATE_VERIFY_ITEMS_LIST = 18,
    TRADE_MAIN_STATE_CLOSE_VERIFY_ITEMS_LIST = 19,
    TRADE_MAIN_STATE_CONFIRMED = 20,
    TRADE_MAIN_STATE_CONFIRMED_MENU = 21,
    TRADE_MAIN_STATE_CANCEL_CONFIRMATION = 22,
    TRADE_MAIN_STATE_CANCEL_TRADE = 23,
    TRADE_MAIN_STATE_CANCEL_TRADE_PROMPT = 24,
    TRADE_MAIN_STATE_CLOSE_CANCEL_TRADE_PROMPT = 25,
    TRADE_MAIN_STATE_FINAL_CONFIRMATION = 26,
    TRADE_MAIN_STATE_FINAL_CONFIRMATION_PROMPT = 27,
    TRADE_MAIN_STATE_WAIT_FOR_FINAL_CONFIRMATION = 28,
    TRADE_MAIN_STATE_CLOSE_FINAL_CONFIRMATION_DIALOG = 29,
    TRADE_MAIN_STATE_OPEN_TRADE_STATUS = 30,
    TRADE_MAIN_STATE_TRADE_STATUS = 31,
    TRADE_MAIN_STATE_RESET_TRADE_SESSION = 32,
    TRADE_MAIN_STATE_CLOSED = 34,
};

struct TWindowSubTradeMain : public TObject {
    TWindowSubTradeMain(TWindowMainMenu *parent, s32 client);
    virtual ~TWindowSubTradeMain();
    static const char *class_name;
    TWindowMessageYesNo *open_confirm_prompt();
    TWindowSubEquipKind *create_trade_window();
    TWindowSubEquipKind *open_trade_equip_window();
    TWindowSubEquipKind *create_list();
    TWindowInputNumber *create_input_number(s32 maximum);
    TWindowHelpItem *create_help_item();
    void set_displayed_item(s32);
    void set_labels(s32);
    void set_child_windows_enabled(s32);
    u8 state;
    u8 flags;
    u8 pad_1E[0x2];
    s32 timer;
    u32 displayed_item;
    u32 client_id;
    TWindowMainMenu *parent_menu;
    TWindowMenu *menu;
    TWindowMenu *confirm;
    TWindowMessageYesNo *dialog;
    TWindowSubEquipKind *offer;
    TWindowSubEquipKind *request;
    TWindowSubEquipKind *list;
    TWindowInputNumber *input_number;
    TWindowHelpItem *help_item;
    TWindowChat *chat;
    ChatShortcut submission;
    static int get_warp_state();
    void finish();
    static void draw_offer(u32 item_id, s32 amount);
    static void draw_request(u32 item_id, s32 amount);
    // Opens the status window once the trade list was sent.
    void show_trade_status();
    TWindowMessageYesNo *open_confirm_yes_no();
    TWindowMessageYesNo *open_option_dialog(const char *message);
    TWindowMessageYesNo *open_option_dialog_thunk(const char *message);
    TWindowMessageYesNo *open_status_window();
    TWindowMessageYesNo *update_from_lobby();
    TWindowMenu *create_trade_menu();
    TWindowMenu *build_trade_menu();
    virtual void render();
    virtual void run_task();
    void forward_to_child(s32 trade_state);
    void notify_child_if_present(s32 trade_state);
    void draw_item_slot();
    void update_trade_window();
    void update_position_if_changed(TWindowBase *window, NJS_POINT2 *position);
};

LAYOUT_ASSERT(TWindowSubTradeMain_size, sizeof(TWindowSubTradeMain) == 0xA8);
#endif
