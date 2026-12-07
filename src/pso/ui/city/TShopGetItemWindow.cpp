#include "types.h"
#include "pso/item/shop/ShopWeaponStock.h"
#include "pso/item/shop/ShopArmorStock.h"
#include "pso/item/shop/ShopToolStock.h"
#include "pso/ui/font/TFontSmallTask.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/city/TShopGetItemWindow.h"
#include "pso/network/client_id.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/hud/TRaderMapCore.h"
#include "pso/item/TItemData.h"
#include "pso/item/shop/ShopItemSort.h"
#include "pso/ui/window/TWindowShop.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/CounterTextLookup.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/city/TShopSequence.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/ui/city/TCheckRoomSequence.h"
#include "pso/network/TLobby.h"
#include "pso/ui/city/TShopArmorListWindow.h"
#include "pso/ui/city/TShopEquipmentSellWindow.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowInputNumber.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/GameModeQueries.h"
#include "pso/ui/hud/SplitScreenQuery.h"
#include "pso/system/Difficulty.h"
#include "pso/player/SectionId.h"
#include "pso/item/ItemType.h"

s32 shop_section_id;
s32 shop_world_player_level;
s32 shop_difficulty_tier;
s32 lbl_805D6244;

void reset_shop_stock_and_params(void) {
    s32 section_id;

    clear_shop_weapon_flags();
    clear_shop_armor_flags();
    clear_shop_tool_flags();
    lbl_805D6244 = 0;
    section_id = leader_selection.get_section_id();
    shop_section_id = section_id;
    if (section_id < 0) {
        shop_section_id = 0;
    }
    if (shop_section_id > SECTION_ID_COUNT - 1) {
        shop_section_id = SECTION_ID_COUNT - 1;
    }
    shop_difficulty_tier = game_difficulty_selection;
    if (game_difficulty_selection < 0) {
        shop_difficulty_tier = DIFFICULTY_NORMAL;
    }
    if (shop_difficulty_tier > DIFFICULTY_ULTIMATE) {
        shop_difficulty_tier = DIFFICULTY_ULTIMATE;
    }
}

void clear_all_shop_stock(void) {
    clear_shop_weapon_flags();
    clear_shop_armor_flags();
    clear_shop_tool_flags();
    lbl_805D6244 = 0;
}

#pragma push
#pragma opt_dead_code off

void init_shop_world_context(void) {
    s32 section_id;
    TObjPlayer *player;
    player = get_player_by_client_id(local_client_id);
    if (player != NULL) {
        shop_world_player_level = player->get_actor_level_index();
        shop_world_player_level++;
    } else {
        shop_world_player_level = 1;
    }
    if (shop_world_player_level < 1) {
        shop_world_player_level = 1;
    }
    if (shop_world_player_level > 199) {
        shop_world_player_level = 199;
    }
    section_id = leader_selection.get_section_id();
    shop_section_id = section_id;
    if (section_id < 0) {
        shop_section_id = 0;
    }
    if (shop_section_id > SECTION_ID_COUNT - 1) {
        shop_section_id = SECTION_ID_COUNT - 1;
    }
    shop_difficulty_tier = game_difficulty_selection;
    if (game_difficulty_selection < 0) {
        shop_difficulty_tier = DIFFICULTY_NORMAL;
    }
    if (shop_difficulty_tier > DIFFICULTY_ULTIMATE) {
        shop_difficulty_tier = DIFFICULTY_ULTIMATE;
    }
    clear_shop_weapon_flags();
    clear_shop_armor_flags();
    clear_shop_tool_flags();
    lbl_805D6244 = 0;
}

#pragma pop

void calc_item_count(TObjPlayer *player, s32 *count) {
    s32 level;
    TObjPlayer *local_player;

    level = 1;
    if (is_split_screen_active() == 1) {
        level = player->get_actor_level_index() + 1;
    } else {
        local_player = get_player_by_client_id(local_client_id);
        if (local_player != NULL) {
            level = local_player->get_actor_level_index() + 1;
        }
    }
    if (level < 1) {
        level = 1;
    }
    if (level > 199) {
        level = 199;
    }
    *count = level;
}

s16 TWindowMenuIconLine::get_cursor_index() {
    return cursor;
}

extern const char *shop_get_item_window_class_name;

const char *shop_get_item_window_class_name = "TShopGetItemWindow";

