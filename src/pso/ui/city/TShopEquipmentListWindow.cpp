#define TOBJECT_OUT_OF_LINE_HELPERS
#include "pso/item/TItemData.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowBase.h"
#include "types.h"
#include "pso/ui/window/TWindowCost.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/item/TItem.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/city/TShopEquipmentListWindow.h"
#include "pso/ui/city/TCheckRoomSequence.h"
#include "pso/network/TLobby.h"
#include "pso/ui/city/TShopArmorListWindow.h"
#include "pso/ui/city/TShopEquipmentSellWindow.h"
#include "pso/ui/city/TShopGetItemWindow.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/object/base/TObjBase.h"
#include "pso/item/shop/ShopWeaponStock.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/player/PlayerCommands.h"
#include "pso/item/item_create.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/item/shop/ShopSinglePurchase.h"
#include "pso/ui/window/TWindowShop.h"
#include "pso/system/SoundEffect.h"
#include "pso/system/GameModeQueries.h"

#pragma inline_depth(1)

#pragma auto_inline off

#pragma dont_inline off

const char *shop_equipment_list_window_class_name = "TShopEquipmentListWindow";

extern "C" {
extern const s32 local_client_id;
}

int get_shop_weapon_stock_count(int slot) {
    return shop_weapon_stock_counts[slot];
}

TShopEquipmentListWindow::TShopEquipmentListWindow(TObject *parent, TShopWindowBase *sequence, TObjPlayer *player)
    : TShopWindowBase(parent) {
    s32 count;
    this->m_name = shop_equipment_list_window_class_name;
    this->player = player;
    this->sequence = sequence;
    this->confirm_menu = NULL;
    this->item_list = NULL;
    this->help_window = NULL;
    this->unused_window = NULL;
    this->cost_window = NULL;
    this->unused_40 = 0;
    this->last_cursor = 0;
    this->can_equip = 0;
    this->state = SHOP_BUY_LIST_BUILD_LIST;
    this->on_close = NULL;
    calc_item_count(this->player, &count);
    generate_shop_weapon_stock_at_level(get_split_screen_slot(), count);
}

TShopEquipmentListWindow::~TShopEquipmentListWindow() {
    if (item_list != NULL) {
        item_list->close();
        item_list = NULL;
    }
    if (confirm_menu != NULL) {
        confirm_menu->close();
        confirm_menu = NULL;
    }
    if (help_window != NULL) {
        help_window->close();
        help_window = NULL;
    }
    if (unused_window != NULL) {
        unused_window->close();
        unused_window = NULL;
    }
    if (cost_window != NULL) {
        cost_window->close();
        cost_window = NULL;
    }
}

void TShopEquipmentListWindow::update_state() {
    void (*callback)(TShopWindowBase *);
    switch (this->state) {
    case SHOP_BUY_LIST_BUILD_LIST:
        create_buy_list_windows();
        set_state(SHOP_BUY_LIST_SELECT);
        return;
    case SHOP_BUY_LIST_SELECT:
        handle_selection();
        return;
    case SHOP_BUY_LIST_BUY_MENU:
        handle_equip_offer();
        return;
    case SHOP_BUY_LIST_NOT_ENOUGH_MESETA:
        handle_select();
        return;
    case SHOP_BUY_LIST_INVENTORY_FULL:
        handle_confirm();
        return;
    case SHOP_BUY_LIST_EQUIP_WARNING:
        get_list_item8();
        return;
    case SHOP_BUY_LIST_OPEN_BUY_MENU:
        open_menu_window();
        return;
    case SHOP_BUY_LIST_EQUIP_NOW:
        handle_buy_confirm();
        return;
    case SHOP_BUY_LIST_CLOSE:
    case SHOP_BUY_LIST_CLOSE_UNUSED:
        callback = this->on_close;
        if (callback != NULL) {
            callback(this->sequence);
        }
        queue_destruction();
    default:
        return;
    }
}

#pragma push
#pragma opt_common_subs off

