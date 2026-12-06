#include "pso/system/TLanguage.h"
#include "pso/system/SoundEffect.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/TWindowLoadItemTexture.h"
#include "pso/item/MagStats.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "types.h"
#include "pso/player/TObjPlayer.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowSubShortCutList.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowSubMagPhoton.h"
#include "pso/ui/window/TWindowSubMag.h"
#include "pso/item/TItemData.h"
#include "pso/item/mag/TItemMag.h"
#include "pso/network/TLobby.h"
#include "pso/ui/city/TShopArmorListWindow.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/TWindowShortListCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/font/MenuFontGlyphs.h"
#include "pso/ui/chat/TWindowSubSymbolChatPartsSet.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/system/vector.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowSubEquipKind.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/HelpWindowToggle.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/system/SoundEffect.h"
#include "pso/ui/window/TWindowSubEquipKind.h"
#include "pso/ui/window/TextBuilder.h"
#include "fused.h"
#include "pso/system/TextGroup.h"
#include "pso/system/ControllerInputState.h"

const char *TWindowSubMag::class_name = "TWindowSubMag";

// Window positions (x, y): mag slot list, the two equip-kind lists, message window.
extern const f32 mag_texture_window_extent[2] = { 144.0f, 68.0f };
extern const NJS_POINT2 mag_equip_kind_window_size = { 206.0f, 184.0f };
extern const NJS_POINT2 mag_feed_equip_kind_window_size = { 308.0f, 124.0f };
extern const f32 mag_message_window_size[2] = { 214.0f, 184.0f };

extern "C" const char mag_empty_line[] = "";

TItemData *TWindowHelpItem::get_mag_state() {
    return active_item;
}

void TWindowHelpItem::enable_help_toggle() {
    help_flags &= ~8;
}

void TWindowHelpItem::disable_help_toggle() {
    help_flags |= 8;
}

bool is_mag_full(TItemMag *mag) {
    return (mag->feeds_while_full < 2.0f) == 0;
}

int TWindowSubMagPhoton::is_cancelled() {
    return result_flags & 2;
}

int TWindowSubMagPhoton::get_active_flag() {
    return this->result_flags & 0x1;
}

s32 TWindowSubMagPhoton::get_selected_blast() {
    return photon_blasts[static_cast<s8>(selected_blast_index)];
}

const char *get_photon_blast_name(s32 blast) {
    return text_language_group_table[TEXT_GROUP_PHOTON_BLAST_NAMES][blast];
}

TWindowSubMag::TWindowSubMag(TWindowMainMenu *parent, s32 client) : TObject(parent) {
    m_name = class_name;
    this->parent = parent;
    client_id = client;
    list = setup_list();
    help = NULL;
    slotwin = NULL;
    card = NULL;
    list2 = NULL;
    photon = NULL;
    message = NULL;
    mag = NULL;
    displayed_item = -1;
    state = SUB_MAG_STATE_INIT;
    timer = 0;
}

TWindowSubMag::~TWindowSubMag() {
    if (message != NULL) {
        message->queue_destruction();
        message = NULL;
    }
    if (photon != 0U) {
        photon->close();
        photon = 0U;
    }
    if (list2 != 0U) {
        list2->close();
        list2 = 0U;
    }
    if (card != 0U) {
        card->close();
        card = 0U;
    }
    if (slotwin != 0U) {
        slotwin->close();
        slotwin = 0U;
    }
    if (help != 0U) {
        help->close();
        help = 0U;
    }
    if (list != 0U) {
        list->close();
        list = 0U;
    }
}

