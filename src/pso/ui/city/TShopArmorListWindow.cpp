#define TOBJECT_OUT_OF_LINE_HELPERS
#include "types.h"
#include "pso/ui/window/TWindowCost.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/item/TItem.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/city/TShopArmorListWindow.h"
#include "pso/ui/city/TCheckRoomSequence.h"
#include "pso/network/TLobby.h"
#include "pso/item/shop/ShopArmorStock.h"
#include "pso/ui/city/TShopEquipmentSellWindow.h"
#include "pso/ui/city/TShopGetItemWindow.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerCommands.h"
#include "pso/system/SoundEffect.h"
#include "pso/ui/window/TWindowShop.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/item/shop/ShopStockCount.h"
#include "pso/item/item_create.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/item/shop/ShopSinglePurchase.h"
#include "pso/system/GameModeQueries.h"
#include "pso/item/ItemType.h"

#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off
extern "C" {
const char *shop_armor_list_window_class_name = "TShopArmorListWindow";
// This unit sees the local client id as const: its load is scheduled across the item copies.
extern const s32 local_client_id;
}

TShopArmorListWindow::TShopArmorListWindow(TObject *parent, TShopWindowBase *sequence, TObjPlayer *player)
    : TShopWindowBase(parent) {
    s32 count;
    this->m_name = shop_armor_list_window_class_name;
    this->player = player;
    this->sequence = sequence;
    this->item_list = NULL;
    this->choice_menu = 0;
    this->help_window = NULL;
    this->extra_window = NULL;
    this->cost_window = NULL;
    this->unused_40 = 0;
    this->state = SHOP_BUY_LIST_BUILD_LIST;
    this->last_cursor = 0;
    this->on_close = 0;
    this->can_equip = 0;
    calc_item_count((TObjPlayer *)this->player, &count);
    generate_shop_armor_stock_at_level(get_split_screen_slot(), count);
}

TShopArmorListWindow::~TShopArmorListWindow() {
    if (item_list != NULL) {
        item_list->close();
        item_list = NULL;
    }
    if (choice_menu != 0) {
        choice_menu->close();
        choice_menu = 0;
    }
    if (help_window != NULL) {
        help_window->close();
        help_window = NULL;
    }
    if (extra_window != NULL) {
        extra_window->close();
        extra_window = NULL;
    }
    if (cost_window != NULL) {
        cost_window->close();
        cost_window = NULL;
    }
}

void TShopArmorListWindow::update_state() {
    void (*callback)(TShopWindowBase *);
    switch (state) {
    case SHOP_BUY_LIST_BUILD_LIST:
        refresh_item_list();
        set_state(SHOP_BUY_LIST_SELECT);
        return;
    case SHOP_BUY_LIST_SELECT:
        handle_selection();
        return;
    case SHOP_BUY_LIST_BUY_MENU:
        handle_equip_offer();
        return;
    case SHOP_BUY_LIST_CLOSE:
    case SHOP_BUY_LIST_CLOSE_UNUSED:
        callback = on_close;
        if (callback != NULL) {
            callback(sequence);
        }
        queue_destruction();
        return;
    case SHOP_BUY_LIST_NOT_ENOUGH_MESETA:
        handle_select();
        return;
    case SHOP_BUY_LIST_INVENTORY_FULL:
        update();
        return;
    case SHOP_BUY_LIST_EQUIP_WARNING:
        advance_to_preparation_phase();
        return;
    case SHOP_BUY_LIST_OPEN_BUY_MENU:
        open_menu_window();
        return;
    case SHOP_BUY_LIST_EQUIP_NOW:
        handle_buy_confirm();
    default:
        return;
    }
}

#pragma push
#pragma opt_common_subs off

void TShopArmorListWindow::refresh_item_list() {
    TItemData tmp;
    u16 id;
    s32 base;
    s32 i;
    TItemData *r;
    s32 j;
    s32 k;
    u8 *e;
    TWindowCost *c;
    base = get_split_screen_slot();
    item_count = get_shop_stock_count(base);
    for (i = 0; i < item_count; i++) {
        get_shop_armor_stock_item(&tmp, i, base);
        stock[i].copy_from(&tmp);
    }
    r = stock;
    for (j = 0; j < item_count; j++, r++) {
        if (r->data2.price != -1) {
            r->data2.price = calc_price_of(r);
        }
    }
    if (item_list == NULL) {
        item_list = create_item_list_window(get_shop_text(SHOP_TEXT_GUARDS_SHOP), item_count, player->get_entity_id());
    } else {
        item_list->save_cursor_selection();
        item_list->reset_list();
    }
    if (item_list != NULL) {
        for (k = 0; k < item_count; k++) {
            e = (u8 *)this + k * sizeof(TItemData);
            if (*(s32 *)(e + offsetof(TShopArmorListWindow, stock[0].data2)) != -1) {
                item_list->add_ground_item((TItemData *)(e + offsetof(TShopArmorListWindow, stock)), k);
            }
        }
        item_list->calc_content_extent();
        item_list->clear_decided();
        item_list->clamp_selection_to_valid_entry();
    }
    if (help_window == NULL) {
        help_window = new TWindowHelpItem(get_window_layout_position(39), player->get_entity_id());
        if (help_window != NULL && get_active_view_count() > 2) {
            help_window->set_scale(0.75f, 0.75f);
        }
        help_window->set_displayed_item_colored(stock);
    }
    if (cost_window == NULL) {
        cost_window = create_cost_window(player->get_entity_id());
        if ((c = cost_window) != NULL && stock[0].data2.price > 0) {
            c->set_cost(stock[0].data2.price);
        }
    }
    display_shop_message(SHOP_TEXT_WHAT_TO_BUY, 1);
}

