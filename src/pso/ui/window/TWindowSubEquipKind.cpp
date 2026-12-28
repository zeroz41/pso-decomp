#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/ui/window/TWindowSubEquipKind.h"
#include "pso/ui/window/WindowTextDraw.h"
#include "pso/ui/window/HeadingEntry.h"
#include "pso/ui/window/WindowDrawContext.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/system/NinjaTypes.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowItem.h"
#include "pso/ui/window/TWindowItemIconLine.h"
#include "pso/item/TItem.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/TPlyItem.h"
#include "pso/ui/window/WindowScrollBar.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/system/task/TObject.h"
#include "pso/item/ItemType.h"
#include "pso/item/TItemInline.h"

const char *TWindowSubEquipKind::class_name = "TWindowSubEquipKind";

// Message ids of the trade status tab label, indexed by trade_state.
extern const s32 status_disp_tab_label_message_ids[4] = {
    TEXT_MENU_TRADE_STATUS_NOT_CONFIRMED,
    TEXT_MENU_TRADE_STATUS_CONFIRMED,
    TEXT_MENU_TRADE_STATUS_CONFIRMED_2,
    TEXT_MENU_TRADE_STATUS_CHANGE,
};

extern "C" {

static const u8 equip_kind_tab_label_colors[4] = { 1, 2, 2, 1 };
}

TWindowSubEquipKind::TWindowSubEquipKind(const NJS_POINT2 *position, s32 client)
    : TWindowMenuIconLine(position, 31, client) {
    m_name = class_name;
    create_menu_scroll_bar();
    trade_state = 4;
    state_timer = 0;
}

TWindowSubEquipKind::~TWindowSubEquipKind() {}

void TWindowSubEquipKind::run_task() {
    int count;

    TWindowMenuIconLine::run_task();
    count = state_timer;
    if (count != 0) {
        state_timer = count - 1;
    }
}

void TWindowSubEquipKind::render() {
    WindowDrawContext *context;

    context = get_draw_context();
    draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
    draw_selected_list_entry(context);
    if (trade_state != 4) {
        draw_tab_label(context);
    }
    if (status_display != NULL) {
        status_display->render(context);
    }
    if (scroll_bar != NULL) {
        draw_window_scrollbar(scroll_bar, context, scroll_offset);
    }
}

TWindowSubEquipKind *create_equip_kind_window(const NJS_POINT2 *position, const NJS_POINT2 *size, s32 client) {
    set_menu_icon_line_params(size, 31);
    return new TWindowSubEquipKind(position, client);
}

void TWindowMenuIconLine::populate_judgment_item_list() {
    s32 list[32];
    TItem *item;
    u32 i;
    u32 count;
    TObjPlayer *player = get_player_by_client_id(client_index);
    if (player != NULL) {
        count = player->inventory_objects->run_and_get_result(list);
        for (i = 0; i < count; i++) {
            item = find_item_by_id(list[i]);
            if (item != NULL) {
                add_list_entry(item, list[i]);
            }
        }
        if (entry_count <= 0) {
            add_list_entry(-1);
        }
        calc_content_extent();
    }
}

void TWindowMenuIconLine::add_equip_candidates_by_type(u16 item_type) {
    s32 ids[30];
    TItem *item;
    u32 n;
    u32 i;
    TObjPlayer *player = get_player_by_client_id(client_index);
    if (player != NULL) {
        n = player->inventory_objects->run_and_get_result(ids);
        for (i = 0; i < n; i++) {
            item = find_item_by_id(ids[i]);
            if ((item != NULL) && (item_type == item->get_item_type()) && (item->get_usable_action_flags(8, 0) != 0)) {
                add_list_entry(item, ids[i]);
            }
        }
        if (entry_count <= 0) {
            add_list_entry(-1);
        }
        calc_content_extent();
    }
}

