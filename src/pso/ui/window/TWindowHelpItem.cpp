#include "pso/system/TLanguage.h"
#include "pso/player/PlayerStats.h"
#include "pso/weapon/TItemWeapon.h"
#include "types.h"
#include <stddef.h>
#include "pso/item/MagStats.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemData.h"
#include "pso/item/armor/TItemProArmor.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/PlayerRequirementStats.h"
#include "pso/player/PlayerSlots.h"
#include "pso/player/PlayerStats.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/vector.h"
#include "pso/ui/font/TFontSmallHelp.h"
#include "pso/ui/Language.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/window/PageIndicator.h"
#include "pso/ui/window/ListPageIndicator.h"
#include "pso/ui/window/TWindowActionPalette.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowDD.h"
#include "pso/ui/window/TWindowDuelResult.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/TWindowItemParamItem.h"
#include "pso/ui/window/TWindowItemRare.h"
#include "pso/ui/window/TWindowItemNumber.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "pso/ui/window/TWindowItemString.h"
#include "pso/ui/window/TWindowItemBarDouble.h"
#include "pso/ui/window/TWindowInputNumber.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubMag.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/window/TWindowItemTexture.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/keyboard/KeyBoardMenu.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/item/item_create.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/enemy/dimedian/TObjEneDimedian.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/ItemType.h"
#include "fused.h"
#include "pso/system/TextGroup.h"
#include "pso/player/PlayerClassFlags.h"

const char *TWindowHelpItem::class_name = "TWindowHelpItem";

