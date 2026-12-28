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
#include "pso/object/warp/ForestWarpResources.h"

struct TWindowMainMenu;
struct TWindowMenu;
struct TWindowSubEquipKind;
struct TWindowMessageYesNo;
class TWindowChat;
struct NJS_POINT2;

struct TWindowSubTradeMain : public TObject {
    // The states of run_task, named after the menu texts of the entries that start them (build_trade_menu,
    // create_trade_menu: the entry values are states).
    enum state_id {
        STATE_INIT = 0,
        STATE_OPEN_MENU = 1,
        STATE_MENU = 2,
        STATE_ADD_ITEM = 3,
        STATE_ADD_ITEM_LIST = 4,
        STATE_CLOSE_ADD_ITEM_LIST = 5,
        STATE_ADD_ITEM_DECIDED = 6,
        STATE_ADD_ITEM_AMOUNT = 7,
        STATE_ADD_ITEM_AMOUNT_CANCELLED = 8,
        STATE_ADD_ITEM_DONE = 9,
        STATE_CANCEL_CANDIDATE = 10,
        STATE_CANCEL_CANDIDATE_LIST = 11,
        STATE_CLOSE_CANCEL_CANDIDATE_LIST = 12,
        STATE_CANCEL_CANDIDATE_DECIDED = 13,
        STATE_CANCEL_CANDIDATE_AMOUNT = 14,
        STATE_CANCEL_CANDIDATE_AMOUNT_CANCELLED = 15,
        STATE_CANCEL_CANDIDATE_DONE = 16,
        STATE_VERIFY_ITEMS = 17,
        STATE_VERIFY_ITEMS_LIST = 18,
        STATE_CLOSE_VERIFY_ITEMS_LIST = 19,
        STATE_CONFIRMED = 20,
        STATE_CONFIRMED_MENU = 21,
        STATE_CANCEL_CONFIRMATION = 22,
        STATE_CANCEL_TRADE = 23,
        STATE_CANCEL_TRADE_PROMPT = 24,
        STATE_CLOSE_CANCEL_TRADE_PROMPT = 25,
        STATE_FINAL_CONFIRMATION = 26,
        STATE_FINAL_CONFIRMATION_PROMPT = 27,
        STATE_WAIT_FOR_FINAL_CONFIRMATION = 28,
        STATE_CLOSE_FINAL_CONFIRMATION_DIALOG = 29,
        STATE_OPEN_TRADE_STATUS = 30,
        STATE_TRADE_STATUS = 31,
        STATE_RESET_TRADE_SESSION = 32,
        STATE_CLOSED = 34,
    };

    TWindowSubTradeMain(TWindowMainMenu *parent, s32 client);
    virtual ~TWindowSubTradeMain();
    static const char *class_name;
    TWindowMessageYesNo *open_cancel_trade_prompt();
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

inline int TWindowSubTradeMain::get_warp_state() {
    return quest_warp_enabled;
}

#endif