void TWindowMenuIconLine::add_equip_candidates_by_group(u16 item_type, u16 group) {
    s32 ids[30];
    TItem *item;
    u32 n;
    u32 i;
    TObjPlayer *player = get_player_by_client_id(client_index);
    if (player != NULL) {
        n = player->inventory_objects->run_and_get_result(ids);
        for (i = 0; i < n; i++) {
            item = find_item_by_id(ids[i]);
            if (item != NULL && item_type == item->get_item_type() && group == item->get_item_group() &&
                item->get_usable_action_flags(8, 0) != 0) {
                add_list_entry(item, ids[i]);
            }
        }
        if (entry_count <= 0) {
            add_list_entry(-1);
        }
        calc_content_extent();
    }
}

void TWindowMenuIconLine::build_weapon_shortcut_list() {
    s32 ids[30];
    s16 reason;
    s32 weapon_id;
    u32 count;
    TItem *weapon;
    TObjPlayer *player;
    TItem *item;
    u32 i;

    player = get_player_by_client_id(client_index);
    if (player != NULL) {
        count = player->inventory_objects->run_and_get_result(ids);
        for (i = 0; i < count; i++) {
            item = find_item_by_id(ids[i]);
            if (item != NULL && item->get_item_type() == ITEM_TYPE_WEAPON &&
                item->check_equip_requirements(player, &reason) != 0 && !item->test_item_flags(ITEM_FLAG_EQUIPPED) &&
                item->get_usable_action_flags(8, 0) != 0) {
                add_list_entry(item, ids[i]);
            }
        }
        // The equipped weapon is listed after the inventory.
        weapon = TObjPlayer::get_slot_value(player->equipped_items.items, EQUIP_SLOT_WEAPON);
        if (weapon != NULL) {
            weapon_id = weapon->get_item_id();
            add_list_entry(weapon, weapon_id);
        }
        if (entry_count <= 0) {
            add_list_entry(-1);
        }
        calc_content_extent();
    }
}

void TWindowMenuIconLine::build_item_shortcut_list() {
    u32 ids[32];
    TObjPlayer *player = get_player_by_client_id(client_index);
    u32 count;
    TItem *item;
    u32 i;
    if (player != NULL) {
        count = player->inventory_objects->run_and_get_result(reinterpret_cast<s32 *>(ids));
        for (i = 0; i < count; i++) {
            item = find_item_by_id(ids[i]);
            if (item != NULL && item->get_usable_action_flags(2, 0) != 0 && item->get_usable_action_flags(1, 0) == 0) {
                add_list_entry(item, ids[i]);
            }
        }
        if (entry_count <= 0) {
            add_list_entry(-1);
        }
        calc_content_extent();
    }
}

void TWindowMenuIconLine::build_battle_stat_list() {
    u32 stat;

    stat = 0;
    do {
        add_battle_stat_entry(stat, get_battle_item_id(stat), 1);
        stat += 1;
    } while (stat < 5U);
    if (entry_count <= 0) {
        advance_status_disp_entry(-1);
    }
    disable_decide_sound();
    calc_content_extent();
}

void TWindowMenuIconLine::build_usable_item_list() {
    s32 list[32];
    TItem *item;
    u32 i;
    u32 count;
    TObjPlayer *player = get_player_by_client_id(client_index);
    if (player != NULL) {
        count = player->inventory_objects->run_and_get_result(list);
        for (i = 0; i < count; i++) {
            item = find_item_by_id(list[i]);
            if (item != NULL && item->get_usable_action_flags(4, 0) != 0) {
                add_list_entry(item, list[i]);
            }
        }
        if (entry_count <= 0) {
            add_list_entry(-1);
        }
        calc_content_extent();
    }
}

void TWindowMenuIconLine::fill_trade_item_list(TradeItemEntry *entries) {
    s32 sid;
    u32 i;
    s32 count;
    TradeItemEntry *p;
    TItem *item;
    if (entries != NULL) {
        p = entries;
        i = 0;
        do {
            count = p->count;
            u32 id = p->id;
            if (count > 0) {
                if (id == 0xFFFFFF01) {
                    add_meseta_entry(count, id);
                } else {
                    sid = id;
                    item = find_item_by_id(sid);
                    if (item != NULL) {
                        add_inventory_item(item, count, sid);
                    }
                }
            }
            i++;
            p++;
        } while (i < 31);
        if (entry_count <= 0) {
            add_list_entry(-1);
        }
        calc_content_extent();
    }
}