HelpItemLayout TWindowHelpItem::item_layout_entries = {
    12,
    1,
    { { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 0.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 20.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 40.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 60.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 80.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 100.0f } } },
    { LAYOUT_RECORD_SPRITE_PART,
      { 0.0f, 123.0f },
      { 127.0f, 20.0f },
      0.0f,
      132.0f,
      0.5f,
      0xFFFFFFFF,
      &localized_alphabet_list,
      1,
      4 },
    { LAYOUT_RECORD_TEXT, { 103.0f, 124.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 151.0f, 124.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 151.0f, 124.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 208.0f, 124.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 208.0f, 124.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
};
HelpItemLinesLayout help_item_lines_layout = {
    5,
    1,
    { { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 0.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 20.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 40.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 60.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 80.0f } } },
};
HelpItemResistanceLayout TWindowHelpItem::resistance_layout_entries = {
    7,
    1,
    { { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 0.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 20.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 40.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 60.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 80.0f } } },
    { LAYOUT_RECORD_TEXT, { 55.0f, 123.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_NUMBER, { 211.0f, 123.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
};
HelpItemStatsLayout help_item_stats_layout = {
    16,
    1,
    { { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 0.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 20.0f } },
      { LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW, { 0.0f, 40.0f } } },
    {
        { { LAYOUT_RECORD_TEXT, { 0.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, "DEF" },
          { LAYOUT_RECORD_NUMBER, { 86.0f, 60.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
          { { LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK, { 98.0f, 65.0f }, 0.5f, 0xFF0034FF, 0x18, 100.0f, 100.0f, 0.0f },
            0xFF00CA9E,
            0xFFFF2924 } },
        { { LAYOUT_RECORD_TEXT, { 0.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, "POW" },
          { LAYOUT_RECORD_NUMBER, { 86.0f, 80.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
          { { LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK, { 98.0f, 85.0f }, 0.5f, 0xFFE1000D, 0x18, 100.0f, 100.0f, 0.0f },
            0xFF00CA9E,
            0xFFFF2924 } },
        { { LAYOUT_RECORD_TEXT, { 0.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, "DEX" },
          { LAYOUT_RECORD_NUMBER, { 86.0f, 100.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
          { { LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK, { 98.0f, 105.0f }, 0.5f, 0xFFFFE000, 0x18, 100.0f, 100.0f, 0.0f },
            0xFF00CA9E,
            0xFFFF2924 } },
        { { LAYOUT_RECORD_TEXT, { 0.0f, 120.0f }, 0.5f, 0xFFFFFFFF, 0, "MIND" },
          { LAYOUT_RECORD_NUMBER, { 86.0f, 120.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
          { { LAYOUT_RECORD_STATUS_GAUGE_FEEDBACK, { 98.0f, 125.0f }, 0.5f, 0xFF00FF14, 0x18, 100.0f, 100.0f, 0.0f },
            0xFF00CA9E,
            0xFFFF2924 } },
    },
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFF00, 0, "Level Up!" },
};
HelpItemSpritesLayout help_item_sprites_layout = {
    4,
    1,
    {
        { LAYOUT_RECORD_SPRITE_PART,
          { 35.0f, 18.0f },
          { 150.0f, 107.0f },
          0.0f,
          0.0f,
          0.6f,
          0xFFFFFFFF,
          &hud_texlist,
          2,
          4 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 85.0f, 50.0f },
          { 50.0f, 43.0f },
          150.0f,
          86.0f,
          0.7f,
          0xFFFFFFFF,
          &hud_texlist,
          4,
          4 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 129.0f, 24.0f },
          { 50.0f, 43.0f },
          150.0f,
          86.0f,
          0.7f,
          0xFFFFFFFF,
          &hud_texlist,
          4,
          4 },
        { LAYOUT_RECORD_SPRITE_PART,
          { 41.0f, 76.0f },
          { 50.0f, 43.0f },
          150.0f,
          86.0f,
          0.7f,
          0xFFFFFFFF,
          &hud_texlist,
          4,
          4 },
    },
};
HelpItemTextLayout window_help_item_layout_entries = {
    2,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_HELP_ITEM_RARITY_STAR_ROW, { 0.0f, 128.0f } },
};
HelpItemTechDiskLayout help_item_tech_disk_window_layout_table = {
    7,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
    { LAYOUT_RECORD_SPRITE_PART,
      { 0.0f, 123.0f },
      { 127.0f, 20.0f },
      0.0f,
      132.0f,
      0.5f,
      0xFFFFFFFF,
      &localized_alphabet_list,
      1,
      4 },
    { LAYOUT_RECORD_TEXT, { 103.0f, 124.0f }, 0.5f, 0xFFFFFFFF, 0, ":" },
    { LAYOUT_RECORD_NUMBER, { 151.0f, 124.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 151.0f, 124.0f }, 0.5f, 0xFFFFFFFF, 0, "(" },
    { LAYOUT_RECORD_NUMBER, { 208.0f, 124.0f }, 0.5f, 0xFFFFFFFF, 0, 0 },
    { LAYOUT_RECORD_TEXT, { 208.0f, 124.0f }, 0.5f, 0xFFFFFFFF, 0, ")" },
};
HelpItemDescriptionLayout TWindowHelpItem::description_text_layout = {
    1,
    1,
    { LAYOUT_RECORD_TEXT, { 0.0f, 0.0f }, 0.5f, 0xFFFFFFFF, 0, NULL },
};
WindowDescriptor window_help_item_layout = {
    { 228.0f, 184.0f },
    38900.0f,
    NULL,
    3,
};

TWindowHelpItem::TWindowHelpItem(const NJS_POINT2 *pos, s32 idx)
    : TWindowBase(&window_help_item_layout, (s16)idx, pos) {
    this->m_name = class_name;
    target_position = *pos;
    this->save_position();
    this->help_flags = 0;
    page_indicator = new PageIndicator(0, 3, client_index);
    active_item = NULL;
    this->secondary_item = 0;
    this->primary_item = 0;
    this->active_id = -1;
    this->secondary_id = -1;
    this->primary_id = -1;
    this->m_callback = NULL;
    this->scale_x = 1.0f;
    this->scale_y = 1.0f;
    this->dispatch_item_help();
    call_if_split_screen(this, this->client_index);
}

TWindowHelpItem::~TWindowHelpItem() {
    delete_if_allocated(this->page_indicator, 1);
}

void TWindowHelpItem::run_task() {
    if (!(this->window_flags & 2)) {
        this->open_tick = 0x01000000;
    }
    if ((this->help_flags & 1) && this->is_open_and_unblocked() && !(this->window_flags & 4)) {
        if (!(this->help_flags & 4)) {
            if (this->page_indicator->handle_flip_input() != 0) {
                this->dispatch_item_help();
            }
        } else {
            this->page_indicator->decay_arrow_offset();
        }
        this->invoke_callback_pmf();
    }
    update_window();
    this->update_fade();
    this->update_window_entry_list(&this->entry_list);
    if (!(this->help_flags & 8)) {
        toggle_help_window_on_button(this, this->client_index);
    }
}

void TWindowHelpItem::render() {
    WindowDrawContext *context;
    u8 flags;

    context = this->setup_window_draw_context(&scale_x);
    this->draw_window_frame(context);
    draw_visible_window_entries(this, &entry_list, context);
    flags = this->help_flags;
    if ((flags & 1) && (flags & 2)) {
        page_indicator->draw(context);
    }
}

void TWindowHelpItem::update_cursor_selection() {
    this->help_flags |= 1;
    if (this->primary_id != -1) {
        active_item = primary_item;
        this->active_id = this->primary_id;
        return;
    }
    if (this->secondary_id != -1) {
        active_item = secondary_item;
        this->active_id = this->secondary_id;
        return;
    }
    this->help_flags &= ~1;
    active_item = NULL;
    this->active_id = -1;
}

void TWindowHelpItem::clear_help_item() {
    entry_list.destroy_all_items();
    help_flags &= ~1;
    active_item = NULL;
    secondary_item = 0;
    primary_item = 0;
    active_id = -1;
    secondary_id = -1;
    primary_id = -1;
    m_callback = NULL;
}

void TWindowHelpItem::update_help_item(s8 page) {
    if (page_indicator->turn_to(page) != 0) {
        this->dispatch_item_help();
    }
}

void TWindowHelpItem::set_items_and_refresh(TItemData *item, s32 id) {
    this->secondary_id = id;
    this->secondary_item = item;
    update_cursor_selection();
    dispatch_item_help();
}

void TWindowHelpItem::set_displayed_item_data(TItemData *item, s32 id) {
    this->primary_id = id;
    this->primary_item = item;
    update_cursor_selection();
    dispatch_item_help();
}

void TWindowHelpItem::set_displayed_item_colored(TItemData *item) {
    s32 id = -0x100;
    if (item == NULL) {
        id = -1;
    }
    set_displayed_item_data(item, id);
}

void TWindowHelpItem::show_item_by_id(s32 id) {
    TItem *item;
    if (id == -1) {
        set_items_and_refresh(NULL, -1);
        return;
    }
    item = find_item_by_id(id);
    if (item == NULL) {
        set_items_and_refresh(NULL, id);
        return;
    }
    item->copy_to_item_data(&item_copy);
    set_items_and_refresh(&item_copy, id);
}

void TWindowHelpItem::set_displayed_item_by_id(s32 id) {
    TItem *item;
    if (id == -1) {
        set_displayed_item_data(NULL, -1);
        return;
    }
    item = find_item_by_id(id);
    if (item == NULL) {
        set_displayed_item_data(NULL, id);
        return;
    }
    item->copy_to_item_data(&displayed_item);
    set_displayed_item_data(&displayed_item, id);
}

void TWindowHelpItem::dispatch_item_help() {
    static void (TWindowHelpItem::*weapon_pages[3])() = {
        &TWindowHelpItem::show_weapon_requirements,
        &TWindowHelpItem::show_weapon_attributes,
        &TWindowHelpItem::show_item_description,
    };
    static void (TWindowHelpItem::*frame_pages[3])() = {
        &TWindowHelpItem::show_armor_requirements,
        &TWindowHelpItem::show_armor_resistances,
        &TWindowHelpItem::show_item_description,
    };
    static void (TWindowHelpItem::*barrier_pages[3])() = {
        &TWindowHelpItem::show_armor_requirements,
        &TWindowHelpItem::show_shield_resistances,
        &TWindowHelpItem::show_item_description,
    };
    static void (TWindowHelpItem::*mag_pages[3])() = {
        &TWindowHelpItem::show_mag_stats,
        &TWindowHelpItem::show_mag_growth,
        &TWindowHelpItem::show_mag_photon_blasts,
    };
    s8 page;
    u8 sub;

    entry_list.destroy_all_items();
    if (active_id == -1) {
        help_flags &= ~7;
        m_callback = NULL;
        return;
    }
    page = page_indicator->get_type();
    help_flags |= 2;
    unlock_page_flip();
    if (active_item == NULL) {
        if (primary_id == -0xFF) {
            help_flags &= ~2;
            lock_page_flip();
            init_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MESETA_DESCRIPTION));
        } else {
            help_flags &= ~2;
            lock_page_flip();
            init_text(get_localized_text_entry(TEXT_GROUP_BATTLE_MODE,
                                               (primary_id & 0xF) + TEXT_BATTLE_MODE_FIRE_TRAP_DESCRIPTION));
        }
    } else if (active_item->is_wrapped()) {
        help_flags &= ~2;
        lock_page_flip();
        update_displayed_item();
    } else {
        sub = active_item->data1.data_s8[1];
        switch (active_item->data1.data_u8[0]) {
        case ITEM_TYPE_WEAPON:
            (this->*weapon_pages[page])();
            break;
        case ITEM_TYPE_ARMOR:
            if (sub == ARMOR_GROUP_UNIT) {
                help_flags &= ~2;
                lock_page_flip();
                show_item_description();
            } else if (sub == ARMOR_GROUP_SHIELD) {
                (this->*barrier_pages[page])();
            } else {
                (this->*frame_pages[page])();
            }
            break;
        case ITEM_TYPE_MAG:
            (this->*mag_pages[page])();
            break;
        case ITEM_TYPE_TOOL:
            help_flags &= ~2;
            lock_page_flip();
            if (sub == 2) {
                update_tech_disk_details();
            } else {
                update_displayed_item();
            }
            break;
        default:
            help_flags &= ~3;
            m_callback = NULL;
            break;
        }
    }
    invoke_callback_pmf();
}

void TWindowHelpItem::invoke_callback_pmf() {
    if (m_callback) {
        (this->*m_callback)();
    }
}

void TWindowHelpItem::show_weapon_requirements() {
    TObjPlayer *pl;
    WeaponParams *pmt;
    s32 flags;
    TWindowItemTexture *a;
    TWindowItemString *b;
    TWindowItemNumber *c;
    TWindowItemString *d;
    TWindowItemNumber *e;
    TWindowItemString *f;

    pl = get_player_by_client_id(client_index);
    if (pl != NULL) {
        init_help_texts();
        m_callback = &TWindowHelpItem::update_requirements;
        a = static_cast<TWindowItemTexture *>(get_array_entry(6));
        b = static_cast<TWindowItemString *>(get_array_entry(7));
        c = static_cast<TWindowItemNumber *>(get_array_entry(8));
        d = static_cast<TWindowItemString *>(get_array_entry(9));
        e = static_cast<TWindowItemNumber *>(get_array_entry(10));
        f = static_cast<TWindowItemString *>(get_array_entry(11));
        pmt = (WeaponParams *)lookup_item_pmt_record(active_item->data1.data_u8);
        if (check_equip_requirements(pl, active_item, &flags) == 0 && (flags & 1)) {
            a->set_sprite_uv_from_pixels(0.0f, 132.0f);
            b->hide();
            c->hide();
            d->hide();
            e->hide();
            f->hide();
            return;
        }
        if (pmt->atp_required != 0) {
            a->set_sprite_uv_from_pixels(0.0f, 172.0f);
            b->reveal_all();
            d->reveal_all();
            f->reveal_all();
            c->value = pmt->atp_required;
            return;
        }
        if (pmt->mst_required != 0) {
            a->set_sprite_uv_from_pixels(0.0f, 192.0f);
            b->reveal_all();
            d->reveal_all();
            f->reveal_all();
            c->value = pmt->mst_required;
            return;
        }
        if (pmt->ata_required != 0) {
            a->set_sprite_uv_from_pixels(0.0f, 212.0f);
            b->reveal_all();
            d->reveal_all();
            f->reveal_all();
            c->value = pmt->ata_required;
            return;
        }
        a->hide();
        b->hide();
        c->hide();
        d->hide();
        e->hide();
        f->hide();
    }
}

void TWindowHelpItem::show_armor_requirements() {
    TObjPlayer *pl;
    ArmorPmtEntry *item;
    s32 flags;
    TWindowItemTexture *a;
    TWindowItemString *b;
    TWindowItemNumber *c;
    TWindowItemString *d;
    TWindowItemNumber *e;
    TWindowItemString *f;

    pl = get_player_by_client_id(client_index);
    if (pl != NULL) {
        init_help_texts();
        m_callback = &TWindowHelpItem::update_level_requirement;
        a = static_cast<TWindowItemTexture *>(get_array_entry(6));
        b = static_cast<TWindowItemString *>(get_array_entry(7));
        c = static_cast<TWindowItemNumber *>(get_array_entry(8));
        d = static_cast<TWindowItemString *>(get_array_entry(9));
        e = static_cast<TWindowItemNumber *>(get_array_entry(10));
        f = static_cast<TWindowItemString *>(get_array_entry(11));
        item = (ArmorPmtEntry *)lookup_item_pmt_record(active_item->data1.data_u8);
        if (check_equip_requirements(pl, active_item, &flags) == 0 && (flags & 1)) {
            a->set_sprite_uv_from_pixels(0.0f, 132.0f);
            b->hide();
            c->hide();
            d->hide();
            e->hide();
            f->hide();
            return;
        }
        if (item->required_level != 0) {
            a->set_sprite_uv_from_pixels(0.0f, 232.0f);
            b->reveal_all();
            d->reveal_all();
            f->reveal_all();
            c->value = item->required_level + 1;
            return;
        }
        a->hide();
        b->hide();
        c->hide();
        d->hide();
        e->hide();
        f->hide();
    }
}

void TWindowHelpItem::show_mag_stats() {
    TWindowItemTexture *a;
    TWindowItemString *b;
    TWindowItemNumber *c;
    TWindowItemString *d;
    TWindowItemNumber *e;
    TWindowItemString *f;
    init_help_texts();
    m_callback = &TWindowHelpItem::update_stat_comparison;
    a = static_cast<TWindowItemTexture *>(get_array_entry(6));
    b = static_cast<TWindowItemString *>(get_array_entry(7));
    c = static_cast<TWindowItemNumber *>(get_array_entry(8));
    d = static_cast<TWindowItemString *>(get_array_entry(9));
    e = static_cast<TWindowItemNumber *>(get_array_entry(10));
    f = static_cast<TWindowItemString *>(get_array_entry(11));
    a->hide();
    b->hide();
    c->hide();
    d->hide();
    e->hide();
    f->hide();
}

void TWindowHelpItem::init_help_texts() {
    TWindowItemParamItem *atp_row;
    TWindowItemParamItem *dfp_row;
    TWindowItemParamItem *mst_row;
    TWindowItemParamItem *ata_row;
    TWindowItemParamItem *evp_row;
    TWindowItemParamItem *lck_row;

    init_window_layout_entries(&entry_list, &TWindowHelpItem::item_layout_entries, this->client_index);
    atp_row = static_cast<TWindowItemParamItem *>(this->get_array_entry(0));
    dfp_row = static_cast<TWindowItemParamItem *>(this->get_array_entry(1));
    mst_row = static_cast<TWindowItemParamItem *>(this->get_array_entry(2));
    ata_row = static_cast<TWindowItemParamItem *>(this->get_array_entry(3));
    evp_row = static_cast<TWindowItemParamItem *>(this->get_array_entry(4));
    lck_row = static_cast<TWindowItemParamItem *>(this->get_array_entry(5));
    atp_row->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ATP));
    dfp_row->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_DFP));
    mst_row->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MST));
    ata_row->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ATA));
    evp_row->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_EVP));
    lck_row->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_LCK));
}

