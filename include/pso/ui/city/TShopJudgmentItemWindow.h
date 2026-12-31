#ifndef PSO_UI_CITY_TSHOPJUDGMENTITEMWINDOW_H
#define PSO_UI_CITY_TSHOPJUDGMENTITEMWINDOW_H

#include "types.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/item/TItemData.h"

struct TItem;
class TWindowMenuIconLine;
class TWindowShop;
struct TWindowMenu;
struct TWindowHelpItem;
struct TWindowLoadItemTexture;

// One row of the judgment list: an unidentified inventory item and its index in the list.
struct TShopJudgmentItemEntry {
    void set(TItem *item, s32 index);
    TItem *item;
    s32 index;
};

// TShopJudgmentItemWindow::state, named after what update_state runs for each one and the
// message shown on entry.
enum judgment_item_window_state_id {
    JUDGMENT_ITEM_WINDOW_BUILD_ITEM_LIST = 0,
    JUDGMENT_ITEM_WINDOW_SELECT_ITEM = 1,
    JUDGMENT_ITEM_WINDOW_FEE_CONFIRM = 2,
    JUDGMENT_ITEM_WINDOW_EXAMINING = 3, // waits for the timer, then shows the result
    JUDGMENT_ITEM_WINDOW_ACCEPT_RESULT_CHOICE = 4,
    JUDGMENT_ITEM_WINDOW_PAID_ANYWAY_ACK = 5,
    JUDGMENT_ITEM_WINDOW_PAY_ANYWAY_CHOICE = 6,
    JUDGMENT_ITEM_WINDOW_EQUIP_NOW_CHOICE = 7,
    JUDGMENT_ITEM_WINDOW_CALLBACK_16C_UNUSED = 8, // calls m_16c and closes
    JUDGMENT_ITEM_WINDOW_CANCELLED = 10,          // on_cancel
    JUDGMENT_ITEM_WINDOW_CLOSED = 11,             // on_close
};

// The tekker's item list: picks an unidentified item, charges 100 meseta and swaps it for the
// identified one.
struct TShopJudgmentItemWindow : public TShopWindowBase {
    TShopJudgmentItemWindow(TObject *parent, TShopWindowBase *sequence, TObjPlayer *player);
    virtual ~TShopJudgmentItemWindow();
    virtual void update_state();
    virtual void send_message(s32 id, s32 flags);
    virtual void display_message(const char *text, s32 flags);
    TItemData judged_item;   // the selected item after the appraisal
    TItemData selected_item; // the selected item as it was
    TItem *result_item;      // shown in the result list
    TShopJudgmentItemEntry entries[30];
    u32 unused_144;
    s32 item_count;
    s32 timer; // frames left before the result can be dismissed
    u32 unused_150;
    TWindowMenuIconLine *item_list;
    TWindowMenu *yes_no_menu;
    TWindowHelpItem *help_window;
    TWindowLoadItemTexture *texture_window;
    TShopWindowBase *sequence; // the TJudgmentSequence that opened it; messages go to it
    s32 at_tekker;
    void (*m_16c)(TShopWindowBase *sequence);
    void (*on_cancel)(TShopWindowBase *sequence); // the player backed out of the list
    void (*on_close)(TShopWindowBase *sequence);  // nothing to judge, no meseta, or done
    void invoke_on_close_and_destroy();
    void invoke_callback_16C_and_destroy();
    void invoke_on_cancel_and_destroy();
    void update();
    void handle_equip_prompt();
    void create_result_windows();
    void handle_input();
    void build_item_list();
    void close();
    void handle_pay_confirm();
    void update_judge_confirm();
    void handle_judge_confirm();
    void set_judgment_target_flag(TItemData *item);
};

LAYOUT_ASSERT(TShopJudgmentItemWindow_size, sizeof(TShopJudgmentItemWindow) == 0x178);

int get_shop_value();

inline void TShopJudgmentItemEntry::set(TItem *item, s32 index) {
    this->index = index;
    this->item = item;
}

#endif