TShopGetItemWindow::TShopGetItemWindow(TObject *parent, TShopWindowBase *owner, TObjPlayer *player)
    : TShopWindowBase(parent) {
    m_name = shop_get_item_window_class_name;
    state = SHOP_GET_ITEM_BUILD_LIST;
    this->player = player;
    withdraw_count = 1;
    unused_4C = 0;
    last_cursor = 0;
    on_close = 0;
    on_empty = 0;
    item_list = 0;
    confirm_menu = 0;
    number_input = 0;
    help_window = 0;
    sequence = owner;
    ((TItemData *)(&displayed_item_colored))->init();
}

TShopGetItemWindow::~TShopGetItemWindow() {
    if (item_list != NULL) {
        item_list->close();
        item_list = 0;
    }
    if (confirm_menu != NULL) {
        confirm_menu->close();
        confirm_menu = 0;
    }
    if (number_input != NULL) {
        number_input->close();
        number_input = 0;
    }
    if (help_window != NULL) {
        help_window->close();
        help_window = 0;
    }
}

void TShopGetItemWindow::update_state() {
    void (*empty_callback)(TShopWindowBase *);
    void (*callback)(TShopWindowBase *);
    switch (state) {
    case SHOP_GET_ITEM_BUILD_LIST:
        rebuild_item_list();
        return;
    case SHOP_GET_ITEM_SELECT:
        handle_withdraw_list_input();
        return;
    case SHOP_GET_ITEM_NUMBER_INPUT:
        update_input_number();
        return;
    case SHOP_GET_ITEM_CONFIRM:
        handle_withdraw_confirm();
        return;
    case SHOP_GET_ITEM_RETURN_TO_LIST:
        close();
        return;
    case SHOP_GET_ITEM_CLOSE_EMPTY:
        empty_callback = on_empty;
        if (empty_callback != NULL) {
            empty_callback(sequence);
        }
        queue_destruction();
        return;
    case SHOP_GET_ITEM_CLOSE:
        callback = on_close;
        if (callback != NULL) {
            callback(sequence);
        }
        queue_destruction();
    default:
        return;
    }
}

void TShopGetItemWindow::rebuild_item_list() {
    s32 x;
    s32 sel;
    s32 i;
    withdraw_count = 1;
    room_table_entry = TCheckRoomSequence::get_room_table_entry(x = get_split_screen_slot());
    if (room_table_entry == 0) {
        display_shop_message(SHOP_TEXT_CHECK_ROOM_NO_ITEMS_STORED, 1);
        set_state(SHOP_GET_ITEM_CLOSE_EMPTY);
        if (item_list != NULL) {
            item_list->reset_list();
        }
    } else {
        if (item_list == NULL) {
            TItemData item;
            s32 count;
            item_list = create_item_list_window(get_shop_text(SHOP_TEXT_CHECK_ROOM), 200, player->get_entity_id());
            item_list->set_capacity(200);
            for (i = 0; i < 200; i++) {
                if (copy_bank_item_with_stack_limit(i, &item, &count, x) != 0) {
                    if (count > 1) {
                        item_list->add_item_info_entry(&item, i, count);
                    } else {
                        item_list->add_item_info_entry(&item, i, 0);
                    }
                }
            }
            item_list->calc_content_extent();
            sel = item_list->get_cursor_index();
        } else {
            TItemData item;
            s32 count;
            s32 j;
            item_list->save_cursor_selection();
            item_list->reset_list();
            for (j = 0; j < 200; j++) {
                if (copy_bank_item_with_stack_limit(j, &item, &count, x) != 0) {
                    if (count > 1) {
                        item_list->add_item_info_entry(&item, j, count);
                    } else {
                        item_list->add_item_info_entry(&item, j, 0);
                    }
                }
            }
            item_list->clamp_selection_to_valid_entry();
            item_list->calc_content_extent();
            item_list->clear_decided();
            sel = item_list->get_cursor_index();
        }
        if (help_window == NULL) {
            if (TCheckRoomSequence::copy_item_record(sel, &displayed_item_colored, x) != 0) {
                help_window = new TWindowHelpItem(get_window_layout_position(39), player->get_entity_id());
                if (help_window != NULL && get_active_view_count() > 2) {
                    help_window->set_scale(0.75f, 0.75f);
                }
                help_window->set_displayed_item_colored(&displayed_item_colored);
                last_cursor = sel;
            }
        } else if (TCheckRoomSequence::copy_item_record(sel, &displayed_item_colored, x) != 0) {
            help_window->set_displayed_item_colored(&displayed_item_colored);
            last_cursor = sel;
        }
        set_state(SHOP_GET_ITEM_SELECT);
    }
}