void TWindowSubMag::run_task() {
    TObjPlayer *player;
    s32 port;
    player = get_player_by_client_id(client_id);
    if (player == NULL) {
        return;
    }
    port = is_player_input_active(client_id);
    switch (state) {
    case SUB_MAG_STATE_INIT:
    case SUB_MAG_STATE_OPEN_MAG_LIST:
        if (card != NULL) {
            card->close();
            card = NULL;
        }
        if (help == NULL) {
            help = new TWindowHelpItem(get_window_layout_position(9), client_id);
            help->set_depth(get_main_menu_layer_depth((u8 *)parent, 5));
        }
        if (slotwin == NULL) {
            slotwin =
                create_load_item_texture_window(get_window_layout_position(12), mag_texture_window_extent, client_id);
        }
        help->unlock_page_flip();
        list->refresh_mag_item_list(2);
        list->clear_decided();
        list->start_scroll(188.0f);
        state = SUB_MAG_STATE_MAG_LIST;
    case SUB_MAG_STATE_MAG_LIST:
        update_displayed_item();
        mag = help->get_mag_state();
        slotwin->set_mag_slot_state(help->get_mag_state());
        if (list->is_cancelled()) {
            parent->on_submenu_closed();
            state = SUB_MAG_STATE_CLOSED;
        } else if (list->is_decided()) {
            state = SUB_MAG_STATE_OPEN_ACTION_MENU;
        }
        break;
    case SUB_MAG_STATE_OPEN_ACTION_MENU:
        if (message != NULL) {
            message->queue_destruction();
            message = NULL;
        }
        if (photon != NULL) {
            photon->close();
            photon = NULL;
        }
        if (list2 != NULL) {
            list2->close();
            list2 = NULL;
        }
        if (help != NULL) {
            help->request_show();
            help->unlock_page_flip();
            help->enable_help_toggle();
            call_if_split_screen(help, client_id);
        }
        list->start_scroll(188.0f);
        if (card == NULL) {
            card = (TWindowMenu *)create_action_menu(list->get_cursor_value());
        }
        card->clear_flag_and_release();
        state = SUB_MAG_STATE_ACTION_MENU;
    case SUB_MAG_STATE_ACTION_MENU:
        if (card->is_cancelled()) {
            state = SUB_MAG_STATE_OPEN_MAG_LIST;
        } else if (card->is_decided()) {
            set_mag_mode((mag_menu_action)card->get_selected_value());
        }
        break;
    case SUB_MAG_STATE_OPEN_FEED_LIST:
        if (card != NULL) {
            card->close();
            card = NULL;
        }
        list->shrink_to_selected_entry();
        help->update_help_item(1);
        help->lock_page_flip();
        if (list2 == NULL) {
            list2 = create_list();
        }
        list2->clear_decided();
        state = SUB_MAG_STATE_FEED_LIST;
    case SUB_MAG_STATE_FEED_LIST:
        if (list2->is_cancelled()) {
            state = SUB_MAG_STATE_OPEN_ACTION_MENU;
        } else if (list2->is_decided()) {
            state = SUB_MAG_STATE_FEED_MAG;
        }
        break;
    case SUB_MAG_STATE_FEED_MAG:
        if (test_pressed_buttons_packed(&controller_input_state.controllers[port], BUTTON_B) ||
            test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
            play_sound_effect(0x52F16, 0, 0, 0);
            state = SUB_MAG_STATE_OPEN_FEED_LIST;
        } else if (TWindowSubItem::is_usable(player)) {
            slots = count_slots();
            TWindowSubMag::feed_mag(player, list->get_cursor_value(), list2->get_cursor_value());
            state = SUB_MAG_STATE_UPDATE_STATUS_GAUGES;
        }
        break;
    case SUB_MAG_STATE_UPDATE_STATUS_GAUGES:
        help->request_show();
        help->request_refresh();
        help->disable_help_toggle();
        help->refresh_copied_items();
        list->refresh_mag_item_list(2);
        slotwin->set_mag_slot_state(help->get_mag_state());
        if (help->update_mag_status_gauges() != 0) {
            state = SUB_MAG_STATE_WAIT_STATUS_ENTRIES;
        } else {
            state = SUB_MAG_STATE_OPEN_ACTION_MENU;
        }
        break;
    case SUB_MAG_STATE_WAIT_STATUS_ENTRIES:
        if (help->are_status_entries_ready()) {
            state = SUB_MAG_STATE_ADVANCE_MAG_LEVELS;
        }
        break;
    case SUB_MAG_STATE_ADVANCE_MAG_LEVELS:
        if (help->advance_mag_levels() != 0) {
            play_sound_effect(0x4002A80F, 0, 0, 0);
            timer = 0;
            state = SUB_MAG_STATE_MAG_LEVEL_UP;
        } else {
            state = SUB_MAG_STATE_CHECK_LEARNED_BLAST;
            break;
        }
    case SUB_MAG_STATE_MAG_LEVEL_UP:
        if ((f32)timer++ > 30.0f && help->are_status_entries_ready()) {
            state = SUB_MAG_STATE_ADVANCE_MAG_LEVELS;
        }
        break;
    case SUB_MAG_STATE_CHECK_LEARNED_BLAST:
        if (slots != count_slots()) {
            timer = 0;
            help->update_help_item(2);
            message = create_learned_blast_toast();
            state = SUB_MAG_STATE_LEARNED_BLAST_TOAST;
        } else {
            state = SUB_MAG_STATE_OPEN_ACTION_MENU;
            break;
        }
    case SUB_MAG_STATE_LEARNED_BLAST_TOAST:
        if ((f32)timer++ > 90.0f && message != NULL) {
            message->close();
            message = NULL;
            state = SUB_MAG_STATE_OPEN_ACTION_MENU;
        }
        break;
    case SUB_MAG_STATE_OPEN_PHOTON_BLAST:
        if (card != NULL) {
            card->close();
            card = NULL;
        }
        if (help != NULL) {
            help->request_close();
            help->disable_help_toggle();
            help->lock_page_flip();
        }
        photon = new TWindowSubMagPhoton(get_window_layout_position(10), mag, client_id);
        photon->set_depth(get_main_menu_layer_depth((u8 *)parent, 3));
        message = create();
        help_blast = -1;
        state = SUB_MAG_STATE_PHOTON_BLAST;
    case SUB_MAG_STATE_PHOTON_BLAST:
        update_mag_help();
        if (photon->is_cancelled()) {
            state = SUB_MAG_STATE_OPEN_ACTION_MENU;
        } else if (photon->get_active_flag() != 0) {
            state = SUB_MAG_STATE_OPEN_ACTION_MENU;
        }
        break;
    case SUB_MAG_STATE_WAIT_FOR_ACTION_UNUSED:
        if ((u32)player->is_action_active() == 0) {
            state = SUB_MAG_STATE_OPEN_MAG_LIST;
        }
        break;
    case SUB_MAG_STATE_CLOSED:
        break;
    }
}