void TWindowMenuIconLine::refresh_judgment_item_list() {
    save_cursor_selection();
    reset_list();
    populate_judgment_item_list();
    clamp_selection_to_valid_entry();
}

void TWindowMenuIconLine::refresh_equip_list_by_type(u16 item_type) {
    save_cursor_selection();
    reset_list();
    add_equip_candidates_by_type(item_type);
    clamp_selection_to_valid_entry();
}

void TWindowMenuIconLine::refresh_equip_list_by_group(u16 item_type, u16 group) {
    save_cursor_selection();
    reset_list();
    add_equip_candidates_by_group(item_type, group);
    clamp_selection_to_valid_entry();
}

void TWindowMenuIconLine::refresh_weapon_shortcut_list() {
    save_cursor_selection();
    reset_list();
    build_weapon_shortcut_list();
    clamp_selection_to_valid_entry();
}

void TWindowMenuIconLine::refresh_item_shortcut_list() {
    save_cursor_selection();
    reset_list();
    build_item_shortcut_list();
    clamp_selection_to_valid_entry();
}

void TWindowMenuIconLine::refresh_battle_stat_list() {
    save_cursor_selection();
    reset_list();
    build_battle_stat_list();
    clamp_selection_to_valid_entry();
}

void TWindowMenuIconLine::refresh_usable_item_list() {
    save_cursor_selection();
    reset_list();
    build_usable_item_list();
    clamp_selection_to_valid_entry();
}

void TWindowMenuIconLine::refresh_trade_item_list(TradeItemEntry *entries) {
    save_cursor_selection();
    reset_list();
    fill_trade_item_list(entries);
    clamp_selection_to_valid_entry();
}

void disable_pack_item_rows(TWindowMenuIconLine *window, s32 item) {
    s32 i;
    TWindowItemIconLine *row;
    for (i = 0; i < window->entry_capacity; i++) {
        row = static_cast<TWindowItemIconLine *>(window->get_array_entry(i));
        if (row->is_flag_4_set() && item == row->get_item()) {
            row->category_style = 0xFFAAAAAA;
            row->style = 0xFF909090;
            row->suffix_style = 0xFF909090;
            row->flags |= 0x80;
        }
    }
}

void TWindowSubEquipKind::mark_unequippable_items() {
    u8 equip_buf[8];
    s16 i;
    u8 *item = (u8 *)get_player_by_client_id(client_index);
    TWindowItemIconLine *e;
    TItem *t;
    if (item != NULL) {
        for (i = 0; i < entry_capacity; i++) {
            e = static_cast<TWindowItemIconLine *>(get_array_entry(i));
            if (e != NULL && e->is_flag_4_set() && !e->is_flag80_set()) {
                if ((t = find_item_by_id(e->get_item())) != NULL &&
                    t->check_equip_requirements((TObjPlayer *)item, (s16 *)equip_buf) == 0) {
                    e->flags |= 0x80;
                }
            }
        }
    }
}

void TWindowSubEquipKind::draw_tab_label(WindowDrawContext *context) {
    NJS_POINT2 pos;
    const char *msg;
    s16 fl;
    u8 col;

    if (context->open_tick >= 0) {
        pos.x = context->x + get_heading_frame_width(status_display);
        pos.y = context->y - 13.0f;
        col = equip_kind_tab_label_colors[trade_state];
        fl = state_timer;
        if (fl != 0) {
            if (fl & 4) {
                col = 1;
            } else {
                col = 2;
            }
        }
        draw_window_tab(context, &pos.x, 0.0f, col);
        pos.x += 80.0f;
        pos.y += 4.0f;
        set_text_draw_params(context, 0, 0, -1.0f / (0.1794f + context->depth), 100000.0f);
        msg = TWindowSubStatusDisp::get_message_10(status_disp_tab_label_message_ids[trade_state]);
        pos.x = __fnmsubs(0.5f, (f32)calc_text_width(msg), pos.x);
        draw_window_text((f32 *)&pos, msg, 0xFF000000, 0, 100000.0f);
    }
}

void TWindowSubEquipKind::set_trade_state(s16 trade_state) {
    this->trade_state = trade_state;
    if (this->trade_state == 3) {
        state_timer = 60;
    }
}