void TWindowHelpItem::update_requirements() {
    s32 flags;
    PlayerRequirementStats st;
    TObjPlayer *pl;
    TWindowItemNumber *entry;
    WeaponParams *pmt;
    st.clear_fields();
    pl = get_player_by_client_id(client_index);
    if (pl == NULL) {
        return;
    }
    update_stat_comparison();
    entry = static_cast<TWindowItemNumber *>(get_array_entry(10));
    pmt = (WeaponParams *)lookup_item_pmt_record(active_item->data1.data_u8);
    if (check_equip_requirements(pl, active_item, &flags) == 0 && (flags & 1)) {
        return;
    }
    if (pmt->atp_required != 0) {
        if (pl->build_player_equipment_requirement_stats(&st) != 0) {
            entry->value = st.atp;
        }
    } else if (pmt->mst_required != 0) {
        if (pl->build_player_equipment_requirement_stats(&st) != 0) {
            entry->value = st.mst;
        }
    } else if (pmt->ata_required != 0) {
        if (pl->build_player_equipment_requirement_stats(&st) != 0) {
            entry->value = st.ata;
        }
    }
}

void TWindowHelpItem::update_level_requirement() {
    s32 requirement;
    TWindowItemNumber *level_value;
    ArmorPmtEntry *item_pmt_record;
    TObjPlayer *player = get_player_by_client_id(client_index);
    if (player != NULL) {
        if (player->get_stats() != NULL) {
            update_stat_comparison();
            level_value = static_cast<TWindowItemNumber *>(get_array_entry(10));
            item_pmt_record = (ArmorPmtEntry *)lookup_item_pmt_record(active_item->data1.data_u8);
            if (check_equip_requirements(player, active_item, &requirement) != 0 || !(requirement & 1)) {
                if (item_pmt_record->required_level != 0) {
                    level_value->value = player->get_actor_level_index() + 1;
                }
            }
        }
    }
}

