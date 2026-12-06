#include "types.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/PlayerAttackKind.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowHelpItem.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/chat/SymbolChatCommand.h"
#include "pso/ui/window/HelpWindowToggle.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TCustomizeMenuCtrl.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowSubCustomEquip.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubCustomSelect.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/ui/Language.h"
#include "pso/system/task/TObject.h"
#include "pso/weapon/WeaponSpecialSelection.h"
#include "pso/player/PlayerSlots.h"
#include "pso/technique/TechniqueId.h"
#include "pso/technique/TechniqueParams.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/ui/window/TWindowActionPalette.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/object/base/EntityId.h"

extern "C" {
extern const f32 customize_help_window_size[2] = { 190.0f, 168.0f };
}

int TWindowSubCustomSelect::is_cancelled() {
    return this->state_flags & 0x2;
}

int TWindowSubCustomSelect::is_active() {
    return this->state_flags & 0x1;
}

TCustomizeMenuCtrl::TCustomizeMenuCtrl(TWindowMainMenu *parent, s32 client) : TObject(parent) {
    main_menu = parent;
    client_id = client;
    custom_equip = new TWindowSubCustomEquip(client_id);
    custom_equip->set_depth(get_main_menu_layer_depth((u8 *)main_menu, 0));
    help_window = TWindowMessage::create(get_window_layout_position(17), customize_help_window_size, 1, client_id);
    help_window->set_depth(get_main_menu_layer_depth((u8 *)main_menu, 2));
    call_if_split_screen(help_window, client_id);
    custom_select = NULL;
    help_kind = ACTION_PALETTE_MODE_NONE;
    help_id = 0;
    state = CUSTOMIZE_MENU_STATE_INIT;
}

TCustomizeMenuCtrl::~TCustomizeMenuCtrl() {
    if (custom_select != NULL) {
        custom_select->close();
        custom_select = NULL;
    }
    if (help_window != NULL) {
        help_window->close();
        help_window = NULL;
    }
    if (custom_equip != NULL) {
        custom_equip->close();
        custom_equip = NULL;
    }
}

void TCustomizeMenuCtrl::run_task() {
    PaletteAction ev;
    switch (state) {
    case CUSTOMIZE_MENU_STATE_INIT:
    case CUSTOMIZE_MENU_STATE_CLOSE_SELECT:
        if (custom_select != NULL) {
            custom_select->close();
            custom_select = NULL;
        }
        this->custom_equip->clear_flag_and_set_entry_state();
        state = CUSTOMIZE_MENU_STATE_EQUIP_LIST;
    case CUSTOMIZE_MENU_STATE_EQUIP_LIST:
        this->custom_equip->get_cursor_pos(&ev);
        update_customize_help_text(&ev);
        if (is_custom_equip_cancelled(this->custom_equip)) {
            main_menu->on_submenu_closed();
            state = CUSTOMIZE_MENU_STATE_CLOSED;
        } else if (this->custom_equip->is_selected()) {
            state = CUSTOMIZE_MENU_STATE_OPEN_SELECT;
        }
        break;
    case CUSTOMIZE_MENU_STATE_OPEN_SELECT:
        custom_select = new TWindowSubCustomSelect(client_id);
        custom_select->set_depth(get_main_menu_layer_depth((u8 *)main_menu, 1));
        state = CUSTOMIZE_MENU_STATE_SELECT;
    case CUSTOMIZE_MENU_STATE_SELECT:
        update_customize_help_text(custom_select->get_selected_action());
        if (custom_select->is_cancelled()) {
            state = CUSTOMIZE_MENU_STATE_CLOSE_SELECT;
        }
        if (custom_select->is_active()) {
            PaletteAction *e = const_cast<PaletteAction *>(custom_select->get_selected_action());
            this->custom_equip->toggle_action_binding(e);
            state = CUSTOMIZE_MENU_STATE_CLOSE_SELECT;
        }
        break;
    case CUSTOMIZE_MENU_STATE_CLOSED:
        break;
    }
}

void TCustomizeMenuCtrl::render() {}

void TCustomizeMenuCtrl::update_customize_help_text(const PaletteAction *ev) {
    TObjPlayer *pl;
    s32 lvl;
    toggle_help_window_on_button(help_window, client_id);
    if (ev == NULL) {
        return;
    }
    pl = get_player_by_client_id(client_id);
    if (pl == NULL) {
        return;
    }
    if (help_id == ev->slot && help_kind == ev->mode) {
        return;
    }
    help_kind = ev->mode;
    help_id = ev->slot;
    text_builder_reset();
    switch (ev->mode) {
    case ACTION_PALETTE_MODE_NONE:
        break;
    case ACTION_PALETTE_MODE_ATTACK:
        if (ev->slot == PLAYER_ATTACK_KIND_SPECIAL) {
            TItem *weapon = pl->get_equipped_weapon();
            if (weapon == NULL || weapon_has_extra_attack((TItemWeapon *)weapon) != 1) {
                break;
            }
        }
        text_builder_append(get_help_text_string(ev->slot + TEXT_HELP_ATTACK));
        break;
    case ACTION_PALETTE_MODE_TECHNIQUE:
        if (TObjPlayer::validate_and_clear_slot(&pl->technique_state, ev->slot) != 0) {
            break;
        }
        text_builder_append(get_technique_name(ev->slot));
        if (ev->slot != TECHNIQUE_REVERSER && ev->slot != TECHNIQUE_RYUKER) {
            lvl = pl->technique_state.get_cast_technique_level(ev->slot);
            if (current_language != LANGUAGE_JAPANESE) {
                append_text_space();
            }
            text_builder_append(get_help_text_string(TEXT_HELP_LV));
            text_builder_append_int(lvl + 1);
        }
        text_builder_append(get_help_text_string(TEXT_HELP_REQUIRED_TP));
        text_builder_append_int(calc_technique_parameters(ev->slot, lvl, NO_ENTITY_ID)->tp_cost);
        text_builder_append(get_help_text_string(ev->slot));
        break;
    case ACTION_PALETTE_MODE_ITEM:
        if (get_palette_consumable_count(ev->slot, client_id) == -1) {
            break;
        }
        text_builder_append(get_help_text_string(ev->slot + TEXT_HELP_MONOMATE));
        break;
    case ACTION_PALETTE_MODE_CURSOR_ACTION:
        break;
    }
    help_window->append_line(get_shared_text_buffer(), 0x82);
}
