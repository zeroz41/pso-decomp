#define TOBJECT_OUT_OF_LINE_HELPERS
#pragma inline_depth(1)
#pragma auto_inline off
#pragma dont_inline off

#include "pso/system/SoundEffect.h"
#include "pso/ui/window/TWindowQuantity.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "types.h"
#include "pso/ui/window/TWindowCost.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/network/protocol/protocol_types.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/city/TShopSequence.h"
#include "pso/ui/city/TShopItemListWindow.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/network/TLobby.h"
#include "pso/ui/city/TShopArmorListWindow.h"
#include "pso/ui/city/TShopEquipmentSellWindow.h"
#include "pso/ui/city/TShopGetItemWindow.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowInputNumber.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/city/TCheckRoomSequence.h"
#include "pso/item/TItemData.h"
#include "pso/item/shop/ShopItemSort.h"
#include "pso/network/client_id.h"
#include "pso/item/TItemIdCounters.h"
#include "pso/item/shop/ShopSinglePurchase.h"
#include "pso/item/shop/ShopToolStock.h"
#include "pso/system/task/TObject.h"
#include "pso/player/TPlyItem.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/city/TShopItemTecSequence.h"
#include "pso/ui/window/TWindowShop.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/system/GameModeQueries.h"
#include "pso/item/item_create.h"
#include "pso/player/SectionId.h"

// These offsets retain the original addressing for the two indexed price loads.
static const size_t shop_items_offset = offsetof(TShopItemListWindow, shop_items);
static const size_t shop_price_offset = shop_items_offset + offsetof(TItemData, data2);

// Favoured grind type per section ID (-1: none), indexed by the player's section ID in
// roll_shop_weapon_grind and is_section_favored_weapon.
s32 section_id_favored_grind_table[SECTION_ID_COUNT] = { 9, 7, 2, 4, 8, 10, -1, 3, -1, 5 };

const char *shop_item_list_window_class_name = "TShopItemListWindow";

TShopItemListWindow::TShopItemListWindow(TObject *parent, TShopWindowBase *sequence, TObjPlayer *player)
    : TShopWindowBase(parent) {
    s32 count;
    this->m_name = shop_item_list_window_class_name;
    this->player = player;
    this->sequence = sequence;
    this->item_list = 0;
    this->confirm_menu = 0;
    this->quantity_input = 0;
    this->help_window = 0;
    this->status_window = 0;
    this->cost_window = 0;
    this->unused_44 = 0;
    this->purchase_count = 0;
    this->state = SHOP_ITEM_LIST_BUILD_LIST;
    this->on_close = 0;
    this->purchase_step = SHOP_ITEM_LIST_PURCHASE_CHOOSE_AMOUNT;
    this->last_cursor = 0;
    calc_item_count((TObjPlayer *)this->player, &count);
    generate_shop_tool_stock_at_level(get_split_screen_slot(), count);
}

TShopItemListWindow::~TShopItemListWindow() {
    if (item_list != NULL) {
        item_list->close();
        item_list = NULL;
    }
    if (confirm_menu != NULL) {
        confirm_menu->close();
        confirm_menu = NULL;
    }
    if (quantity_input != NULL) {
        quantity_input->close();
        quantity_input = NULL;
    }
    if (help_window != NULL) {
        help_window->close();
        help_window = NULL;
    }
    if (status_window != NULL) {
        status_window->close();
        status_window = NULL;
    }
    if (cost_window != NULL) {
        cost_window->close();
        cost_window = NULL;
    }
}

void TShopItemListWindow::update_state() {
    switch (state) {
    case SHOP_ITEM_LIST_BUILD_LIST:
        build_item_list();
        set_state(SHOP_ITEM_LIST_SELECT);
        return;
    case SHOP_ITEM_LIST_SELECT:
        handle_tool_list_select();
        return;
    case SHOP_ITEM_LIST_AMOUNT_CONFIRM:
        handle_amount_confirm();
        return;
    case SHOP_ITEM_LIST_CLOSE:
    case SHOP_ITEM_LIST_CLOSE_UNUSED:
        if (on_close != NULL) {
            on_close(sequence);
        }
        queue_destruction();
        return;
    case SHOP_ITEM_LIST_NOT_ENOUGH_MESETA:
        update();
        return;
    case SHOP_ITEM_LIST_INVENTORY_FULL:
        handle_confirm();
        return;
    case SHOP_ITEM_LIST_PREPARE_PURCHASE:
        prepare_tool_purchase();
    default:
        return;
    }
}

#pragma push
#pragma opt_common_subs off