void TWindowHelpItem::update_stat_comparison() {
    s32 flags;
    PlayerRequirementStats st;
    TWindowItemParamItem *e0;
    TWindowItemParamItem *e3;
    TWindowItemParamItem *e1;
    TWindowItemParamItem *e4;
    TWindowItemParamItem *e2;
    TWindowItemParamItem *e5;
    player_stats *q;
    TObjPlayer *pl;
    st.clear_fields();
    pl = get_player_by_client_id(client_index);
    if (pl == NULL) {
        return;
    }
    q = pl->get_stats();
    if (q == NULL) {
        return;
    }
    e0 = static_cast<TWindowItemParamItem *>(get_array_entry(0));
    e3 = static_cast<TWindowItemParamItem *>(get_array_entry(3));
    e1 = static_cast<TWindowItemParamItem *>(get_array_entry(1));
    e4 = static_cast<TWindowItemParamItem *>(get_array_entry(4));
    e2 = static_cast<TWindowItemParamItem *>(get_array_entry(2));
    e5 = static_cast<TWindowItemParamItem *>(get_array_entry(5));
    e0->set_value(pl->get_atp() + pl->get_actor_attack_params_atp_min() + pl->get_atp_range());
    e3->set_value(pl->get_ata());
    e1->set_value(pl->get_dfp());
    e4->set_value(pl->get_evp());
    e2->set_value(q->mst);
    e5->set_value(q->lck);
    if (primary_item == 0) {
        return;
    }
    if (is_item_already_equipped()) {
        pl->preview_unequip_stats(&st, primary_id);
    } else {
        pl->preview_equip_stats(&st, primary_item);
    }
    e0->set_compare_value(st.atp);
    e3->set_compare_value(st.ata);
    e1->set_compare_value(st.dfp);
    e4->set_compare_value(st.evp);
    e2->set_compare_value(st.mst);
    e5->set_compare_value(st.lck);
    if (check_equip_requirements(pl, primary_item, &flags) != 0) {
        e0->set_compare_enabled(1);
        e3->set_compare_enabled(1);
        e1->set_compare_enabled(1);
        e4->set_compare_enabled(1);
        e2->set_compare_enabled(1);
        e5->set_compare_enabled(1);
    } else {
        e0->set_compare_enabled(0);
        e3->set_compare_enabled(0);
        e1->set_compare_enabled(0);
        e4->set_compare_enabled(0);
        e2->set_compare_enabled(0);
        e5->set_compare_enabled(0);
    }
}

