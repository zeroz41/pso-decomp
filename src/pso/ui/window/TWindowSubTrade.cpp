#include "pso/system/SoundEffect.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TextBuilder.h"
#include "types.h"
#include "pso/player/PlayerCommands.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/object/base/TObjChara.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/ControllerInput.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/system/ControllerInputState.h"
#include "pso/system/TextGroup.h"
class TChCrTagPlBack;
#include "pso/ui/window/TWindowSubTrade.h"
#include "pso/network/TLobby.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"

#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/network/TradeSession.h"

#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/network/client_id.h"

const char *TWindowSubTrade::class_name = "TWindowSubTrade"; // TWindowSubTrade::class_name
// Player message window position (x, y).
extern const f32 trade_message_window_size[2] = { 384.0f, 120.0f };
TWindowSubComCardList *create_trade_partner_menu(TWindowSubTrade *);

TWindowSubTrade::TWindowSubTrade(TWindowMainMenu *parent, s32 client) : TObject(parent) {
    this->m_name = TWindowSubTrade::class_name;
    parent_menu = parent;
    client_id = client;
    this->selected_player = 4;
    this->m_player_list = NULL;
    this->m_message_window = NULL;
    this->m_confirm_prompt = NULL;
    claim_trade_sub_window(this);
    this->state = SUB_TRADE_STATE_INIT;
}

TWindowSubTrade::~TWindowSubTrade() {
    release_trade_sub_window(this);
    check_flags_and_proceed();
    if (this->m_confirm_prompt != NULL) {
        this->m_confirm_prompt->close();
        this->m_confirm_prompt = NULL;
    }
    if (this->m_message_window != NULL) {
        m_message_window->close();
        this->m_message_window = NULL;
    }
    if (this->m_player_list != NULL) {
        m_player_list->close();
        this->m_player_list = NULL;
    }
}

void TWindowSubTrade::run_task() {
    s32 controller_index;
    controller_index = is_player_input_active((this->client_id));
    switch (this->state) {
    case SUB_TRADE_STATE_INIT:
    case SUB_TRADE_STATE_OPEN_PLAYER_LIST:
        if (this->m_confirm_prompt != NULL) {
            this->m_confirm_prompt->close();
            this->m_confirm_prompt = NULL;
        }
        if (this->m_message_window != NULL) {
            m_message_window->close();
            this->m_message_window = NULL;
        }
        if (this->m_player_list == NULL) {
            m_player_list = create_trade_partner_menu(this);
        }
        m_player_list->clear_flag_and_release();
        this->state = SUB_TRADE_STATE_PLAYER_LIST;
    case SUB_TRADE_STATE_PLAYER_LIST:
        if (this->m_player_list->is_cancelled()) {
            parent_menu->on_submenu_closed();
            this->state = SUB_TRADE_STATE_CLOSED;
        } else if (m_player_list->is_decided()) {
            this->state = SUB_TRADE_STATE_OPEN_CONFIRM_PROMPT;
        }
        break;
    case SUB_TRADE_STATE_OPEN_CONFIRM_PROMPT:
        if (this->m_player_list != NULL) {
            this->selected_player = m_player_list->get_selected_value();
        }
        if (this->m_confirm_prompt == NULL) {
            this->m_confirm_prompt = this->open_trade_confirm_prompt(this->selected_player);
        }
        this->state = SUB_TRADE_STATE_CONFIRM_PROMPT;
    case SUB_TRADE_STATE_CONFIRM_PROMPT:
        if (this->m_confirm_prompt->is_cancelled()) {
            this->state = SUB_TRADE_STATE_OPEN_PLAYER_LIST;
        } else if (m_confirm_prompt->is_child_visible()) {
            if (this->m_confirm_prompt->get_selected_value() == 0) {
                this->state = SUB_TRADE_STATE_SEND_TRADE_PROPOSAL;
            } else {
                this->state = SUB_TRADE_STATE_OPEN_PLAYER_LIST;
            }
        }
        break;
    case SUB_TRADE_STATE_SEND_TRADE_PROPOSAL:
        if (this->m_confirm_prompt != NULL) {
            this->m_confirm_prompt->close();
            this->m_confirm_prompt = NULL;
        }
        if (this->m_message_window == NULL) {
            this->m_message_window = this->open_player_message_window(
                this->selected_player, TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_PROPOSAL_SENT));
        }
        send_6xA6_modify_trade_proposal((this->selected_player));
        this->state = SUB_TRADE_STATE_PROPOSAL_SENT;
    case SUB_TRADE_STATE_PROPOSAL_SENT:
        if (test_pressed_buttons_packed(&controller_input_state.controllers[controller_index], BUTTON_B) ||
            test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
            play_sound_effect(0x52F16, 0, 0, 0);
            cancel_trade();
            this->state = SUB_TRADE_STATE_OPEN_PLAYER_LIST;
        }
        break;
    case SUB_TRADE_STATE_CLOSED:
        break;
    }
}