void TShopItemListWindow::build_item_list() {
    TItemData tmp;
    s32 i;
    TItemData *r;
    s32 j;
    u8 *entry;
    s32 n;
    TWindowCost *c;
    item_count = get_shop_tool_stock_count(get_split_screen_slot());
    for (i = 0; i < item_count; i++) {
        get_shop_tool_stock_item(&tmp, i, get_split_screen_slot());
        shop_items[i].copy_from(&tmp);
    }
    r = shop_items;
    for (j = 0; j < item_count; j++, r++) {
        if ((s32)r->data2.data_u32 != -1) {
            r->data2.data_u32 = calc_price_of(r);
        }
    }
    if (item_list == NULL) {
        item_list = create_item_list_window(get_shop_text(SHOP_TEXT_TOOLS_SHOP), item_count, player->get_entity_id());
    } else {
        item_list->reset_list();
    }
    if (item_list != NULL) {
        for (i = 0; i < item_count; i++) {
            entry = (u8 *)this + i * sizeof(TItemData);
            if (*(s32 *)(entry + shop_price_offset) != -1) {
                item_list->add_ground_item((TItemData *)(entry + shop_items_offset), i);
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
        help_window->set_displayed_item_colored(shop_items);
    }
    if (status_window == NULL) {
        status_window = create_window_quantity((u16)get_player_entity_id());
        n = player->inventory_objects->count_items_by_id(&shop_items[0]);
        status_window->set_quantity(n);
    }
    if (cost_window == NULL) {
        cost_window = create_cost_window(player->get_entity_id());
        if ((c = cost_window) != NULL && (s32)shop_items[0].data2.data_u32 > 0) {
            c->set_cost((s32)shop_items[0].data2.data_u32);
        }
    }
}

#pragma pop

shop_tool_purchase_check_id TShopItemListWindow::check_purchase_eligibility() {
    s32 sel;
    s32 meseta;
    if (item_list == NULL) {
        return SHOP_TOOL_PURCHASE_NOT_ENOUGH_MESETA;
    }
    sel = item_list->get_cursor_value();
    meseta = player->get_actor_meseta();
    if ((s32)shop_items[sel].data2.data_u32 > meseta) {
        return SHOP_TOOL_PURCHASE_NOT_ENOUGH_MESETA;
    }
    if (player->can_inventory_accept_item(&shop_items[sel]) == 0) {
        return SHOP_TOOL_PURCHASE_INVENTORY_FULL;
    }
    return SHOP_TOOL_PURCHASE_OK;
}

void TShopItemListWindow::handle_tool_list_select() {
    s32 i;
    s32 n;
    u8 *entry;
    if (item_list != NULL) {
        i = item_list->get_cursor_value();
        if (help_window != NULL && i != last_cursor) {
            help_window->set_displayed_item_colored(&shop_items[i]);
        }
        if (status_window != NULL && i != last_cursor) {
            n = player->inventory_objects->count_items_by_id(&shop_items[i]);
            status_window->set_quantity(n);
        }
        if (cost_window != NULL && i != last_cursor &&
            (entry = (u8 *)this + i * sizeof(TItemData), *(s32 *)(entry + shop_price_offset) > 0)) {
            cost_window->set_cost(*(s32 *)(entry + shop_price_offset));
        }
        last_cursor = i;
    }
    if (is_cancel_pressed()) {
        state = SHOP_ITEM_LIST_CLOSE;
        play_sound_effect(0x52D01, 0, 0, 0);
        return;
    }
    if (is_decide_pressed()) {
        play_sound_effect(0x52D01, 0, 0, 0);
        switch (check_purchase_eligibility()) {
        case SHOP_TOOL_PURCHASE_NOT_ENOUGH_MESETA:
            display_shop_message(SHOP_TEXT_NOT_ENOUGH_MESETA, 1);
            set_state(SHOP_ITEM_LIST_NOT_ENOUGH_MESETA);
            break;
        case SHOP_TOOL_PURCHASE_INVENTORY_FULL:
            display_shop_message(SHOP_TEXT_INVENTORY_FULL, 1);
            set_state(SHOP_ITEM_LIST_INVENTORY_FULL);
            break;
        case 2:
            break;
        case SHOP_TOOL_PURCHASE_OK:
            set_state(SHOP_ITEM_LIST_PREPARE_PURCHASE);
            break;
        }
    }
}

void TShopItemListWindow::update() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_shop_message(SHOP_TEXT_WHAT_TO_BUY, 1);
        this->item_list->clear_decided();
        set_state(SHOP_ITEM_LIST_SELECT);
    }
}

void TShopItemListWindow::handle_confirm() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_shop_message(SHOP_TEXT_WHAT_TO_BUY, 1);
        this->item_list->clear_decided();
        set_state(SHOP_ITEM_LIST_SELECT);
    }
}

