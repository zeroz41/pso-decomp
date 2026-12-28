

#include "pso/ui/window/TWindowSubTrade.h"
#include "pso/network/TradeSession.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/ui/window/TWindowSubTradeMessage.h"
#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/ui/chat/ShortMail.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/map/FloorArea.h"
#include "pso/system/task/TObject.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/object/base/TObjAction.h"
#include "pso/network/client_id.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/network/TPacket.h"
#include "pso/system/scene/OfflineGameScene.h"

struct TWindowSubItem;

#include "pso/ui/window/TWindowSubMag.h"

#include "pso/ui/window/TWindowSubCustom.h"
#include "pso/ui/window/TWindowSubGameEnd.h"
#include "pso/ui/window/TWindowSubQuestBoard.h"
#include "pso/ui/window/TWindowSubOption.h"
#include "pso/ui/chat/TWindowSubSymbolChat.h"
#include "pso/ui/window/TWindowSubTechnique.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/ui/window/TWindowSubStatus.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/charcreate/CharacterAppearance.h"
#include "pso/ui/window/TWindowSubEquip.h"
#include "pso/ui/window/TWindowSubItem.h"
#include "pso/ui/window/TWindowLockOn.h"
#include "pso/ui/window/TWindowMenuMainMenu.h"
#include "pso/ui/window/TWindowMainMenu4P.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/window/TWindowSubTradeMain.h"
#include "pso/camera/TCameraCtrl.h"

const char *TWindowMainMenu::class_name = "TWindowMainMenu";

extern const f32 main_menu_help_message_size[2] = { 206.0f, 140.0f };
#include "pso/player/PlayerCommands.h"

#include "pso/ui/window/TWindowMainMenu1P.h"
#include "pso/player/ClassTypeName.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/TWindowSubAreaMap.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubLog.h"
#include "pso/ui/window/TWindowSubShortCut.h"
#include "pso/ui/window/TWindowSubInformationBoard.h"
#include "pso/ui/window/TWindowSubStatusSimple.h"
#include "ArrayCount.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/system/ControllerInputState.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/window/TWindowCtrl.h"

int get_cursor_position_option(s32 client_id) {
    return test_saved_option(client_id, SAVED_OPTION_CURSOR_POSITION);
}

void TWindowMainMenu::on_submenu_closed() {}

void TWindowMainMenu::on_menu_opened() {}

TWindowMainMenu::TWindowMainMenu(TObject *parent, s32 client) : TObject(parent) {
    s32 i;
    m_name = class_name;
    client_index = client;
    menu_flags = 0;
    submenu_depth = 0;
    selected_slot = 0;
    description_item_id = MAIN_MENU_ITEM_NONE;
    for (i = 0; i < ARRAY_COUNT(slots); i++) {
        slots[i].first = 0;
        slots[i].second = 0;
        slots[i].entries = NULL;
    }
    menu_window = NULL;
    submenu = NULL;
    help_window = NULL;
    active_entries = NULL;
    reset_depth_base();
}

TWindowMainMenu::~TWindowMainMenu() {
    TObjPlayer *player;
    if (menu_flags & 1) {
        player = get_player_by_client_id(this->client_index);
        if (player != 0) {
            player->init_parts();
        }
    }
    close_child_window();
    destroy_submenu();
    close();
}

void TWindowMainMenu::run_task() {}

void TWindowMainMenu::render() {}

void TWindowMainMenu::handle_menu_selection() {
    s32 id;
    TWindowMenuMainMenu *node;
    TWindowMainMenuEntry *submenu;
    if (!(menu_flags & 1)) {
        return;
    }
    if (menu_flags & 4) {
        return;
    }
    node = menu_window;
    if (node == NULL) {
        return;
    }
    selected_slot = node->get_selected_slot();
    id = node->get_selected_item_type();
    update_description_text(id);
    if (node->get_menu_flag() != 0) {
        add_menu_entry(id);
        submenu = active_entries[selected_slot].submenu;
        if (submenu != NULL) {
            active_entries = submenu;
            submenu_depth++;
            restore_cursor_position();
            refresh_submenu(active_entries);
            return;
        }
        close_child_window();
        this->update_submenu();
        create_submenu(id);
        return;
    }
    if (node->is_flag_set()) {
        if (submenu_depth <= 0) {
            close_main_menu();
            return;
        }
        add_menu_entry(id);
        submenu_depth--;
        load_submenu_entries();
        update_selection_value();
        close_submenu(active_entries);
    }
}

