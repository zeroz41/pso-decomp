#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/TextBuilder.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TWindowGetComCard.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/ui/window/TWindowMessagePage.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowFukidasi.h"
#include "pso/ui/window/WindowTextEntry.h"

#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/network/TLobby.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/system/task/TObject.h"
#include "pso/system/ControllerInput.h"
#include "pso/player/TObjPlayer.h"
#include "pso/enemy/BattleParamTables.h"

#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include "pso/system/SoundEffect.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/WindowTextEntry.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "pso/system/ControllerInputState.h"

const char *TWindowGetComCard::class_name = "TWindowGetComCard";
__declspec(section ".data") NJS_POINT2 TWindowGetComCard::window_rect = { 152.0f, 370.0f };

TWindowGetComCard::TWindowGetComCard(TObject *parent) : TObject(parent) {
    TObjPlayer *player;
    static const f32 pos[2] = { 10.0f, 277.0f };
    static const f32 size[3] = { 264.0f, 104.0f, 0.0f };
    m_name = class_name;
    message = TWindowMessage::create((const NJS_POINT2 *)pos, size, 1);
    confirmation = NULL;
    if (TWindowSubComCard::init_com_card() != 0) {
        GuildCardEntry *card = get_received_guild_card_tags();
        text_builder_reset();
        text_builder_append(card->get_name());
        text_builder_append(
            static_cast<const char *>(TWindowSubStatusDisp::get_message_10(TEXT_MENU_RECEIVE_GUILD_CARD_PROMPT)));
        message->append_line((get_shared_text_buffer()), 2);
        timer = 0;
    } else {
        message->append_line((TWindowSubStatusDisp::get_message_10(TEXT_MENU_GUILD_CARD_INVENTORY_FULL)), 0);
        timer = 900;
    }
    if ((player = get_player_by_client_id(local_client_id)) != NULL) {
        player->reset_equip_slots();
    }
    TWindowCtrl::disable_client_main_menu(local_client_id);
    TWindowCtrl::hide_client_lock_on_window((local_client_id));
    state = GET_COM_CARD_STATE_START;
}

TWindowGetComCard::~TWindowGetComCard() {
    TObjPlayer *player;
    if (confirmation != NULL) {
        confirmation->close();
        confirmation = NULL;
    }
    if (message != NULL) {
        message->close();
        message = NULL;
    }
    TWindowCtrl::show_client_lock_on_window(local_client_id);
    TWindowCtrl::enable_client_main_menu(local_client_id);
    if (!TWindowCtrl::is_chat_window_in_use() && ((player = get_player_by_client_id(local_client_id)) != NULL)) {
        player->init_parts();
    }
}

void TWindowGetComCard::run_task() {
    s32 port = is_player_input_active(local_client_id);
    switch (state) {
    case GET_COM_CARD_STATE_START:
    case GET_COM_CARD_STATE_REVEAL_MESSAGE:
        if (((TWindowMessagePage *)(message))->is_message_window_ready()) {
            state = GET_COM_CARD_STATE_OPEN_CONFIRMATION;
        }
        if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_A)) {
            message->complete_reveal();
            state = GET_COM_CARD_STATE_OPEN_CONFIRMATION;
        }
        break;
    case GET_COM_CARD_STATE_OPEN_CONFIRMATION:
        if (timer != 0) {
            state = GET_COM_CARD_STATE_INVENTORY_FULL;
            break;
        }
        if (confirmation == 0) {
            confirmation = init_shop_judgment_window(&window_rect);
            confirmation->set_flag70_bit10();
        }
        confirmation->clear_flag_and_release();
        state = GET_COM_CARD_STATE_CONFIRMATION;
    case GET_COM_CARD_STATE_CONFIRMATION:
        if (confirmation->is_cancelled()) {
            remove_first_received_card();
            queue_destruction();
            state = GET_COM_CARD_STATE_DONE;
        } else if (confirmation->is_decided()) {
            s32 r = confirmation->get_selected_value();
            if (r == 0) {
                state = GET_COM_CARD_STATE_LOAD_CARD;
            }
            if (r == 1) {
                remove_first_received_card();
                queue_destruction();
                state = GET_COM_CARD_STATE_DONE;
            }
        }
        break;
    case GET_COM_CARD_STATE_LOAD_CARD:
        if (get_card_load_sequence_state() == CARD_LOAD_SEQUENCE_IDLE) {
            TWindowSubComCard::start_player_data_load(get_received_guild_card_tags());
            remove_first_received_card();
            queue_destruction();
            state = GET_COM_CARD_STATE_DONE;
        } else if (test_pressed_buttons_packed(&controller_input_state.controllers[port], BUTTON_B) ||
                   test_controller_flag_4c_color(&controller_input_state.keyboard, BUTTON_B)) {
            play_sound_effect(0x52F16, 0, 0, 0);
            state = GET_COM_CARD_STATE_OPEN_CONFIRMATION;
        }
        break;
    case GET_COM_CARD_STATE_INVENTORY_FULL:
        if (timer-- <= 0 || test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_A)) {
            remove_first_received_card();
            queue_destruction();
            state = GET_COM_CARD_STATE_DONE;
        }
        break;
    case GET_COM_CARD_STATE_DONE:
        break;
    }
}

void TWindowGetComCard::render() {}

int WindowTextEntry::is_fully_shown() {
    return flags & 0x10;
}

int TWindowFukidasi::is_balloon_visible() {
    return (this->balloon_flags >> 5) & 0x1;
}

void TWindowFukidasi::clear_flag() {
    this->balloon_flags &= 0xfffffffb;
}

int TWindowFukidasi::is_active() {
    return (this->balloon_flags >> 2) & 0x1;
}

void TWindowFukidasi::clear_flag_20() {
    this->balloon_flags &= 0xffffffdf;
}

int TWindowFukidasi::is_flag_set() {
    return this->balloon_flags & 0x1;
}

void TWindowFukidasi::set_balloon_visible() {
    this->balloon_flags |= 0x20;
}

void TWindowFukidasi::set_flag() {
    this->balloon_flags |= 0x1;
}

void TWindowFukidasi::clear_visible_flag() {
    this->balloon_flags &= 0xfe;
}

void TWindowFukidasi::set_active() {
    balloon_flags |= 0x4;
}