void TWindowHelpItem::show_weapon_attributes() {
    TObjPlayer *player;
    TWindowItemParamItem *a;
    TWindowItemParamItem *b;
    TWindowItemParamItem *c;
    TWindowItemParamItem *d;
    TWindowItemParamItem *e;

    player = get_player_by_client_id(client_index);
    if (player != 0) {
        init_window_layout_entries(&entry_list, &help_item_lines_layout, client_index);
        m_callback = &TWindowHelpItem::update_stat_disp2;
        a = static_cast<TWindowItemParamItem *>(get_array_entry(0));
        b = static_cast<TWindowItemParamItem *>(get_array_entry(1));
        c = static_cast<TWindowItemParamItem *>(get_array_entry(2));
        d = static_cast<TWindowItemParamItem *>(get_array_entry(3));
        e = static_cast<TWindowItemParamItem *>(get_array_entry(4));
        a->set_help_text("Native");
        b->set_help_text("A.Beast");
        c->set_help_text("Machine");
        d->set_help_text("Dark");
        e->set_help_text("Hit");
        a->set_shows_percent();
        b->set_shows_percent();
        c->set_shows_percent();
        d->set_shows_percent();
        e->set_shows_percent();
        set_percentage_rows(player->get_attribute_entry(0), &TWindowItemParamItem::set_value);
        if (primary_item != 0) {
            if (is_item_already_equipped()) {
                set_percentage_rows(NULL, &TWindowItemParamItem::set_compare_value);
            } else {
                set_percentage_rows(primary_item->data1.weapon.attributes, &TWindowItemParamItem::set_compare_value);
            }
            e->update_visible_flags();
        }
    }
}

void TWindowHelpItem::update_stat_disp2() {
    s32 requirement;
    TWindowItemParamItem *native_row;
    TWindowItemParamItem *abeast_row;
    TWindowItemParamItem *machine_row;
    TWindowItemParamItem *dark_row;
    TWindowItemParamItem *hit_row;
    TObjPlayer *player = get_player_by_client_id(client_index);
    TItemData *item;
    if (player == 0) {
        return;
    }
    native_row = static_cast<TWindowItemParamItem *>(get_array_entry(0));
    abeast_row = static_cast<TWindowItemParamItem *>(get_array_entry(1));
    machine_row = static_cast<TWindowItemParamItem *>(get_array_entry(2));
    dark_row = static_cast<TWindowItemParamItem *>(get_array_entry(3));
    hit_row = static_cast<TWindowItemParamItem *>(get_array_entry(4));
    item = primary_item;
    if (item != NULL) {
        if (check_equip_requirements(player, item, &requirement) != 0) {
            native_row->set_compare_enabled(1);
            abeast_row->set_compare_enabled(1);
            machine_row->set_compare_enabled(1);
            dark_row->set_compare_enabled(1);
            hit_row->set_compare_enabled(1);
            return;
        }
        native_row->set_compare_enabled(0);
        abeast_row->set_compare_enabled(0);
        machine_row->set_compare_enabled(0);
        dark_row->set_compare_enabled(0);
        hit_row->set_compare_enabled(0);
    }
}

void TWindowHelpItem::set_percentage_rows(WeaponAttribute *attributes, void (TWindowItemParamItem::*set)(s32)) {
    u32 i;
    TWindowItemParamItem *e0;
    TWindowItemParamItem *e1;
    TWindowItemParamItem *e2;
    TWindowItemParamItem *e3;
    TWindowItemParamItem *e4;

    e0 = static_cast<TWindowItemParamItem *>(get_array_entry(0));
    e1 = static_cast<TWindowItemParamItem *>(get_array_entry(1));
    e2 = static_cast<TWindowItemParamItem *>(get_array_entry(2));
    e3 = static_cast<TWindowItemParamItem *>(get_array_entry(3));
    e4 = static_cast<TWindowItemParamItem *>(get_array_entry(4));
    (e0->*set)(0);
    (e1->*set)(0);
    (e2->*set)(0);
    (e3->*set)(0);
    if (attributes != NULL) {
        for (i = 0; i < 3; i++, attributes++) {
            switch (attributes->area) {
            case WEAPON_ATTRIBUTE_NATIVE:
                (e0->*set)(attributes->percent);
                break;
            case WEAPON_ATTRIBUTE_A_BEAST:
                (e1->*set)(attributes->percent);
                break;
            case WEAPON_ATTRIBUTE_MACHINE:
                (e2->*set)(attributes->percent);
                break;
            case WEAPON_ATTRIBUTE_DARK:
                (e3->*set)(attributes->percent);
                break;
            case WEAPON_ATTRIBUTE_HIT:
                (e4->*set)(attributes->percent);
                break;
            }
        }
    }
}

void TWindowHelpItem::show_armor_resistances() {
    TWindowItemString *label;
    TWindowItemNumber *value_entry;
    update_resistance_rows();
    label = static_cast<TWindowItemString *>(get_array_entry(5));
    value_entry = static_cast<TWindowItemNumber *>(get_array_entry(6));
    TWindowDuelResult::set_default_status(label, TWindowSubStatusDisp::get_message_10(TEXT_MENU_SLOT));
    label->reveal_all();
    value_entry->value = active_item->data1.data_u8[5];
}