void TWindowMainMenu::populate_menu(const TWindowMainMenuEntry *window_main_menu_entry) {
    s32 flag;
    s16 id;
    s32 i;
    if (menu_window == NULL) {
        menu_window = create_menu(get_window_layout_position(26), client_index);
        description_item_id = MAIN_MENU_ITEM_NONE;
    }
    TWindowMenuMainMenu *menu = menu_window;
    for (i = 0; i < 8; i++, window_main_menu_entry++) {
        id = window_main_menu_entry->id;
        if (id == MAIN_MENU_ITEM_NONE) {
            break;
        }
        if (filter_menu_entry(&id, &flag) != 0) {
            if (flag != 0) {
                menu->append_child_rows(id);
            } else {
                menu->update_if_active(id);
            }
        }
    }
    menu->update_scaled_position();
    menu->set_selected_slot(selected_slot);
    s32 description_item = menu->get_selected_item_type();
    update_description_text(description_item);
}

void TWindowMainMenu::open_menu_with_entry(s16 id) {
    TWindowMenuMainMenu *menu;
    if (menu_window == NULL) {
        menu_window = create_menu(get_window_layout_position(26), client_index);
    }
    menu = menu_window;
    menu->append_child_rows(id);
    menu->set_selected_slot(0);
    this->update_submenu();
}

void TWindowMainMenu::close() {
    if (menu_window != NULL) {
        menu_window->close();
        menu_window = NULL;
    }
}

void TWindowMainMenu::refresh_submenu(TWindowMainMenuEntry *window_main_menu_entry) {
    if (menu_window != NULL) {
        menu_window->park_selection();
        menu_window->clear_menu_flags();
        populate_menu(window_main_menu_entry);
    }
}

void TWindowMainMenu::close_submenu(TWindowMainMenuEntry *window_main_menu_entry) {
    if (menu_window != NULL) {
        menu_window->pop_level();
        menu_window->clear_menu_flags();
        populate_menu(window_main_menu_entry);
    }
}

void TWindowMainMenu::update_submenu() {
    if (menu_window != NULL) {
        menu_window->park_selection();
        menu_window->update_scaled_position();
    }
    if (is_split_screen()) {
        update_trade_submenu();
    }
}

void TWindowMainMenu::update_trade_submenu() {
    if (menu_window != NULL) {
        menu_window->request_close();
    }
}

void TWindowMainMenu::show_child_window() {
    if (menu_window != NULL) {
        menu_window->request_show();
        menu_window->update_scaled_position();
    }
}