#pragma pop

s32 TShopArmorListWindow::check_purchase_eligibility() {
    s32 res;
    s32 i;
    TItemData *r;
    can_equip = 0;
    if (item_list == NULL) {
        return SHOP_PURCHASE_NOT_ENOUGH_MESETA;
    }
    i = item_list->get_cursor_value();
    if (stock[i].data2.price > player->get_actor_meseta()) {
        return SHOP_PURCHASE_NOT_ENOUGH_MESETA;
    }
    r = &stock[i];
    if (player->can_inventory_accept_item(r) == 0) {
        return SHOP_PURCHASE_INVENTORY_FULL;
    }
    if (check_equip_requirements(player, r, &res) == 0) {
        return (res & 1) ? (s32)SHOP_PURCHASE_CANNOT_EQUIP : (s32)SHOP_PURCHASE_SKILL_TOO_LOW;
    }
    if (stock[i].data1.data_u8[0] == ITEM_TYPE_ARMOR && stock[i].data1.data_u8[1] == ARMOR_GROUP_UNIT) {
        can_equip = 0;
    } else {
        can_equip = 1;
    }
    return SHOP_PURCHASE_OK;
}

void TShopArmorListWindow::handle_selection() {
    s32 i;
    if (item_list != NULL) {
        i = item_list->get_cursor_value();
        if (help_window != NULL && i != last_cursor) {
            help_window->set_displayed_item_colored(&stock[i]);
        }
        if (i != last_cursor) {
            update_selection(&stock[i]);
        }
        last_cursor = i;
    }
    if (is_cancel_pressed()) {
        state = SHOP_BUY_LIST_CLOSE;
        play_sound_effect(0x52D01, 0, 0, 0);
        return;
    }
    if (is_decide_pressed()) {
        play_sound_effect(0x52D01, 0, 0, 0);
        switch (check_purchase_eligibility()) {
        case SHOP_PURCHASE_NOT_ENOUGH_MESETA:
            display_shop_message(SHOP_TEXT_NOT_ENOUGH_MESETA, 1);
            set_state(SHOP_BUY_LIST_NOT_ENOUGH_MESETA);
            break;
        case SHOP_PURCHASE_INVENTORY_FULL:
            display_shop_message(SHOP_TEXT_INVENTORY_FULL, 1);
            set_state(SHOP_BUY_LIST_INVENTORY_FULL);
            break;
        case SHOP_PURCHASE_CANNOT_EQUIP:
            display_shop_message(SHOP_TEXT_CANNOT_EQUIP, 1);
            set_state(SHOP_BUY_LIST_EQUIP_WARNING);
            break;
        case SHOP_PURCHASE_SKILL_TOO_LOW:
            display_shop_message(SHOP_TEXT_SKILL_TOO_LOW, 1);
            set_state(SHOP_BUY_LIST_EQUIP_WARNING);
            break;
        case SHOP_PURCHASE_OK:
            set_state(SHOP_BUY_LIST_OPEN_BUY_MENU);
            break;
        }
    }
}

void TShopArmorListWindow::handle_select() {
    if (this->is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_shop_message(SHOP_TEXT_WHAT_TO_BUY, 1);
        item_list->clear_decided();
        set_state(SHOP_BUY_LIST_SELECT);
    }
}

void TShopArmorListWindow::update() {
    if (this->is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_shop_message(SHOP_TEXT_WHAT_TO_BUY, 1);
        item_list->clear_decided();
        set_state(SHOP_BUY_LIST_SELECT);
    }
}

void TShopArmorListWindow::advance_to_preparation_phase() {
    set_state(SHOP_BUY_LIST_OPEN_BUY_MENU);
}

void TShopArmorListWindow::open_menu_window() {
    f32 scale;
    s32 entity_id;

    if (this->choice_menu == NULL) {
        entity_id = this->player->get_entity_id();
        this->choice_menu = create_window_menu(get_window_layout_position(43), 2, entity_id);
        this->choice_menu->add_text_entry(get_shop_text(SHOP_TEXT_BUY), 6, 0);
        this->choice_menu->add_text_entry(get_shop_text(SHOP_TEXT_BUY_CANCEL), 6, 1);
        choice_menu->calc_window_size();
        this->choice_menu->align_menu_entry_positions();
        choice_menu->set_ready_flag();
        scale = get_scale();
        choice_menu->set_position_xy(get_scale(), scale);
    }
    set_state(SHOP_BUY_LIST_BUY_MENU);
}