void TShopEquipmentListWindow::create_buy_list_windows() {
    TItemData tmp;
    s32 i;
    TItemData *r;
    s32 j;
    s32 k;
    u8 *e;
    TWindowCost *c;
    this->item_count = get_shop_weapon_stock_count(get_split_screen_slot());
    for (i = 0; i < this->item_count; i++) {
        get_shop_weapon_stock_item(&tmp, i, get_split_screen_slot());
        this->stock[i].copy_from(&tmp);
    }
    r = this->stock;
    for (j = 0; j < this->item_count; j++, r++) {
        if (r->data2.price != -1) {
            r->data2.price = calc_price_of(r);
        }
    }
    if (this->item_list == NULL) {
        this->item_list = create_item_list_window(get_shop_text(SHOP_TEXT_ARMS_SHOP), this->item_count,
                                                  this->player->get_entity_id());
    } else {
        this->item_list->save_cursor_selection();
        this->item_list->reset_list();
    }
    if (this->item_list != NULL) {
        for (k = 0; k < this->item_count; k++) {
            e = (u8 *)this + k * sizeof(TItemData);
            if (*(s32 *)(e + offsetof(TShopEquipmentListWindow, stock[0].data2)) != -1) {
                this->item_list->add_ground_item((TItemData *)(e + offsetof(TShopEquipmentListWindow, stock)), k);
            }
        }
        this->item_list->calc_content_extent();
        this->item_list->clear_decided();
        this->item_list->clamp_selection_to_valid_entry();
    }
    if (this->help_window == NULL) {
        this->help_window = new TWindowHelpItem(get_window_layout_position(39), this->player->get_entity_id());
        if (this->help_window != NULL && get_active_view_count() > 2) {
            this->help_window->set_scale(0.75f, 0.75f);
        }
        this->help_window->set_displayed_item_colored(this->stock);
    }
    if (this->cost_window == NULL) {
        this->cost_window = create_cost_window(this->player->get_entity_id());
        if ((c = this->cost_window) != NULL && this->stock[0].data2.price > 0) {
            c->set_cost(this->stock[0].data2.price);
        }
    }
    display_shop_message(SHOP_TEXT_WHAT_TO_BUY, 1);
}

#pragma pop

s32 TShopEquipmentListWindow::check_purchase_eligibility() {
    u32 res;
    s32 i;
    TItemData *r;
    this->can_equip = 0;
    if (this->item_list == NULL) {
        return SHOP_PURCHASE_NOT_ENOUGH_MESETA;
    }
    i = this->item_list->get_cursor_value();
    if (this->stock[i].data2.price > this->player->get_actor_meseta()) {
        return SHOP_PURCHASE_NOT_ENOUGH_MESETA;
    }
    r = &this->stock[i];
    if (this->player->can_inventory_accept_item(r) == 0) {
        return SHOP_PURCHASE_INVENTORY_FULL;
    }
    if (check_equip_requirements(this->player, r, (s32 *)&res) == 0) {
        return (res & 1) ? (s32)SHOP_PURCHASE_CANNOT_EQUIP : (s32)SHOP_PURCHASE_SKILL_TOO_LOW;
    }
    this->can_equip = 1;
    return SHOP_PURCHASE_OK;
}

void TShopEquipmentListWindow::handle_selection() {
    s32 i;
    if (this->item_list != NULL) {
        i = this->item_list->get_cursor_value();
        if (this->help_window != NULL && i != this->last_cursor) {
            this->help_window->set_displayed_item_colored(&this->stock[i]);
        }
        if (i != this->last_cursor) {
            update_list(&this->stock[i]);
        }
        this->last_cursor = i;
    }
    if (is_cancel_pressed()) {
        set_state(SHOP_BUY_LIST_CLOSE);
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

void TShopEquipmentListWindow::handle_select() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_shop_message(SHOP_TEXT_WHAT_TO_BUY, 1);
        this->item_list->clear_decided();
        this->TShopWindowBase::set_state(SHOP_BUY_LIST_SELECT);
    }
}

void TShopEquipmentListWindow::handle_confirm() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_shop_message(SHOP_TEXT_WHAT_TO_BUY, 1);
        this->item_list->clear_decided();
        this->TShopWindowBase::set_state(SHOP_BUY_LIST_SELECT);
    }
}

void TShopEquipmentListWindow::get_list_item8() {
    set_state(SHOP_BUY_LIST_OPEN_BUY_MENU);
}

void TShopEquipmentListWindow::open_menu_window() {
    f32 scale;
    s32 entity_id;

    if (this->confirm_menu == NULL) {
        entity_id = this->player->get_entity_id();
        this->confirm_menu = create_window_menu(get_window_layout_position(43), 2, entity_id);
        this->confirm_menu->add_text_entry(get_shop_text(SHOP_TEXT_BUY), 6, 0);
        this->confirm_menu->add_text_entry(get_shop_text(SHOP_TEXT_BUY_CANCEL), 6, 1);
        confirm_menu->calc_window_size();
        this->confirm_menu->align_menu_entry_positions();
        confirm_menu->set_ready_flag();
        scale = get_scale();
        confirm_menu->set_position_xy(get_scale(), scale);
    }
    set_state(SHOP_BUY_LIST_BUY_MENU);
}