void TShopItemListWindow::prepare_tool_purchase() {
    s32 sel;
    s32 room;
    s32 count;

    if (item_list != NULL) {
        sel = item_list->get_cursor_value();
        room = player->can_inventory_accept_item(&shop_items[sel]);
        count = player->get_actor_meseta() / (s32)shop_items[sel].data2.data_u32;
        if (count > room) {
            count = room;
        }
        if (count > 1) {
            quantity_input =
                new TWindowInputNumber(get_window_layout_position(43), 1, count, 1, get_player_entity_id());
            if (quantity_input != NULL && get_active_view_count() > 2) {
                quantity_input->set_scale(0.75f, 0.75f);
            }
            purchase_step = SHOP_ITEM_LIST_PURCHASE_CHOOSE_AMOUNT;
            set_state(SHOP_ITEM_LIST_AMOUNT_CONFIRM);
            return;
        }
        confirm_menu = create_window_menu(get_window_layout_position(43), 2, player->get_entity_id());
        confirm_menu->add_text_entry(get_shop_text(SHOP_TEXT_BUY), 6, 0);
        confirm_menu->add_text_entry(get_shop_text(SHOP_TEXT_BUY_CANCEL), 6, 1);
        confirm_menu->calc_window_size();
        confirm_menu->align_menu_entry_positions();
        confirm_menu->set_ready_flag();
        f32 scale = get_scale();
        confirm_menu->set_position_xy(get_scale(), scale);
        purchase_count = 1;
        purchase_step = SHOP_ITEM_LIST_PURCHASE_CONFIRM;
        set_state(SHOP_ITEM_LIST_AMOUNT_CONFIRM);
    }
}

void TShopItemListWindow::handle_amount_confirm() {
    s32 r;
    s32 sel;
    s32 n;

    switch (purchase_step) {
    case SHOP_ITEM_LIST_PURCHASE_CHOOSE_AMOUNT:
        if (quantity_input != NULL && quantity_input->is_confirmed()) {
            if (confirm_menu == NULL) {
                confirm_menu = create_window_menu(get_window_layout_position(43), 2, player->get_entity_id());
                confirm_menu->add_text_entry(get_shop_text(SHOP_TEXT_BUY), 6, 0);
                confirm_menu->add_text_entry(get_shop_text(SHOP_TEXT_BUY_CANCEL), 6, 1);
                confirm_menu->calc_window_size();
                confirm_menu->align_menu_entry_positions();
                confirm_menu->set_ready_flag();
                f32 scale = get_scale();
                confirm_menu->set_position_xy(get_scale(), scale);
            }
            purchase_count = quantity_input->get_value();
            quantity_input->close();
            quantity_input = NULL;
            purchase_step = SHOP_ITEM_LIST_PURCHASE_CONFIRM;
        }
        if (quantity_input != NULL && quantity_input->is_cancelled()) {
            quantity_input->close();
            quantity_input = NULL;
            if (item_list != NULL) {
                item_list->clear_decided();
            }
            set_state(SHOP_ITEM_LIST_SELECT);
        }
        break;
    case SHOP_ITEM_LIST_PURCHASE_CONFIRM:
        if (confirm_menu != NULL && confirm_menu->is_decided()) {
            r = confirm_menu->get_selected_value();
            if (r == 0) {
                if (item_list != NULL) {
                    sel = item_list->get_cursor_value();
                    TItemData item = shop_items[sel];
                    item.id = advance_item_id_counter(local_client_id);
                    if (get_item_def(&item) != 0) {
                        item.set_stack_count(purchase_count);
                    }
                    try_buy_item(player, &item);
                    if (status_window != NULL) {
                        n = player->inventory_objects->count_items_by_id(&shop_items[sel]);
                        status_window->set_quantity(n);
                    }
                    if (is_single_purchase_shop_item((u8 *)&shop_items[sel])) {
                        mark_shop_tool_sold_out(sel, get_split_screen_slot());
                    }
                    item_list->save_cursor_selection();
                }
                confirm_menu->close();
                confirm_menu = NULL;
                set_state(SHOP_ITEM_LIST_BUILD_LIST);
            }
            if (r == 1) {
                confirm_menu->close();
                confirm_menu = NULL;
                if (item_list != NULL) {
                    item_list->clear_decided();
                }
                set_state(SHOP_ITEM_LIST_SELECT);
            }
        }
        if (confirm_menu != NULL && confirm_menu->is_cancelled()) {
            confirm_menu->close();
            confirm_menu = NULL;
            if (item_list != NULL) {
                item_list->clear_decided();
            }
            set_state(SHOP_ITEM_LIST_SELECT);
        }
        break;
    }
}

void TShopItemListWindow::display_shop_message(s32 id, s32 flags) {
    TShopWindowBase *sequence = this->sequence;
    if (sequence != NULL) {
        sequence->display_shop_message(id, flags);
    }
}

void TShopItemListWindow::display_message(const char *text, s32 flags) {
    TShopWindowBase *sequence = this->sequence;
    if (sequence != NULL) {
        sequence->display_message(text, flags);
    }
}