void TWindowSubMag::render() {}

TWindowSubEquipKind *TWindowSubMag::setup_list() {
    TWindowSubEquipKind *equip_kind_window;
    const NJS_POINT2 *window_layout_position;

    window_layout_position = get_window_layout_position(7);
    equip_kind_window = create_equip_kind_window(window_layout_position, &mag_equip_kind_window_size, this->client_id);
    equip_kind_window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_MAG_TITLE));
    equip_kind_window->set_depth(get_main_menu_layer_depth((u8 *)parent, 0));
    equip_kind_window->set_flag70_bit10();
    equip_kind_window->refresh_mag_item_list(2);
    return equip_kind_window;
}

TWindowSubEquipKind *TWindowSubMag::create_list() {
    TWindowSubEquipKind *equip_kind_window;

    const NJS_POINT2 *window_layout_position = get_window_layout_position(13);
    equip_kind_window =
        create_equip_kind_window(window_layout_position, &mag_feed_equip_kind_window_size, this->client_id);
    equip_kind_window->ensure_status_display(TWindowSubStatusDisp::get_message_10(TEXT_MENU_ITEM_LIST_TITLE));
    equip_kind_window->set_depth(get_main_menu_layer_depth((u8 *)parent, 2));
    equip_kind_window->set_flag70_bit10();
    equip_kind_window->refresh_usable_item_list();
    return equip_kind_window;
}

extern "C" {

// dead-stripped: only its literals survive. 2.0f is pooled after create_action_menu's
// 172.0f and ahead of run_task's literals, but its one live user is_mag_full is generated last (deferred
// codegen runs this file bottom-up), so a function generated between create_action_menu and create_list
// used it first. Minimal body after is_mag_full's check.
static int is_mag_fed_full(TItemMag *mag) {
    return mag->feeds_while_full >= 2.0f;
}
}