void TShopArmorListWindow::handle_buy_confirm() {
    s32 base = get_split_screen_slot();
    s32 r;
    if (choice_menu != NULL && choice_menu->is_decided()) {
        r = choice_menu->get_selected_value();
        if (r == 0) {
            if (item_list != NULL) {
                s32 i = item_list->get_cursor_value();
                TItemData it = stock[i];
                TItem *item;
                TItem *e;
                it.id = advance_item_id_counter(local_client_id);
                try_buy_item(player, &it);
                item = find_item_by_id(it.id);
                if (item != NULL && (e = player->get_equipped_item(item->get_attach_slot())) != NULL) {
                    player->send_6x26_unequip_item(e->get_item_id());
                }
                send_6x25_equip_item(player, it.id, 0);
                update_selection(&stock[i]);
                if (is_single_purchase_shop_item((u8 *)&stock[i])) {
                    mark_shop_armor_sold_out(i, base);
                }
                item_list->save_cursor_selection();
            }
            choice_menu->close();
            choice_menu = NULL;
            set_state(SHOP_BUY_LIST_BUILD_LIST);
        }
        if (r == 1) {
            if (item_list != NULL) {
                s32 i = item_list->get_cursor_value();
                TItemData it = stock[i];
                it.id = advance_item_id_counter(local_client_id);
                try_buy_item(player, &it);
                update_selection(&stock[i]);
                if (is_single_purchase_shop_item((u8 *)&stock[i])) {
                    mark_shop_armor_sold_out(i, base);
                }
                item_list->save_cursor_selection();
            }
            choice_menu->close();
            choice_menu = NULL;
            set_state(SHOP_BUY_LIST_BUILD_LIST);
        }
    }
    if (choice_menu != NULL && choice_menu->is_cancelled()) {
        if (item_list != NULL) {
            s32 i = item_list->get_cursor_value();
            TItemData it = stock[i];
            it.id = advance_item_id_counter(local_client_id);
            try_buy_item(player, &it);
            update_selection(&stock[i]);
            if (is_single_purchase_shop_item((u8 *)&stock[i])) {
                mark_shop_armor_sold_out(i, base);
            }
            item_list->save_cursor_selection();
        }
        choice_menu->close();
        choice_menu = NULL;
        set_state(SHOP_BUY_LIST_BUILD_LIST);
    }
}

void TShopArmorListWindow::handle_equip_offer() {
    s32 i;
    s32 r;
    f32 sc;
    if (choice_menu != NULL && choice_menu->is_decided()) {
        r = choice_menu->get_selected_value();
        if (r == 0 && item_list != NULL) {
            if (can_equip != 0) {
                display_shop_message(SHOP_TEXT_EQUIP_NOW, 1);
                choice_menu->close();
                choice_menu = create_yes_no_window(get_window_layout_position(43), player->get_entity_id(), NULL, NULL);
                sc = get_scale();
                choice_menu->set_position_xy(get_scale(), sc);
                set_state(SHOP_BUY_LIST_EQUIP_NOW);
            } else {
                i = item_list->get_cursor_value();
                TItemData c = stock[i];
                c.id = advance_item_id_counter(local_client_id);
                try_buy_item(player, &c);
                update_selection(&stock[i]);
                if (is_single_purchase_shop_item((u8 *)&stock[i])) {
                    mark_shop_armor_sold_out(i, get_split_screen_slot());
                }
                item_list->save_cursor_selection();
                choice_menu->close();
                choice_menu = NULL;
                set_state(SHOP_BUY_LIST_BUILD_LIST);
            }
        }
        if (r == 1) {
            choice_menu->close();
            choice_menu = NULL;
            set_state(SHOP_BUY_LIST_BUILD_LIST);
        }
    }
    if (choice_menu != NULL && choice_menu->is_cancelled()) {
        choice_menu->close();
        choice_menu = NULL;
        set_state(SHOP_BUY_LIST_BUILD_LIST);
    }
}

void TShopArmorListWindow::update_selection(TItemData *item) {
    TWindowCost *cost = this->cost_window;
    if (cost != NULL) {
        s32 price = item->data2.price;
        if (price > 0) {
            cost->set_cost(price);
        }
    }
}

void TShopArmorListWindow::display_shop_message(s32 id, s32 flags) {
    TShopWindowBase *sequence = this->sequence;
    if (sequence != NULL) {
        sequence->display_shop_message(id, flags);
    }
}

void TShopArmorListWindow::display_message(const char *text, s32 flags) {
    TShopWindowBase *sequence = this->sequence;
    if (sequence != NULL) {
        sequence->display_message(text, flags);
    }
}