void TWindowMainMenu::create_submenu(u32 id) {
    menu_flags |= 4;
    destroy_submenu();
    reset_depth_base();
    switch (id) {
    case MAIN_MENU_ITEM_STATUS:
        this->submenu = new TWindowSubStatus(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_ACTION_PALETTE:
    case MAIN_MENU_ITEM_ACTION_PALETTE_DISABLED:
        this->submenu = new TWindowSubCustom(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_EQUIP:
    case MAIN_MENU_ITEM_EQUIP_DISABLED:
        this->submenu = new TWindowSubEquip(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_ITEM:
        this->submenu = new TWindowSubItem(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_MAG:
    case MAIN_MENU_ITEM_MAG_DISABLED:
        this->submenu = new TWindowSubMag(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_TRADE:
    case MAIN_MENU_ITEM_TRADE_DISABLED:
    case MAIN_MENU_ITEM_TRADE_OFFLINE:
        submenu = new TWindowSubTrade(this, client_index);
        return;
    case MAIN_MENU_ITEM_TRADE_MAIN:
        submenu = new TWindowSubTradeMain(this, client_index);
        return;
    case MAIN_MENU_ITEM_TRADE_MESSAGE:
        submenu = new TWindowSubTradeMessage(this, client_index);
        return;
    case MAIN_MENU_ITEM_AREA_MAP:
    case MAIN_MENU_ITEM_AREA_MAP_DISABLED:
        this->submenu = new TWindowSubAreaMap(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_QUEST:
    case MAIN_MENU_ITEM_QUEST_DISABLED:
        this->submenu = new TWindowSubQuestBoard(this, client_index);
        return;
    case MAIN_MENU_ITEM_TECHNIQUE:
    case MAIN_MENU_ITEM_TECHNIQUE_DISABLED:
        this->submenu = new TWindowSubTechnique(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_SYMBOL_CHAT:
        this->submenu = new TWindowSubSymbolChat(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_GUILD_CARD:
        this->submenu = new TWindowSubComCard(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_LOG:
        this->submenu = new TWindowSubLog(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_OPTION:
        this->submenu = new TWindowSubOption(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_SIMPLE_MAIL:
    case MAIN_MENU_ITEM_SIMPLE_MAIL_DISABLED:
        this->submenu = new TWindowSubShortMail(this, client_index);
        return;
    case MAIN_MENU_ITEM_INFORMATION_BOARD:
        this->submenu = new TWindowSubInformationBoard(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_SHORTCUT:
        this->submenu = new TWindowSubShortCut(this, this->client_index);
        return;
    case MAIN_MENU_ITEM_QUIT:
    case MAIN_MENU_ITEM_QUIT_ONLINE:
        this->submenu = new TWindowSubGameEnd(this, this->client_index);
    default:
        return;
    }
}

void TWindowMainMenu1P::create_char_select_slot() {
    destroy_submenu();
    reset_depth_base();
    this->submenu = new TWindowSubStatusSimple(this, client_index);
}

void TWindowMainMenu::destroy_submenu() {
    if (submenu != NULL) {
        submenu->queue_destruction();
        submenu = NULL;
    }
}

void TWindowMainMenu::update_description_text(s32 id) {
    if ((s32)description_item_id != id) {
        description_item_id = id;
        if (help_window == NULL) {
            const NJS_POINT2 *tmp = get_window_layout_position(27);
            help_window = TWindowMessage::create(tmp, main_menu_help_message_size, 1, this->client_index);
            help_window->set_depth(49999.0f);
            call_if_split_screen(help_window, this->client_index);
        }
        help_window->append_line(select_main_menu_item_10(id), 0x80);
    }
}

void TWindowMainMenu::close_child_window() {
    if (help_window != NULL) {
        this->help_window->close();
        help_window = NULL;
    }
}

void TWindowMainMenu::toggle_help_window() {
    toggle_help_window_on_button(help_window, this->client_index);
}

s32 TWindowMainMenu::filter_menu_entry(s16 *id, s32 *enabled) {
    TObjPlayer *player = get_player_by_client_id(this->client_index);
    disp_data_part2 *p;
    s32 area;
    if (player == NULL) {
        return 0;
    }
    p = &player->appearance;
    if (p == NULL) {
        return 0;
    }
    *enabled = 1;
    area = get_current_floor_area();
    switch (*id) {
    case MAIN_MENU_ITEM_ACTION_PALETTE:
    case MAIN_MENU_ITEM_EQUIP:
    case MAIN_MENU_ITEM_MAG:
        if (area == AREA_LOBBY) {
            *enabled = 0;
        }
        break;
    case MAIN_MENU_ITEM_TRADE:
        if (get_main_phase() != MAIN_PHASE_ONLINE) {
            *id += 1;
            *enabled = 0;
        } else if (!is_trade_range_bit_set(local_client_id)) {
            *enabled = 0;
        }
        break;
    case MAIN_MENU_ITEM_QUEST:
        if (is_quest_active() != 1) {
            *enabled = 0;
        }
        break;
    case MAIN_MENU_ITEM_TECHNIQUE:
        if (p->class_flags & CLASS_FLAG_ANDROID) {
            return 0;
        }
        if (area == AREA_LOBBY || area == AREA_PIONEER2_EP1 || area == AREA_PIONEER2_EP2) {
            *id = MAIN_MENU_ITEM_TECHNIQUE_DISABLED;
        }
        break;
    case MAIN_MENU_ITEM_AREA_MAP:
        if (area == AREA_LOBBY || area == AREA_PIONEER2_EP1 || area == AREA_PIONEER2_EP2) {
            *enabled = 0;
        }
        break;
    case MAIN_MENU_ITEM_SIMPLE_MAIL:
        if (get_main_phase() != MAIN_PHASE_ONLINE && get_short_mail_entry_count() <= 0) {
            *enabled = 0;
        }
        break;
    case MAIN_MENU_ITEM_QUIT:
        if (get_main_phase() == MAIN_PHASE_ONLINE) {
            *id = MAIN_MENU_ITEM_QUIT_ONLINE;
        }
        break;
    }
    if (*enabled == 0) {
        *id += 1;
    }
    return 1;
}

void TWindowMainMenu::restore_cursor_position() {
    if (get_cursor_position_option(client_index)) {
        selected_slot = 0;
        return;
    }
    update_selection_value();
}

void TWindowMainMenu::update_selection_value() {
    MainMenuSlotState *e = &slots[submenu_depth];
    if (e->entries != active_entries) {
        selected_slot = 0;
    } else {
        selected_slot = e->first;
    }
}

void TWindowMainMenu::add_menu_entry(s16 id) {
    MainMenuSlotState *e = &slots[submenu_depth];
    e->first = selected_slot;
    e->second = id;
    e->entries = active_entries;
}

void TWindowMainMenu::load_submenu_entries() {
    MainMenuSlotState *e = &slots[submenu_depth];
    active_entries = e->entries;
}

void TWindowMainMenu::open(TWindowMainMenuEntry *entries) {
    TObjPlayer *player;

    player = get_player_by_client_id(this->client_index);
    if (player != 0) {
        menu_flags |= 1;
        active_entries = entries;
        submenu_depth = 0;
        restore_cursor_position();
        populate_menu(active_entries);
        player->reset_equip_slots();
    }
}

void TWindowMainMenu::close_and_clear_flags() {
    TObjPlayer *player;

    menu_flags &= ~5;
    close_child_window();
    destroy_submenu();
    close();
    if ((player = get_player_by_client_id(this->client_index)) != NULL) {
        player->init_parts();
    }
}

s32 TWindowMainMenu::close_active_submenu() {
    menu_flags &= ~0x4;
    destroy_submenu();
    if (active_entries == NULL) {
        this->close_main_menu();
        return 0;
    }
    description_item_id = MAIN_MENU_ITEM_NONE;
    load_submenu_entries();
    update_selection_value();
    close_submenu(active_entries);
    return 1;
}

void TWindowMainMenu::try_open_battle_menu(s16 key) {
    s32 enabled;
    s16 id;
    TObjPlayer *player;

    id = key;
    player = get_player_by_client_id(this->client_index);
    if (player == 0) {
        return;
    }
    if (menu_flags & 1) {
        return;
    }
    if (filter_menu_entry(&id, &enabled) == 0) {
        return;
    }
    if (enabled == 0) {
        return;
    }
    menu_flags |= 1;
    active_entries = 0;
    open_menu_with_entry(id);
    this->create_submenu(id);
    player->reset_equip_slots();
    this->on_menu_opened();
}

void TWindowMainMenu::replace_submenu(s16 id) {
    destroy_submenu();
    create_submenu(id);
}

void TWindowMainMenu::reset_depth_base() {
    depth_base = 50300.0f;
}

f32 get_main_menu_layer_depth(TWindowMainMenu *parent, u32 layer) {
    return parent->depth_base - (f32)layer;
}

void equip_window_stub(void *, s32) {}

void call_if_split_screen(TWindowBase *window, s32 client_id) {
    if (is_split_screen() && (window != NULL)) {
        window->hide_window();
    }
}

void toggle_help_window_on_button(TWindowBase *window, s32 client_index) {
    if (!is_split_screen()) {
        return;
    }
    if (window == NULL) {
        return;
    }
    if (!test_pressed_buttons_with_cstick(&controller_input_state.controllers[is_player_input_active(client_index)],
                                          BUTTON_X)) {
        return;
    }
    if (window->is_closed()) {
        window->request_show();
        return;
    }
    window->request_close();
}