void *TWindowSubMag::create_action_menu(s32 id) {
    MagStats stats;
    TWindowMenu *window;
    TItemMag *item;
    stats.init();
    item = static_cast<TItemMag *>(find_item_by_id(id));
    window = create_titled_window_menu(get_window_layout_position(8), 2,
                                       TWindowSubStatusDisp::get_message_10(TEXT_MENU_SELECT_TITLE), client_id);
    window->set_depth(get_main_menu_layer_depth((u8 *)parent, 1));
    if (((s32(*)(TItemMag *))is_mag_full)(item) != 0) {
        add_gray_text_entry(window, (const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_GIVE_ITEMS)), 6,
                            MAG_MENU_ACTION_GIVE_ITEMS);
    } else {
        window->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_GIVE_ITEMS)), 6,
                               MAG_MENU_ACTION_GIVE_ITEMS);
    }
    mag->deserialize_mag(&stats);
    if (stats.get_photon_blast(0) != -1) {
        window->add_text_entry((TWindowSubStatusDisp::get_message_10(TEXT_MENU_PHOTON_BLAST)), 6,
                               MAG_MENU_ACTION_PHOTON_BLAST);
    } else {
        add_gray_text_entry(window, (const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_PHOTON_BLAST)), 6,
                            MAG_MENU_ACTION_PHOTON_BLAST);
    }
    window->set_flag70_bit10();
    window->update_layout_height(172.0f);
    window->align_menu_entry_positions();
    return window;
}

TWindowMessage *TWindowSubMag::create() {
    TWindowMessage *object;
    const NJS_POINT2 *window_layout_position;

    window_layout_position = get_window_layout_position(11);
    object = TWindowMessage::create(window_layout_position, mag_message_window_size, 1, this->client_id);
    object->set_depth(get_main_menu_layer_depth((u8 *)parent, 4));
    object->open_tick = 100000;
    call_if_split_screen(object, this->client_id);
    return object;
}

#pragma fp_contract on

TWindowMessage *TWindowSubMag::create_learned_blast_toast() {
    MagStats stats;
    NJS_POINT2 pos;
    NJS_POINT2 size;
    f32 scale;
    s32 n;
    TWindowMessage *win;
    stats.init();
    mag->deserialize_mag(&stats);
    n = stats.get_photon_blast(this->slots);
    if (n == -1) {
        return 0;
    }
    text_builder_reset();
    text_builder_append(TWindowSubStatusDisp::get_message_10(TEXT_MENU_PHOTON_BLAST));
    append_text_space();
    text_builder_append(get_photon_blast_name(n));
    text_builder_append(TWindowSubStatusDisp::get_message_10(76));
    n = calc_text_width((char *)get_shared_text_buffer());
    if (TCameraCtrl::get_camera_id() > 2) {
        scale = 0.85f;
    } else {
        scale = 1.0f;
    }
    copy_vec2((&pos), (void *)(get_window_layout_position(14)));
    FUSED_SUB_FROM(pos.x, FUSED_MUL_ADD(0.5f, n, 4.0f), scale);
    size.x = 8.0f + n;
    size.y = 40.0f;
    win = TWindowMessage::create(&pos, &size.x, 1, this->client_id);
    win->set_depth(get_main_menu_layer_depth((u8 *)parent, 6));
    win->append_line(get_shared_text_buffer(), 2);
    win->set_position_xy(scale, scale);
    return win;
}

#pragma fp_contract reset

void TWindowSubMag::set_mag_mode(mag_menu_action mag_mode) {
    switch (mag_mode) {
    case MAG_MENU_ACTION_GIVE_ITEMS:
        this->state = SUB_MAG_STATE_OPEN_FEED_LIST;
        return;
    case MAG_MENU_ACTION_PHOTON_BLAST:
        this->state = SUB_MAG_STATE_OPEN_PHOTON_BLAST;
        return;
    }
}

s32 TWindowSubMag::count_slots() {
    MagStats stats;
    s32 slot;

    stats.init();
    mag->deserialize_mag(&stats);
    for (slot = 0; slot < 3; slot++) {
        if (stats.get_photon_blast(slot) == -1) {
            return slot;
        }
    }
    return slot;
}

void TWindowSubMag::update_displayed_item() {
    s32 cursor_value;

    cursor_value = this->list->get_cursor_value();
    if (cursor_value != (s32)this->displayed_item) {
        this->displayed_item = cursor_value;
        help->set_displayed_item_by_id(cursor_value);
    }
}

void TWindowSubMag::update_mag_help() {
    s32 selected_blast;

    toggle_help_window_on_button(this->message, this->client_id);
    selected_blast = photon->get_selected_blast();
    if (selected_blast != (s8)this->help_blast) {
        this->help_blast = (u8)selected_blast;
        if (selected_blast == -1) {
            this->message->append_line(mag_empty_line, 0x80);
            return;
        }
        this->message->append_line(get_help_text_string(selected_blast + TEXT_HELP_FARLLA), 0x80);
    }
}