void TWindowSubTrade::render() {}

// The caller passes its TWindowSubTrade in r3; the body never reads it.
TWindowSubComCardList *create_trade_partner_menu(TWindowSubTrade *) {
    s32 i;
    TObjPlayer *player;
    TWindowSubComCardList *list;

    list = (TWindowSubComCardList *)create_titled_window_menu_default(
        get_window_layout_position(90), 4, (TWindowSubStatusDisp::get_message_10(TEXT_MENU_TO_TITLE)));
    for (i = 0; i < 4; i++) {
        if (i == local_client_id) {
            continue;
        }
        player = get_player_by_client_id(i);
        if (player == NULL) {
            continue;
        }
        if (player->is_script_controlled()) {
            continue;
        }
        if (player->obj_isState3_324()) {
            continue;
        }
        if (is_trade_range_bit_set(i)) {
            list->add_text_entry(player->get_name(), 7, i);
        } else {
            add_gray_text_entry(list, (const char *)(player->get_name()), 7, i);
        }
    }
    if (list->get_entry_count() <= 0) {
        add_gray_text_entry(list, (const char *)(TWindowSubStatusDisp::get_message_10(TEXT_MENU_NO_PLAYER)), 7, 0);
    }
    list->set_flag70_bit10();
    list->set_scroll_target(224.0f, 88.0f);
    return list;
}

TWindowMessage *TWindowSubTrade::open_player_message_window(s32 player, const char *message) {
    TWindowMessage *window;
    TObjPlayer *p = get_player_by_client_id(player);
    text_builder_reset();
    if (p != NULL) {
        text_builder_append(p->get_name());
    }
    text_builder_append(message);
    window = TWindowMessage::create(get_window_layout_position(91), trade_message_window_size, 1, this->client_id);
    window->append_line(get_shared_text_buffer(), 0x82);
    return window;
}

TWindowMessageYesNo *TWindowSubTrade::open_trade_confirm_prompt(s32 client) {
    TWindowMessageYesNo *prompt;
    TObjPlayer *player = get_player_by_client_id(client);
    text_builder_reset();
    if (player != NULL) {
        text_builder_append(player->get_name());
    }
    text_builder_append(TWindowSubStatusDisp::get_message_10(TEXT_MENU_TRADE_PROPOSE_PROMPT));
    prompt = (TWindowMessageYesNo *)TWindowMessageYesNo::create(this, client_id, NULL, NULL);
    open_yes_no_prompt(prompt, (TWindowSubStatusDisp::get_message_10(TEXT_MENU_CONFIRM_TITLE)),
                       (get_shared_text_buffer()), get_window_layout_position(91), 384.0f);
    prompt->set_menu_selected_index(1);
    prompt->set_choice_menu_flag70_bit10();
    return prompt;
}

void TWindowSubTrade::finish() {
    parent_menu->on_submenu_closed();
    state = SUB_TRADE_STATE_CLOSED;
}