void TWindowHelpItem::show_shield_resistances() {
    TWindowItemString *label;
    TWindowItemNumber *value_entry;
    update_resistance_rows();
    label = static_cast<TWindowItemString *>(get_array_entry(5));
    value_entry = static_cast<TWindowItemNumber *>(get_array_entry(6));
    label->hide();
    value_entry->hide();
}

void TWindowHelpItem::update_resistance_rows() {
    PlayerRequirementStats st;
    TWindowItemParamItem *a;
    TWindowItemParamItem *b;
    TWindowItemParamItem *c;
    TWindowItemParamItem *d;
    TWindowItemParamItem *e;
    TObjPlayer *pl;
    st.clear_fields();
    pl = get_player_by_client_id(client_index);
    if (pl != NULL) {
        init_window_layout_entries(&entry_list, &TWindowHelpItem::resistance_layout_entries, client_index);
        m_callback = &TWindowHelpItem::update_stat_disp;
        a = static_cast<TWindowItemParamItem *>(get_array_entry(0));
        b = static_cast<TWindowItemParamItem *>(get_array_entry(1));
        c = static_cast<TWindowItemParamItem *>(get_array_entry(2));
        d = static_cast<TWindowItemParamItem *>(get_array_entry(3));
        e = static_cast<TWindowItemParamItem *>(get_array_entry(4));
        a->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_EFR));
        b->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_EIC));
        c->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ETH));
        d->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_EDK));
        e->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ELT));
        a->set_value(pl->get_efr());
        b->set_value(pl->get_eic());
        c->set_value(pl->get_eth());
        d->set_value(pl->get_edk());
        e->set_value(pl->get_elt());
        if (primary_item != 0) {
            if (is_item_already_equipped()) {
                pl->preview_unequip_stats(&st, primary_id);
            } else {
                pl->preview_equip_stats(&st, primary_item);
            }
            a->set_compare_value(st.resist[0]);
            b->set_compare_value(st.resist[1]);
            c->set_compare_value(st.resist[2]);
            d->set_compare_value(st.resist[4]);
            e->set_compare_value(st.resist[3]);
        }
    }
}

void TWindowHelpItem::update_stat_disp() {
    s32 requirement;
    TWindowItemParamItem *a;
    TWindowItemParamItem *b;
    TWindowItemParamItem *c;
    TWindowItemParamItem *d;
    TWindowItemParamItem *e;
    TObjPlayer *player;

    player = get_player_by_client_id(this->client_index);
    if (player != 0) {
        a = static_cast<TWindowItemParamItem *>(this->get_array_entry(0));
        b = static_cast<TWindowItemParamItem *>(this->get_array_entry(1));
        c = static_cast<TWindowItemParamItem *>(this->get_array_entry(2));
        d = static_cast<TWindowItemParamItem *>(this->get_array_entry(3));
        e = static_cast<TWindowItemParamItem *>(this->get_array_entry(4));
        if (this->primary_item != 0) {
            if (check_equip_requirements(player, this->primary_item, &requirement) != 0) {
                a->set_compare_enabled(1);
                b->set_compare_enabled(1);
                c->set_compare_enabled(1);
                d->set_compare_enabled(1);
                e->set_compare_enabled(1);
                return;
            }
            a->set_compare_enabled(0);
            b->set_compare_enabled(0);
            c->set_compare_enabled(0);
            d->set_compare_enabled(0);
            e->set_compare_enabled(0);
        }
    }
}

#pragma fp_contract on

void TWindowHelpItem::show_mag_growth() {
    MagStats mag;
    TWindowItemString *a;
    TWindowItemNumber *b;
    TWindowItemBarDouble *c;
    TWindowItemParamItem *lv;
    TWindowItemParamItem *sy;
    TWindowItemParamItem *iq;
    TWindowItemString *up;
    mag.init();
    init_window_layout_entries(&entry_list, &help_item_stats_layout, client_index);
    m_callback = &TWindowHelpItem::idle_update;
    active_item->deserialize_mag(&mag);
    lv = static_cast<TWindowItemParamItem *>(get_array_entry(0));
    sy = static_cast<TWindowItemParamItem *>(get_array_entry(1));
    iq = static_cast<TWindowItemParamItem *>(get_array_entry(2));
    up = static_cast<TWindowItemString *>(get_array_entry(15));
    lv->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAG_LEVEL));
    sy->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAG_SYNCHRO));
    iq->set_help_text(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAG_IQ));
    sy->set_shows_percent();
    lv->set_value(mag.get_level());
    sy->set_value(mag.get_synchro());
    iq->set_value(mag.get_iq());
    measure_message_text_width_default(up);
    up->x = FUSED_SUB_MUL(110.0f, 0.5f, up->width);
    up->hide();
    a = static_cast<TWindowItemString *>(get_array_entry(3));
    b = static_cast<TWindowItemNumber *>(get_array_entry(4));
    c = static_cast<TWindowItemBarDouble *>(get_array_entry(5));
    a->reveal_all();
    b->value = mag.get_def_level();
    c->target = (f32)mag.get_def_progress();
    c->calc_bar_width();
    a = static_cast<TWindowItemString *>(get_array_entry(6));
    b = static_cast<TWindowItemNumber *>(get_array_entry(7));
    c = static_cast<TWindowItemBarDouble *>(get_array_entry(8));
    a->reveal_all();
    b->value = mag.get_pow_level();
    c->target = (f32)mag.get_pow_progress();
    c->calc_bar_width();
    a = static_cast<TWindowItemString *>(get_array_entry(9));
    b = static_cast<TWindowItemNumber *>(get_array_entry(10));
    c = static_cast<TWindowItemBarDouble *>(get_array_entry(11));
    a->reveal_all();
    b->value = mag.get_dex_level();
    c->target = (f32)mag.get_dex_progress();
    c->calc_bar_width();
    a = static_cast<TWindowItemString *>(get_array_entry(12));
    b = static_cast<TWindowItemNumber *>(get_array_entry(13));
    c = static_cast<TWindowItemBarDouble *>(get_array_entry(14));
    a->reveal_all();
    b->value = mag.get_mind_level();
    c->target = (f32)mag.get_mind_progress();
    c->calc_bar_width();
}

