#include "pso/ui/window/WindowMenuFactory.h"
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/city/TShopEquipmentSellWindow.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/city/TShopItemListWindow.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/MesetaWindowCreate.h"
#include "pso/ui/window/TWindowMeseta.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/city/TShopSequence.h"
#include "pso/ui/city/TShopItemTecSequence.h"
#include "pso/item/shop/ShopToolStock.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/ui/city/TCheckRoomSequence.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemData.h"
#include "pso/ui/city/TShopJudgmentItemWindow.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/item/shop/ShopToolStock.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "ArrayCount.h"

s32 TShopItemTecSequence::slot_table[4];
extern "C" {
extern const char *shop_item_tec_sequence_class_name;
s32 shop_tec_pending_message;
s32 shop_tec_pending_state;
TShopItemTecSequence *item_tec_sequence_instance;
}

const char *shop_item_tec_sequence_class_name = "TShopItemTecSequence";

void set_judgment_target_flag(TShopJudgmentItemWindow *window, TItemData *item) {
    TItem *found;
    if (is_split_screen_active() == 1 && (found = find_item_by_id(item->id)) != NULL && window->at_tekker != 0) {
        found->add_item_flags(ITEM_FLAG_AT_TEKKER);
    }
}

void TShopItemTecSequence::init_slot_table() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(TShopItemTecSequence::slot_table); i++) {
        TShopItemTecSequence::slot_table[i] = 0;
    }
}

void TShopItemTecSequence::release_slot_table() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(TShopItemTecSequence::slot_table); i++) {
        TShopItemTecSequence::slot_table[i] = 0;
    }
}

TShopItemTecSequence::TShopItemTecSequence(TObject *parent, TObjPlayer *player) : TShopSequence(parent) {
    m_name = shop_item_tec_sequence_class_name;
    state = 0;
    this->player = player;
    choice_menu = NULL;
    meseta_window = NULL;
    counter_camera = NULL;
    item_tec_sequence_instance = this;
    shop_tec_pending_message = 0;
    shop_tec_pending_state = 0;
    TShopItemTecSequence::slot_table[get_split_screen_slot()] = 1;
}

TShopItemTecSequence::~TShopItemTecSequence() {
    if (counter_camera != NULL) {
        ((TObject *)counter_camera)->queue_destruction();
        counter_camera = NULL;
    }
    if (meseta_window != NULL) {
        meseta_window->close();
        meseta_window = NULL;
    }
    close_message_window();
    if (choice_menu != NULL) {
        choice_menu->close();
        choice_menu = NULL;
    }
    item_tec_sequence_instance = NULL;
    TShopItemTecSequence::slot_table[get_split_screen_slot()] = 0;
}

void TShopItemTecSequence::update_state() {
    switch (state) {
    case 0:
        TShopSequence::restore_player_state();
        set_state(1);
        return;
    case 1:
        open_greeting();
        return;
    case 2:
        update_buy_sell_choice();
        return;
    case 3:
        open_item_list_window();
        return;
    case 4:
        open_sell_window();
        return;
    case 7:
        close_if_done();
        return;
    case 6:
        handle_select();
    default:
        return;
    }
}

void TShopItemTecSequence::open_greeting() {
    NJS_POINT2 pos;
    pos.x = 332.0f;
    pos.y = 80.0f;
    create_message_window(get_window_layout_position(44), &pos);
    display_shop_message(SHOP_TEXT_TOOLS_SHOP_WELCOME, 1);
    meseta_window = (TWindowBase *)create_meseta_window((u16)get_player_entity_id());
    set_state(2);
    counter_camera = set_service_counter_camera(this, 5);
}

void TShopItemTecSequence::update_buy_sell_choice() {
    s32 r;
    if (choice_menu == NULL) {
        s32 id = player->get_entity_id();
        choice_menu = create_window_menu(get_window_layout_position(43), 2, id);
        choice_menu->add_text_entry(get_shop_text(SHOP_TEXT_BUY), 6, 0);
        choice_menu->add_text_entry(get_shop_text(SHOP_TEXT_SELL), 6, 1);
        choice_menu->calc_window_size();
        choice_menu->align_menu_entry_positions();
        choice_menu->set_ready_flag();
        choice_menu->set_position_xy(get_scale(), get_scale());
    }
    if (choice_menu != NULL && choice_menu->is_decided()) {
        r = choice_menu->get_selected_value();
        if (r == 0) {
            display_shop_message(11, 1);
            set_state(3);
            choice_menu->close();
            choice_menu = NULL;
            return;
        }
        if (r == 1) {
            set_state(4);
            choice_menu->close();
            choice_menu = NULL;
            return;
        }
    }
    if (choice_menu != NULL && choice_menu->is_cancelled()) {
        display_shop_message(44, 1);
        set_state(7);
        choice_menu->close();
        choice_menu = NULL;
    }
}

void TShopItemTecSequence::open_item_list_window() {
    TShopItemListWindow *o = new TShopItemListWindow(tl_05, this, player);
    o->on_close = close;
    reset_controller_input_state();
    this->set_state(5);
}

void TShopItemTecSequence::open_sell_window() {
    TShopEquipmentSellWindow *o = new TShopEquipmentSellWindow(tl_05, this, player, SHOP_TEXT_TOOLS_SHOP);
    o->on_close = close;
    o->on_empty = select_and_advance;
    reset_controller_input_state();
    set_state(5);
}

void TShopItemTecSequence::close_if_done() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        close_if_single_screen();
        TShopSequence::close_window();
        queue_destruction();
    }
}

void TShopItemTecSequence::handle_select() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_shop_message(shop_tec_pending_message, 1);
        set_state(shop_tec_pending_state);
    }
}

void TShopItemTecSequence::close(TShopWindowBase *window) {
    if (window != NULL) {
        window->display_shop_message(26, 1);
        window->set_state(2);
    }
}

void TShopItemTecSequence::select_and_advance(TShopWindowBase *window) {
    if (window != NULL) {
        window->display_shop_message(27, 1);
        window->set_state(6);
        shop_tec_pending_message = 26;
        shop_tec_pending_state = 2;
    }
}

int get_shop_tool_stock_count(int slot) {
    return shop_tool_stock_counts[slot];
}
