#include "pso/system/TScreenFadeOut.h"
#include "types.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/TWindowSubGameEnd.h"
#include "pso/ui/window/TWindowMainMenu.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowMessageYesNo.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/system/task/TMainTask.h"

#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/ui/chat/TWindowSubShortMail.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/window/TWindowSubStatusDisp.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC_CardSequence.h"
#include "pso/ui/window/WindowLayout.h"

const char *TWindowSubGameEnd::class_name = "TWindowSubGameEnd";
int window_sub_game_end_active_flag;

void clear_game_end_window_on_floor_load(void) {
    window_sub_game_end_active_flag = 0;
}

void clear_game_end_window_on_floor_free(void) {
    window_sub_game_end_active_flag = 0;
}

TWindowSubGameEnd::TWindowSubGameEnd(TWindowMainMenu *parent, s32 client) : TObject(parent) {
    f32 width;
    const char *text;
    m_name = class_name;
    parent_menu = parent;
    this->client = client;
    if (get_main_phase() == MAIN_PHASE_ONLINE) {
        text = TWindowSubStatusDisp::get_message_10(TEXT_MENU_QUIT_GAME_DISCONNECT_PROMPT);
        width = 469.0f;
    } else if (is_split_screen()) {
        text = TWindowSubStatusDisp::get_message_10(TEXT_MENU_QUIT_GAME_PROMPT);
        width = 312.0f;
    } else {
        text = TWindowSubStatusDisp::get_message_10(TEXT_MENU_QUIT_GAME_OVERWRITE_PROMPT);
        width = 469.0f;
    }
    yes_no_window = TWindowMessageYesNo::create(this, this->client, 0, 0);
    yes_no_window->open_yes_no_prompt_with_text(text, get_window_layout_position(23), width);
    yes_no_window->set_menu_selected_index(1);
    yes_no_window->set_choice_menu_flag70_bit10();
    state = SUB_GAME_END_STATE_INIT;
}

TWindowSubGameEnd::~TWindowSubGameEnd() {
    if (yes_no_window != NULL) {
        yes_no_window->close();
        yes_no_window = NULL;
    }
}

void TWindowSubGameEnd::run_task() {
    s32 slot;
    switch (state) {
    case SUB_GAME_END_STATE_INIT:
    case SUB_GAME_END_STATE_PROMPT:
        if (yes_no_window->is_cancelled()) {
            parent_menu->on_submenu_closed();
            return;
        }
        if (yes_no_window->is_child_visible()) {
            slot = yes_no_window->get_selected_value();
            if (slot == 0) {
                if (window_sub_game_end_active_flag != 1) {
                    new TScreenFadeOut(tl_00, init_char_select);
                    TWindowCtrl::lock_client_main_menu(client);
                    TLobby::send_logout();
                    window_sub_game_end_active_flag = 1;
                }
                state = SUB_GAME_END_STATE_LOGGING_OUT;
            }
            if (slot == 1) {
                parent_menu->on_submenu_closed();
            }
        }
        break;
    case SUB_GAME_END_STATE_LOGGING_OUT:
        break;
    }
}

void TWindowSubGameEnd::render() {}

void init_char_select(TObject *) {
    if (is_split_screen()) {
        TAdSinglePlyChrSelectGC::setup_player_battle_ctrls();
        request_main_phase(MAIN_PHASE_MULTI_SAVE);
        return;
    }
    TAdSinglePlyChrSelectGC::init();
    set_queued_main_phase(MAIN_PHASE_TIME_SET);
    request_main_phase(MAIN_PHASE_CHAR_SELECT);
}
