#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowSubEquipList.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/HeadingEntry.h"
#include "pso/ui/window/TWindowItemIconLine.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemData.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
#include "pso/player/PlayerClassFlags.h"

const char *TWindowSubEquipList::class_name = "TWindowSubEquipList";

TWindowSubEquipList::TWindowSubEquipList(const NJS_POINT2 *position, s32 client)
    : TWindowMenuIconLine(position, 8, client) {
    m_name = class_name;
    ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_EQUIPMENT_LIST_TITLE));
}

TWindowSubEquipList::~TWindowSubEquipList() {}

void TWindowSubEquipList::run_task() {
    TWindowMenuIconLine::run_task();
}

void TWindowSubEquipList::render() {
    WindowDrawContext *draw_context = get_draw_context();
    draw_window_frame(draw_context);
    draw_visible_window_entries(this, &entry_list, draw_context);
    draw_selected_list_entry(draw_context);
    if (this->status_display != NULL) {
        this->status_display->render(draw_context);
    }
}

TWindowSubEquipList *create_equip_list_window(const NJS_POINT2 *parent, const NJS_POINT2 *position, s32 client) {
    set_menu_icon_line_params(position, 8);
    return new TWindowSubEquipList(parent, client);
}

// The equip menu's list: weapon, armor and the units in its slots, shield,
// mag.
void TWindowMenuIconLine::build_equipment_list() {
    TItemData data;
    TItem *item;
    s32 i;
    s32 slots;
    u8 weapon_icon;
    TObjPlayer *player;

    player = get_player_by_client_id(client_index);
    if (player != NULL) {
        weapon_icon = get_class_weapon_icon_index(player);
        item = TObjPlayer::get_slot_value(player->equipped_items.items, EQUIP_SLOT_WEAPON);
        add_status_line(weapon_icon, item, EQUIP_SLOT_WEAPON);
        item = TObjPlayer::get_slot_value(player->equipped_items.items, EQUIP_SLOT_ARMOR);
        add_status_line(11, item, EQUIP_SLOT_ARMOR);
        if (item != NULL) {
            item->copy_to_item_data(&data);
            slots = (s8)data.data1.data_u8[5];
            for (i = 0; i < slots; i++) {
                item = TObjPlayer::get_slot_value(player->equipped_items.items, i + EQUIP_SLOT_UNIT_1);
                add_status_line(4, item, i + EQUIP_SLOT_UNIT_1);
            }
        }
        item = TObjPlayer::get_slot_value(player->equipped_items.items, EQUIP_SLOT_SHIELD);
        add_status_line(10, item, EQUIP_SLOT_SHIELD);
        item = TObjPlayer::get_slot_value(player->equipped_items.items, EQUIP_SLOT_MAG);
        add_status_line(3, item, EQUIP_SLOT_MAG);
    }
}

void TWindowMenuIconLine::add_status_line(u8 category_icon, TItem *item, s32 slot) {
    TWindowItemIconLine *row = static_cast<TWindowItemIconLine *>(get_array_entry(entry_count));
    if (item == NULL) {
        row->init_status_entry(category_icon, 0, slot);
        row->x += 18.0f;
        row->category_style = 0xFFAAAAAA;
    } else {
        row->init_item_row(item, slot);
    }
    if (category_icon == 4) {
        row->x += 18.0f;
    }
    entry_count++;
}

u8 TWindowMenuIconLine::get_class_weapon_icon_index(TObjPlayer *player) {
    disp_data_part2 *appearance = &player->appearance;
    if (appearance == NULL)
        return ITEM_LIST_ICON_NONE;
    if (appearance->class_flags & CLASS_FLAG_HUNTER)
        return 0;
    if (appearance->class_flags & CLASS_FLAG_RANGER)
        return 1;
    return 2;
}

void TWindowMenuIconLine::refresh_equipment_list() {
    save_cursor_selection();
    reset_list();
    build_equipment_list();
    clamp_selection_to_valid_entry();
}