#pragma fp_contract reset

s32 TWindowHelpItem::update_mag_status_gauges() {
    MagStats mag;
    TWindowItem *panel;
    TWindowItemParamItem *synchro;
    TWindowItemParamItem *iq;
    TWindowItem *growth;
    TWindowItemNumber *level;
    TWindowItemBarDouble *gauge;
    s32 changed;
    mag.init();
    changed = 0;
    active_item->deserialize_mag(&mag);
    panel = get_array_entry(0);
    synchro = static_cast<TWindowItemParamItem *>(get_array_entry(1));
    iq = static_cast<TWindowItemParamItem *>(get_array_entry(2));
    growth = get_array_entry(15);
    panel->show();
    growth->hide();
    synchro->set_compare_color((s32)mag.get_synchro());
    iq->set_compare_color((s32)mag.get_iq());
    level = static_cast<TWindowItemNumber *>(get_array_entry(4));
    gauge = static_cast<TWindowItemBarDouble *>(get_array_entry(5));
    if (level->value < mag.get_def_level()) {
        changed = 1;
        gauge->target = 100.0f;
    } else {
        if (gauge->target != (f32)mag.get_def_progress()) {
            changed = 1;
        }
        gauge->target = (f32)mag.get_def_progress();
    }
    level = static_cast<TWindowItemNumber *>(get_array_entry(7));
    gauge = static_cast<TWindowItemBarDouble *>(get_array_entry(8));
    if (level->value < mag.get_pow_level()) {
        changed = 1;
        gauge->target = 100.0f;
    } else {
        if (gauge->target != (f32)mag.get_pow_progress()) {
            changed = 1;
        }
        gauge->target = (f32)mag.get_pow_progress();
    }
    level = static_cast<TWindowItemNumber *>(get_array_entry(10));
    gauge = static_cast<TWindowItemBarDouble *>(get_array_entry(11));
    if (level->value < mag.get_dex_level()) {
        changed = 1;
        gauge->target = 100.0f;
    } else {
        if (gauge->target != (f32)mag.get_dex_progress()) {
            changed = 1;
        }
        gauge->target = (f32)mag.get_dex_progress();
    }
    level = static_cast<TWindowItemNumber *>(get_array_entry(13));
    gauge = static_cast<TWindowItemBarDouble *>(get_array_entry(14));
    if (level->value < mag.get_mind_level()) {
        changed = 1;
        gauge->target = 100.0f;
    } else {
        if (gauge->target != (f32)mag.get_mind_progress()) {
            changed = 1;
        }
        gauge->target = (f32)mag.get_mind_progress();
    }
    return changed;
}

// Steps each shown mag level one towards the mag's own level; 1 while any still moves.
s32 TWindowHelpItem::advance_mag_levels() {
    MagStats mag;
    TWindowItemParamItem *level_row;
    TWindowItem *panel;
    TWindowItemBarDouble *bar;
    TWindowItemNumber *num;
    s32 count;
    mag.init();
    active_item->deserialize_mag(&mag);
    level_row = static_cast<TWindowItemParamItem *>(get_array_entry(0));
    panel = get_array_entry(15);
    count = level_row->get_value();
    num = static_cast<TWindowItemNumber *>(get_array_entry(4));
    bar = static_cast<TWindowItemBarDouble *>(get_array_entry(5));
    if (num->value < mag.get_def_level()) {
        num->value++;
        bar->target = 0.0f;
        count++;
        bar->calc_bar_width();
    }
    num = static_cast<TWindowItemNumber *>(get_array_entry(7));
    bar = static_cast<TWindowItemBarDouble *>(get_array_entry(8));
    if (num->value < mag.get_pow_level()) {
        num->value++;
        count++;
        bar->target = 0.0f;
        bar->calc_bar_width();
    }
    num = static_cast<TWindowItemNumber *>(get_array_entry(10));
    bar = static_cast<TWindowItemBarDouble *>(get_array_entry(11));
    if (num->value < mag.get_dex_level()) {
        num->value++;
        bar->target = 0.0f;
        count++;
        bar->calc_bar_width();
    }
    num = static_cast<TWindowItemNumber *>(get_array_entry(13));
    bar = static_cast<TWindowItemBarDouble *>(get_array_entry(14));
    if (num->value < mag.get_mind_level()) {
        num->value++;
        bar->target = 0.0f;
        count++;
        bar->calc_bar_width();
    }
    update_mag_status_gauges();
    if (count != level_row->get_value()) {
        level_row->set_value(count);
        level_row->hide();
        panel->show();
        return 1;
    }
    return 0;
}

s32 TWindowHelpItem::are_status_entries_ready() {
    TWindowItemBarDouble *def_gauge = static_cast<TWindowItemBarDouble *>(get_array_entry(5));
    TWindowItemBarDouble *pow_gauge = static_cast<TWindowItemBarDouble *>(get_array_entry(8));
    TWindowItemBarDouble *dex_gauge = static_cast<TWindowItemBarDouble *>(get_array_entry(11));
    TWindowItemBarDouble *mind_gauge = static_cast<TWindowItemBarDouble *>(get_array_entry(14));
    s32 ready;
    if (!(def_gauge->flags & 4)) {
        ready = 0;
    } else if (!(pow_gauge->flags & 4)) {
        ready = 0;
    } else if (!(dex_gauge->flags & 4)) {
        ready = 0;
    } else {
        ready = (mind_gauge->flags >> 2) & 1;
    }
    return ready;
}