void TShopGetItemWindow::handle_withdraw_list_input() {
    s32 sel;
    s32 x;
    s32 count;
    TItemData item;
    f32 scale;
    x = get_split_screen_slot();
    if (item_list != NULL) {
        sel = item_list->get_cursor_value();
        if (help_window != NULL && sel != last_cursor) {
            if (TCheckRoomSequence::copy_item_record(sel, &displayed_item_colored, x) != 0) {
                help_window->set_displayed_item_colored(&displayed_item_colored);
            }
            last_cursor = sel;
        }
    }
    if (is_cancel_pressed()) {
        set_state(SHOP_GET_ITEM_CLOSE);
        return;
    }
    if (is_decide_pressed()) {
        if (copy_bank_item_with_stack_limit(item_list->get_cursor_value(), &item, &count, x) != 0) {
            if (item.data1.data_u8[0] == ITEM_TYPE_TOOL && count > 1) {
                number_input =
                    new TWindowInputNumber(get_window_layout_position(43), 1, count, 1, get_player_entity_id());
                if (number_input != NULL && get_active_view_count() > 2) {
                    number_input->set_scale(0.75f, 0.75f);
                }
                set_state(SHOP_GET_ITEM_NUMBER_INPUT);
                return;
            }
            confirm_menu = create_yes_no_window(get_window_layout_position(43), player->get_entity_id(), NULL, NULL);
            confirm_menu->set_ready_flag();
            scale = get_scale();
            ((TWindowAddition *)confirm_menu)->set_position_xy(get_scale(), scale);
            set_state(SHOP_GET_ITEM_CONFIRM);
        }
    }
}

void TShopGetItemWindow::update_input_number() {
    TWindowInputNumber *w;
    w = number_input;
    if (w != NULL && w->is_confirmed()) {
        if (confirm_menu == NULL) {
            confirm_menu = create_yes_no_window(get_window_layout_position(43), player->get_entity_id(), NULL, NULL);
            confirm_menu->set_ready_flag();
            ((TWindowAddition *)confirm_menu)->set_position_xy(get_scale(), get_scale());
        }
        withdraw_count = number_input->get_value();
        number_input->close();
        number_input = NULL;
        set_state(SHOP_GET_ITEM_CONFIRM);
        return;
    }
    w = number_input;
    if (w != NULL && w->is_cancelled()) {
        number_input->close();
        number_input = NULL;
        set_state(SHOP_GET_ITEM_RETURN_TO_LIST);
    }
}

void TShopGetItemWindow::handle_withdraw_confirm() {
    TItemData record;
    s32 slot;
    s32 sel;
    s32 idx;
    TWindowMenu *menu;
    TWindowMenu *menu2;
    menu = confirm_menu;
    if (menu != NULL && menu->is_decided()) {
        slot = get_split_screen_slot();
        sel = confirm_menu->get_selected_value();
        if (sel == 0) {
            idx = item_list->get_cursor_value();
            if (TCheckRoomSequence::copy_item_record(idx, &record, (int)(slot & 0xFFFFFFFFFFFFFFFFu)) != 0) {
                record.id = -1;
                if (get_item_def(&record) != 0) {
                    record.set_stack_count(withdraw_count);
                }
                if (player->can_inventory_accept_item(&record) == 0) {
                    display_shop_message(SHOP_TEXT_CHECK_ROOM_INVENTORY_FULL, 1);
                    set_state(SHOP_GET_ITEM_CLOSE_EMPTY);
                } else {
                    player->request_inventory_item(&record);
                    TCheckRoomSequence::remove_bank_item_amount(idx, withdraw_count, slot);
                    TCheckRoomSequence::compact_items(slot);
                    copy_bank_to_card_window(slot);
                    set_state(SHOP_GET_ITEM_BUILD_LIST);
                }
            }
            confirm_menu->close();
            confirm_menu = NULL;
            return;
        }
        if (sel == 1) {
            confirm_menu->close();
            confirm_menu = NULL;
            set_state(SHOP_GET_ITEM_RETURN_TO_LIST);
            return;
        }
    }
    menu2 = confirm_menu;
    if (menu2 != NULL && menu2->is_cancelled()) {
        confirm_menu->close();
        confirm_menu = NULL;
        set_state(SHOP_GET_ITEM_RETURN_TO_LIST);
    }
}

void TShopGetItemWindow::close() {
    if (item_list != NULL) {
        item_list->clear_decided();
    }
    set_state(SHOP_GET_ITEM_SELECT);
}

void TShopGetItemWindow::display_shop_message(s32 id, s32 flags) {
    if (this->sequence != NULL) {
        this->sequence->display_shop_message(id, flags);
    }
}

void TShopGetItemWindow::display_message(const char *text, s32 flags) {
    if (this->sequence != NULL) {
        this->sequence->display_message(text, flags);
    }
}