void TShopEquipmentListWindow::handle_buy_confirm() {
    s32 r;
    if (confirm_menu != NULL && confirm_menu->is_decided()) {
        r = confirm_menu->get_selected_value();
        if (r == 0) {
            if (item_list != NULL) {
                s32 i = item_list->get_cursor_value();
                TItemData it = stock[i];
                TItem *item;
                TItem *equipped;
                it.id = advance_item_id_counter(local_client_id);
                it.set_stack_count(1);
                try_buy_item(player, &it);
                item = find_item_by_id(it.id);
                if (item != NULL && (equipped = player->get_equipped_item(item->get_attach_slot())) != NULL) {
                    player->send_6x26_unequip_item(equipped->get_item_id());
                }
                send_6x25_equip_item(reinterpret_cast<TObjPlayer *>(player), it.id, 0);
                update_list(&stock[i]);
                if (is_single_purchase_shop_item((u8 *)&stock[i])) {
                    mark_shop_weapon_sold_out(i, get_split_screen_slot());
                }
                item_list->save_cursor_selection();
            }
            confirm_menu->close();
            confirm_menu = NULL;
            set_state(SHOP_BUY_LIST_BUILD_LIST);
        }
        if (r == 1) {
            if (item_list != NULL) {
                s32 i = item_list->get_cursor_value();
                TItemData it = stock[i];
                it.id = advance_item_id_counter(local_client_id);
                it.set_stack_count(1);
                try_buy_item(player, &it);
                update_list(&stock[i]);
                if (is_single_purchase_shop_item((u8 *)&stock[i])) {
                    mark_shop_weapon_sold_out(i, get_split_screen_slot());
                }
                item_list->save_cursor_selection();
            }
            confirm_menu->close();
            confirm_menu = NULL;
            set_state(SHOP_BUY_LIST_BUILD_LIST);
        }
    }
    if (confirm_menu != NULL && confirm_menu->is_cancelled()) {
        if (item_list != NULL) {
            s32 i = item_list->get_cursor_value();
            TItemData it = stock[i];
            it.id = advance_item_id_counter(local_client_id);
            it.set_stack_count(1);
            try_buy_item(player, &it);
            update_list(&stock[i]);
            if (is_single_purchase_shop_item((u8 *)&stock[i])) {
                mark_shop_weapon_sold_out(i, get_split_screen_slot());
            }
            item_list->save_cursor_selection();
        }
        confirm_menu->close();
        confirm_menu = NULL;
        set_state(SHOP_BUY_LIST_BUILD_LIST);
    }
}

void TShopEquipmentListWindow::handle_equip_offer() {
    s32 r;
    s32 i;
    f32 sc;
    if (confirm_menu != NULL && confirm_menu->is_decided()) {
        r = confirm_menu->get_selected_value();
        if (r == 0 && item_list != NULL) {
            if (can_equip != 0) {
                display_shop_message(SHOP_TEXT_EQUIP_NOW, 1);
                confirm_menu->close();
                confirm_menu =
                    create_yes_no_window(get_window_layout_position(43), player->get_entity_id(), NULL, NULL);
                sc = get_scale();
                confirm_menu->set_position_xy(get_scale(), sc);
                set_state(SHOP_BUY_LIST_EQUIP_NOW);
            } else {
                i = item_list->get_cursor_value();
                TItemData c = stock[i];
                c.id = advance_item_id_counter(local_client_id);
                c.set_stack_count(1);
                try_buy_item(player, &c);
                update_list(&stock[i]);
                if (is_single_purchase_shop_item((u8 *)&stock[i])) {
                    mark_shop_weapon_sold_out(i, get_split_screen_slot());
                }
                confirm_menu->close();
                confirm_menu = NULL;
                set_state(SHOP_BUY_LIST_BUILD_LIST);
            }
        }
        if (r == 1) {
            confirm_menu->close();
            confirm_menu = NULL;
            set_state(SHOP_BUY_LIST_BUILD_LIST);
        }
    }
    if (confirm_menu != NULL && confirm_menu->is_cancelled()) {
        confirm_menu->close();
        confirm_menu = NULL;
        set_state(SHOP_BUY_LIST_BUILD_LIST);
    }
}

void TShopEquipmentListWindow::update_list(TItemData *item) {
    TWindowCost *cost = this->cost_window;
    if (cost != NULL) {
        s32 price = item->data2.price;
        if (price > 0) {
            cost->set_cost(price);
        }
    }
}

void TShopEquipmentListWindow::display_shop_message(s32 id, s32 flags) {
    TShopWindowBase *sequence = this->sequence;
    if (sequence != NULL) {
        sequence->display_shop_message(id, flags);
    }
}

void TShopEquipmentListWindow::display_message(const char *text, s32 flags) {
    TShopWindowBase *sequence = this->sequence;
    if (sequence != NULL) {
        sequence->display_message(text, flags);
    }
}