void TWindowHelpItem::refresh_copied_items() {
    s32 id = this->secondary_id;
    s32 displayed_id;
    TItem *item;
    TItem *displayed;
    if (id != -1) {
        item = find_item_by_id(id);
        if (item != NULL) {
            item->copy_to_item_data(&this->item_copy);
        }
    }
    displayed_id = this->primary_id;
    if (displayed_id != -1) {
        displayed = find_item_by_id(displayed_id);
        if (displayed != NULL) {
            displayed->copy_to_item_data(&this->displayed_item);
        }
    }
}

void TWindowHelpItem::show_mag_photon_blasts() {
    MagStats mag;
    s32 slot;
    s32 blast;
    mag.init();
    init_window_layout_entries(&entry_list, &help_item_sprites_layout, client_index);
    m_callback = &TWindowHelpItem::idle_update;
    active_item->deserialize_mag(&mag);
    for (slot = 0; slot < 3; slot++) {
        blast = mag.get_photon_blast(slot);
        if (blast != -1) {
            draw_action_palette_icon(static_cast<TWindowItemTexture *>(get_array_entry(slot + 1)),
                                     ACTION_PALETTE_MODE_PHOTON_BLAST, blast);
        } else {
            draw_action_palette_icon(static_cast<TWindowItemTexture *>(get_array_entry(slot + 1)),
                                     ACTION_PALETTE_MODE_NONE, 0);
        }
    }
}

void TWindowHelpItem::show_item_description() {
    TWindowItemString *e;
    TWindowItemRare *e2;
    init_window_layout_entries(&this->entry_list, &window_help_item_layout_entries, this->client_index);
    m_callback = &TWindowHelpItem::idle_update;
    e = static_cast<TWindowItemString *>(this->get_array_entry(0));
    this->format_description_with_price();
    e->set_text_entry_string(get_shared_text_buffer(), 0x20);
    e->reveal_all();
    e2 = static_cast<TWindowItemRare *>(this->get_array_entry(1));
    e2->stars = (u8)active_item->calc_display_grade();
}

void TWindowHelpItem::update_tech_disk_details() {
    s32 requirement;
    TObjPlayer *player = get_player_by_client_id(this->client_index);
    TWindowItemString *e0;
    TWindowItemTexture *e1;
    TWindowItemString *e2;
    TWindowItemNumber *e3;
    TWindowItemString *e4;
    TWindowItemNumber *e5;
    TWindowItemString *e6;
    if (player != 0) {
        init_window_layout_entries(&this->entry_list, &help_item_tech_disk_window_layout_table, this->client_index);
        m_callback = &TWindowHelpItem::update_tech_disk_stats;
        e0 = static_cast<TWindowItemString *>(this->get_array_entry(0));
        text_builder_reset();
        text_builder_append(format_item_description(active_item));
        if (current_language == LANGUAGE_JAPANESE) {
            text_builder_append(get_help_text_string(active_item->data1.data_u8[4]));
        }
        e0->set_text_entry_string(get_shared_text_buffer(), 0x20);
        e0->reveal_all();
        e1 = static_cast<TWindowItemTexture *>(this->get_array_entry(1));
        e2 = static_cast<TWindowItemString *>(this->get_array_entry(2));
        e3 = static_cast<TWindowItemNumber *>(this->get_array_entry(3));
        e4 = static_cast<TWindowItemString *>(this->get_array_entry(4));
        e5 = static_cast<TWindowItemNumber *>(this->get_array_entry(5));
        e6 = static_cast<TWindowItemString *>(this->get_array_entry(6));
        check_equip_requirements(player, active_item, &requirement);
        if (requirement & 1) {
            e1->set_sprite_uv_from_pixels(0.0f, 152.0f);
            e2->hide();
            e3->hide();
            e4->hide();
            e5->hide();
            e6->hide();
            return;
        }
        e1->set_sprite_uv_from_pixels(0.0f, 192.0f);
        e2->reveal_all();
        e4->reveal_all();
        e6->reveal_all();
        e3->value = (active_item)->get_technique_level();
    }
}

// Run each frame on the technique disk page: shows the player's MST unless
// the class cannot learn techniques (CLASS_FLAG_ANDROID).
void TWindowHelpItem::update_tech_disk_stats() {
    PlayerRequirementStats stats;
    TObjPlayer *player;
    disp_data_part2 *appearance;
    TWindowItemNumber *mst_entry;
    stats.clear_fields();
    player = get_player_by_client_id(client_index);
    if (player != NULL) {
        appearance = &player->appearance;
        if (appearance != NULL) {
            mst_entry = static_cast<TWindowItemNumber *>(get_array_entry(5));
            if (!(appearance->class_flags & CLASS_FLAG_ANDROID) &&
                (player->build_player_equipment_requirement_stats(&stats) != 0)) {
                mst_entry->value = stats.mst;
            }
        }
    }
}

void TWindowHelpItem::update_displayed_item() {
    this->format_description_with_price();
    this->init_text(get_shared_text_buffer());
}

void TWindowHelpItem::init_text(const char *str) {
    TWindowItemString *e;
    init_window_layout_entries(&this->entry_list, &TWindowHelpItem::description_text_layout, this->client_index);
    m_callback = &TWindowHelpItem::idle_update;
    e = static_cast<TWindowItemString *>(this->get_array_entry(0));
    e->set_text_entry_string(str, 0x20);
    e->reveal_all();
}

// Run each frame on pages that show nothing that changes.
void TWindowHelpItem::idle_update() {}

void TWindowHelpItem::format_description_with_price() {
    text_builder_reset();
    text_builder_append(format_item_description(active_item));
    text_builder_append("\n");
    text_builder_append(active_item->calc_buy_price());
}

s32 TWindowHelpItem::is_item_already_equipped() {
    TItem *item;
    s32 field = this->primary_id;
    if (field == -1) {
        return 0;
    }
    item = find_item_by_id(field);
    if (item == 0) {
        return 0;
    }
    if (item->test_item_flags(ITEM_FLAG_EQUIPPED) == 0) {
        return 0;
    }
    return this->client_index == item->get_owner_client() ? 1 : 0;
}
