#include "pso/system/TScreenFadeOut.h"
#include "types.h"
#include "pso/npc/TNpcPlayer.h"
#include "pso/player/LocalClientId.h"
#include "pso/network/TLobby.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/TWindowReturnCity.h"
#include "pso/ui/window/TWindowMessageYesNo.h"

#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/object/warp/TObjAreaWarpQuest.h"
#include "pso/system/task/TObject.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/ui/keyboard/SystemBootInit.h"

#include "pso/player/PlayerSlots.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/npc/NpcPartnerControl.h"

const char *TWindowReturnCity::class_name = "TWindowReturnCity";

int TWindowReturnCity::client_scan_index;

void TWindowCtrl::set_return_city_open() {
    if (TWindowCtrl::instance != NULL) {
        TWindowCtrl::instance->flags |= 0x20;
    }
}

void TWindowCtrl::clear_return_city_open() {
    if (TWindowCtrl::instance != NULL) {
        TWindowCtrl::instance->flags &= ~0x20;
    }
}

void reset_return_city_scan_on_floor_load(void) {
    TWindowReturnCity::client_scan_index = 4;
}

void return_city_on_floor_free(void) {}

TWindowReturnCity::TWindowReturnCity(TObject *parent, s32 client) : TObject(parent) {
    m_name = class_name;
    this->client = client;
    yes_no_window = TWindowMessageYesNo::create(this, this->client, 0, 0);
    yes_no_window->open_yes_no_prompt_with_text(
        TWindowSubStatusDisp::get_message_10(TEXT_MENU_RETURN_TO_PIONEER_2_PROMPT), get_window_layout_position(35),
        206.0f);
    yes_no_window->set_menu_selected_index(1);
    TWindowCtrl::hide_client_lock_on_window(this->client);
    TWindowCtrl::set_close_flag();
    TWindowCtrl::set_return_city_open();
    state = RETURN_CITY_STATE_INIT;
}

TWindowReturnCity::~TWindowReturnCity() {
    if (yes_no_window != NULL) {
        yes_no_window->close();
        yes_no_window = NULL;
    }
}

void return_to_city_after_defeat(TObject *);

void TWindowReturnCity::run_task() {
    s32 selected_value;
    if (TLobby::connection_lost != 1) {
        switch (state) {
        case RETURN_CITY_STATE_DONE:
            break;
        case RETURN_CITY_STATE_INIT:
            state = RETURN_CITY_STATE_PROMPT;
        case RETURN_CITY_STATE_PROMPT:
            if ((query_battle_state() == 0) || ((s32)TWindowReturnCity::client_scan_index != 4)) {
                TWindowCtrl::clear_return_city_open();
                TWindowCtrl::show_client_lock_on_window(client);
                TWindowCtrl::clear_flag_2();
                queue_destruction();
                state = RETURN_CITY_STATE_DONE;
                return;
            }
            if (yes_no_window->is_cancelled()) {
                TWindowCtrl::clear_return_city_open();
                TWindowCtrl::show_client_lock_on_window(client);
                TWindowCtrl::clear_flag_2();
                queue_destruction();
                state = RETURN_CITY_STATE_DONE;
                return;
            }
            if (yes_no_window->is_child_visible()) {
                selected_value = yes_no_window->get_selected_value();
                if (selected_value == 0) {
                    TWindowReturnCity::client_scan_index = client;
                    new TScreenFadeOut(tl_00, return_to_city_after_defeat);
                    state = RETURN_CITY_STATE_DONE;
                }
                if (selected_value == 1) {
                    TWindowCtrl::clear_return_city_open();
                    TWindowCtrl::show_client_lock_on_window(client);
                    TWindowCtrl::clear_flag_2();
                    queue_destruction();
                    state = RETURN_CITY_STATE_DONE;
                }
            }
            break;
        }
    }
}

void TWindowReturnCity::render() {}

s32 TWindowReturnCity::query_battle_state() {
    TObjPlayer *player = get_player_by_client_id(client);
    if (player == NULL) {
        return 0;
    }
    return player->is_actor_dead();
}

void return_to_city_after_defeat(TObject *) {
    if ((TLobby::connection_lost != 1) && ((s32)TWindowReturnCity::client_scan_index < 4)) {
        TObjPlayer *player = get_player_by_client_id(TWindowReturnCity::client_scan_index);
        if (player != NULL) {
            player->prepare_hospital_return();
        }
        floor_transition_state.set_next_floor(0, (int)(get_floor_map_terrain(0)));
        mark_area_change_pending();
        send_inter_level_warp_all(floor_transition_state.get_next_floor());
        TWindowReturnCity::client_scan_index = 4;
    }
}
