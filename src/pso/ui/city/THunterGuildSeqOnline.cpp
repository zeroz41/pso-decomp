#include "pso/system/TFadeOut.h"
#include "pso/quest/TQuestTask.h"
#include "pso/system/TextGroup.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "types.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/quest/QuestOpcodeHandlers.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/item/shop/TShopGenerator.h"
#include "pso/ui/city/THunterGuildSeqOnline.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/quest/TQuestListOnline.h"
#include "pso/quest/OnlineQuestMenuRecords.h"
#include "pso/quest/OnlineQuestDownloadState.h"
#include "pso/quest/TQuestThread.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/TObjBagWarnWin.h"
#include "pso/ui/city/TShopSequence.h"
#include "pso/system/TMemberCheck.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowMenu.h"
#include <stddef.h>
#include "pso/system/task/TObject.h"
#include "pso/network/TProtocol.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/ui/city/THunterGuildSeqOnlineTask.h"
#include "pso/network/TLobby.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/camera/TCameraCtrl.h"
#include "pso/object/base/TObjBase.h"
#include "pso/quest/QuestActiveFlag.h"
#include "ArrayCount.h"
#include "pso/ui/CounterTextLookup.h"

// Online quest download state, read by TQuestListOnline (THunterGuildSeqOnlineTask.cpp).
OnlineQuestDownloadState quest_list_online_dat_download_state;
OnlineQuestDownloadState quest_list_online_bin_download_state;
// Per-player slot flags, set by each class's ctor and cleared by its dtor
// (same pattern as THunterGuildSeqOffline::instance_table).
s32 hunter_guild_online_server_instance_table[4];
s32 hunter_guild_online_client_instance_table[4];
OnlineQuestMenu *quest_list_online_quest_list_buffer;
OnlineQuestInfo *quest_list_online_selected_quest_info;
int online_quest_bin_download_complete;
int online_quest_dat_download_complete;
TWindowMessage *online_quest_download_window;
TWindowMessage *online_quest_info_window;
TWindowMessage *online_quest_download_barrier_window;
s32 quest_download_active;
s32 quest_download_received_bytes;
s32 quest_download_graph_current_bytes;

// Set by each class's ctor, cleared by its dtor.
THunterGuildSeqOnline_Server *hunter_guild_seq_online_server_instance;
THunterGuildSeqOnline_Client *hunter_guild_seq_online_client_instance;

THunterGuildSeqOnline_Server::THunterGuildSeqOnline_Server(TObject *parent, TObjPlayer *player)
    : TShopSequence(parent) {
    m_name = hunter_guild_seq_online_server_name;
    state = HUNTER_GUILD_ONLINE_RESTORE_PLAYER_STATE;
    this->player = player;
    counter_camera = NULL;
    exit_action = HUNTER_GUILD_ONLINE_EXIT_CLOSE;
    choice_menu = NULL;
    quest_thread = NULL;
    message_pending = 1;
    hunter_guild_online_server_instance_table[get_split_screen_slot()] = 1;
    hunter_guild_seq_online_server_instance = this;
}

THunterGuildSeqOnline_Server::~THunterGuildSeqOnline_Server() {
    if (counter_camera != NULL) {
        counter_camera->queue_destruction();
        counter_camera = NULL;
    }
    close_message_window();
    if (choice_menu != NULL) {
        choice_menu->close();
        choice_menu = NULL;
    }
    hunter_guild_online_server_instance_table[get_split_screen_slot()] = 0;
    hunter_guild_seq_online_server_instance = NULL;
}

void zero_four_slots() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(hunter_guild_online_server_instance_table); i++) {
        hunter_guild_online_server_instance_table[i] = 0;
    }
}

void clear_slot_flags() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(hunter_guild_online_server_instance_table); i++) {
        hunter_guild_online_server_instance_table[i] = 0;
    }
}

void THunterGuildSeqOnline_Server::update_state() {
    switch (state) {
    case HUNTER_GUILD_ONLINE_RESTORE_PLAYER_STATE:
        restore_player_state();
        break;
    case HUNTER_GUILD_ONLINE_OPEN_GREETING:
        init_window();
        break;
    case HUNTER_GUILD_ONLINE_PARTY_CHECK:
        handle_party_check();
        break;
    case HUNTER_GUILD_ONLINE_OPEN_QUEST_LIST:
        open_quest_list();
        break;
    case HUNTER_GUILD_ONLINE_QUEST_SUCCESS_ACK:
        handle_quest_success_ack();
        break;
    case HUNTER_GUILD_ONLINE_QUEST_FAILURE_ACK:
        handle_quest_failure_ack();
        break;
    case HUNTER_GUILD_ONLINE_OPEN_CANCEL_CHOICE:
        create_judgment_item_window();
        break;
    case HUNTER_GUILD_ONLINE_CANCEL_CHOICE:
        handle_judgment_choice();
        break;
    case HUNTER_GUILD_ONLINE_QUEST_LIST_CANCELLED:
        set_state(HUNTER_GUILD_ONLINE_CLOSE);
        break;
    case HUNTER_GUILD_ONLINE_QUEST_LIST_CALLBACK_2C_UNUSED:
        set_state(HUNTER_GUILD_ONLINE_CLOSE);
        break;
    case HUNTER_GUILD_ONLINE_CLOSE:
        close_window();
        break;
    case HUNTER_GUILD_ONLINE_PARTY_NOT_READY_ACK:
        confirm_and_close_if_valid();
        break;
    case HUNTER_GUILD_ONLINE_QUEST_LIST_OPEN:
        return;
    }
}

void THunterGuildSeqOnline_Server::restore_player_state() {
    TShopSequence::restore_player_state();
    counter_camera = set_service_counter_camera(this, 1);
    set_state(HUNTER_GUILD_ONLINE_OPEN_GREETING);
}

void THunterGuildSeqOnline_Server::init_window() {
    NJS_POINT2 window_size;
    window_size.x = 332.0f;
    window_size.y = 80.0f;
    create_message_window(get_window_layout_position(44), &window_size);
    if (!is_quest_active()) {
        new TMemberCheck(this);
    }
    display_guild_message(GUILD_TEXT_WELCOME, 1);
    check_step = HUNTER_GUILD_CHECK_PARTY;
    set_state(HUNTER_GUILD_ONLINE_PARTY_CHECK);
}

void THunterGuildSeqOnline_Server::handle_party_check() {
    if (is_message_ready()) {
        if (is_decide_pressed()) {
            message_pending = 0;
        }
        if (message_pending == 0) {
            switch (check_step) {
            case 3:
                break;
            case HUNTER_GUILD_CHECK_PARTY:
                if (is_quest_active()) {
                    check_step = HUNTER_GUILD_RESOLVE_QUEST;
                    return;
                }
                switch (check_party_gathered()) {
                case PARTY_GATHERED:
                    check_step = HUNTER_GUILD_RESOLVE_QUEST;
                    return;
                case PARTY_NOT_GATHERED:
                    display_guild_message(GUILD_TEXT_WAIT_FOR_MEMBERS, 1);
                    check_step = HUNTER_GUILD_WAIT_FOR_PARTY;
                    return;
                case PARTY_SINGLE_MEMBER:
                    display_guild_message(GUILD_TEXT_LEADER_SELECTED_QUEST, 1);
                    check_step = HUNTER_GUILD_WAIT_FOR_PARTY;
                    return;
                }
                break;
            case HUNTER_GUILD_WAIT_FOR_PARTY:
                if (check_party_gathered() == PARTY_GATHERED) {
                    check_step = HUNTER_GUILD_RESOLVE_QUEST;
                }
                if (is_cancel_pressed()) {
                    display_guild_message(GUILD_TEXT_PARTY_NOT_READY, 1);
                    set_state(HUNTER_GUILD_ONLINE_PARTY_NOT_READY_ACK);
                    return;
                }
                break;
            case HUNTER_GUILD_RESOLVE_QUEST:
                if (is_quest_active()) {
                    if (TQuestThread::get_register(quest_mission_manager, 0xFF) != 0) {
                        display_guild_message(GUILD_TEXT_JOB_COMPLETE_REWARD, 1);
                        if (quest_result_callbacks[QUEST_RESULT_CALLBACK_SUCCESS] != -1) {
                            quest_thread =
                                TQuestThread::create_in_root(quest_result_callbacks[QUEST_RESULT_CALLBACK_SUCCESS]);
                        }
                        set_state(HUNTER_GUILD_ONLINE_QUEST_SUCCESS_ACK);
                        return;
                    }
                    if (TQuestThread::get_register(quest_mission_manager, 0xFD) != 0) {
                        display_guild_message(GUILD_TEXT_MORE_DIFFICULT, 1);
                        if (quest_result_callbacks[QUEST_RESULT_CALLBACK_FAILURE] != -1) {
                            quest_thread =
                                TQuestThread::create_in_root(quest_result_callbacks[QUEST_RESULT_CALLBACK_FAILURE]);
                        }
                        set_state(HUNTER_GUILD_ONLINE_QUEST_FAILURE_ACK);
                        return;
                    }
                    display_guild_message(GUILD_TEXT_WORKING_ON_QUEST, 1);
                    set_state(HUNTER_GUILD_ONLINE_OPEN_CANCEL_CHOICE);
                    return;
                }
                display_guild_message(GUILD_TEXT_RECOMMENDATIONS_REGISTERED, 1);
                check_step = HUNTER_GUILD_CHECK_PARTY;
                set_state(HUNTER_GUILD_ONLINE_OPEN_QUEST_LIST);
                break;
            }
        }
    }
}

void THunterGuildSeqOnline_Server::handle_quest_success_ack() {
    if (quest_thread != NULL) {
        if (quest_thread->all_parents_unqueued_for_destruction()) {
            return;
        }
        quest_thread = NULL;
    }
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        exit_action = HUNTER_GUILD_ONLINE_EXIT_CLEAR_QUEST_SOURCE;
        set_state(HUNTER_GUILD_ONLINE_CLOSE);
    }
}

void THunterGuildSeqOnline_Server::handle_quest_failure_ack() {
    if (quest_thread != NULL) {
        if (quest_thread->all_parents_unqueued_for_destruction() == 1) {
            return;
        }
        quest_thread = NULL;
    }
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        exit_action = HUNTER_GUILD_ONLINE_EXIT_CLEAR_QUEST_SOURCE;
        set_state(HUNTER_GUILD_ONLINE_CLOSE);
    }
}

void THunterGuildSeqOnline_Server::create_judgment_item_window() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        choice_menu = create_yes_no_window(get_window_layout_position(43), player->get_entity_id(), NULL, NULL);
        choice_menu->set_selected_index(1);
        choice_menu->set_position_xy(get_scale(), get_scale());
        display_guild_message(GUILD_TEXT_CANCEL_JOB_CONFIRM, 1);
        set_state(HUNTER_GUILD_ONLINE_CANCEL_CHOICE);
    }
}

void THunterGuildSeqOnline_Server::handle_judgment_choice() {
    if ((choice_menu != NULL) && choice_menu->is_decided()) {
        switch (choice_menu->get_selected_value()) {
        case 0:
            choice_menu->close();
            choice_menu = NULL;
            display_guild_message(GUILD_TEXT_JOB_CANCELLED, 1);
            exit_action = HUNTER_GUILD_ONLINE_EXIT_CLEAR_QUEST_SOURCE;
            if (quest_result_callbacks[QUEST_RESULT_CALLBACK_CANCEL] != -1) {
                quest_thread = TQuestThread::create_in_root(quest_result_callbacks[QUEST_RESULT_CALLBACK_CANCEL]);
            }
            set_state(HUNTER_GUILD_ONLINE_CLOSE);
            break;
        case 1:
            choice_menu->close();
            choice_menu = NULL;
            display_guild_message(GUILD_TEXT_HAPPY_TO_HEAR, 1);
            exit_action = HUNTER_GUILD_ONLINE_EXIT_CLOSE;
            set_state(HUNTER_GUILD_ONLINE_CLOSE);
            break;
        }
    }
    if ((choice_menu != NULL) && choice_menu->is_cancelled()) {
        choice_menu->close();
        choice_menu = NULL;
        display_guild_message(GUILD_TEXT_HAPPY_TO_HEAR, 1);
        exit_action = HUNTER_GUILD_ONLINE_EXIT_CLOSE;
        set_state(HUNTER_GUILD_ONLINE_CLOSE);
    }
}

void THunterGuildSeqOnline_Server::close_window() {
    if (quest_thread != NULL) {
        if (quest_thread->all_parents_unqueued_for_destruction())
            return;
        quest_thread = NULL;
    }
    if (!is_message_ready())
        return;
    switch (exit_action) {
    case HUNTER_GUILD_ONLINE_EXIT_CLOSE:
        if (!is_decide_pressed() && !is_cancel_pressed())
            return;
        if (!is_quest_active()) {
            TLobby::protocol_instance->send_quest_menu_closed();
        }
        TShopSequence::close_window();
        queue_destruction();
        break;
    case HUNTER_GUILD_ONLINE_EXIT_CLEAR_QUEST_SOURCE:
        new TFadeOut(tl_00, end_online_quest);
        set_shop_slot_active(player->get_entity_id());
        TShopSequence::close_window();
        queue_destruction();
        break;
    case HUNTER_GUILD_ONLINE_EXIT_SET_ONLINE_QUEST_SOURCE:
        new TFadeOut(tl_00, start_online_quest);
        set_shop_slot_active(player->get_entity_id());
        TShopSequence::close_window();
        queue_destruction();
        break;
    }
}

void THunterGuildSeqOnline_Server::open_quest_list() {
    TQuestListOnline *l = new TQuestListOnline(tl_05, this, player);
    if (l != 0) {
        display_guild_message(GUILD_TEXT_RECOMMENDATIONS_REGISTERED, 1);
        l->cancelled_callback = on_quest_list_cancelled;
        l->callback2c = on_quest_list_state_10;
        l->downloaded_callback = on_quest_downloaded;
        l->download_failed_callback = on_quest_download_failed;
        set_state(HUNTER_GUILD_ONLINE_QUEST_LIST_OPEN);
    }
}

void THunterGuildSeqOnline_Server::confirm_and_close_if_valid() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        set_state(HUNTER_GUILD_ONLINE_CLOSE);
    }
}

void THunterGuildSeqOnline_Server::on_quest_list_cancelled() {
    if (hunter_guild_seq_online_server_instance != NULL) {
        hunter_guild_seq_online_server_instance->display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        hunter_guild_seq_online_server_instance->set_state(HUNTER_GUILD_ONLINE_QUEST_LIST_CANCELLED);
        hunter_guild_seq_online_server_instance->exit_action = HUNTER_GUILD_ONLINE_EXIT_CLOSE;
    }
}

void THunterGuildSeqOnline_Server::on_quest_download_failed() {
    if (hunter_guild_seq_online_server_instance != NULL) {
        hunter_guild_seq_online_server_instance->display_message(get_message_text(TEXT_GAME_MESSAGES_DOWNLOAD_FAILED),
                                                                 1);
        hunter_guild_seq_online_server_instance->set_state(HUNTER_GUILD_ONLINE_QUEST_LIST_CANCELLED);
        hunter_guild_seq_online_server_instance->exit_action = HUNTER_GUILD_ONLINE_EXIT_CLOSE;
    }
}

void on_quest_list_state_10(void) {
    if (hunter_guild_seq_online_server_instance != NULL) {
        hunter_guild_seq_online_server_instance->display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        hunter_guild_seq_online_server_instance->set_state(HUNTER_GUILD_ONLINE_QUEST_LIST_CALLBACK_2C_UNUSED);
        hunter_guild_seq_online_server_instance->exit_action = HUNTER_GUILD_ONLINE_EXIT_SET_ONLINE_QUEST_SOURCE;
    }
}

void THunterGuildSeqOnline_Server::on_quest_downloaded() {
    if (hunter_guild_seq_online_server_instance != NULL) {
        hunter_guild_seq_online_server_instance->display_guild_message(GUILD_TEXT_GOOD_LUCK, 1);
        hunter_guild_seq_online_server_instance->set_state(HUNTER_GUILD_ONLINE_CLOSE);
        hunter_guild_seq_online_server_instance->exit_action = HUNTER_GUILD_ONLINE_EXIT_SET_ONLINE_QUEST_SOURCE;
    }
}

void start_online_quest(TObject *) {
    set_quest_active_flag();
    quest_source = QUEST_SOURCE_ONLINE;
    request_area_reload();
}

void end_online_quest(TObject *) {
    TLobby::clear_quest_active_flag();
    quest_source = QUEST_SOURCE_NONE;
    request_area_reload();
}

THunterGuildSeqOnline_Client::THunterGuildSeqOnline_Client(TObject *parent, TObjPlayer *player)
    : TShopSequence(parent) {
    m_name = hunter_guild_seq_online_client_name;
    state = HUNTER_GUILD_ONLINE_RESTORE_PLAYER_STATE;
    this->player = player;
    counter_camera = NULL;
    check_step = 0;
    exit_action = HUNTER_GUILD_ONLINE_EXIT_CLOSE;
    choice_menu = NULL;
    quest_thread = NULL;
    hunter_guild_online_client_instance_table[get_split_screen_slot()] = 1;
    hunter_guild_seq_online_client_instance = this;
}

THunterGuildSeqOnline_Client::~THunterGuildSeqOnline_Client() {
    if (counter_camera != NULL) {
        counter_camera->queue_destruction();
        counter_camera = NULL;
    }
    close_message_window();
    if (choice_menu != NULL) {
        choice_menu->close();
        choice_menu = NULL;
    }
    hunter_guild_online_client_instance_table[get_split_screen_slot()] = 0;
    hunter_guild_seq_online_client_instance = NULL;
}

void clear_online_client_instance_table(void) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(hunter_guild_online_client_instance_table); i++) {
        hunter_guild_online_client_instance_table[i] = 0;
    }
}

void clear_slots() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(hunter_guild_online_client_instance_table); i++)
        hunter_guild_online_client_instance_table[i] = 0;
}

void THunterGuildSeqOnline_Client::update_state() {
    switch (state) {
    case HUNTER_GUILD_ONLINE_RESTORE_PLAYER_STATE:
        restore_player_state();
        break;
    case HUNTER_GUILD_ONLINE_OPEN_GREETING:
        open_greeting();
        break;
    case HUNTER_GUILD_ONLINE_RESOLVE_ACTIVE_QUEST_RESULT:
        resolve_active_quest_result();
        break;
    case HUNTER_GUILD_ONLINE_LEADER_ONLY_ACK:
        handle_close();
        break;
    case HUNTER_GUILD_ONLINE_QUEST_SUCCESS_ACK:
        handle_quest_success_ack();
        break;
    case HUNTER_GUILD_ONLINE_QUEST_FAILURE_ACK:
        handle_quest_failure_ack();
        break;
    case HUNTER_GUILD_ONLINE_OPEN_CANCEL_CHOICE:
        open_cancel_choice();
        break;
    case HUNTER_GUILD_ONLINE_CANCEL_CHOICE:
        handle_cancel_choice();
        break;
    case HUNTER_GUILD_ONLINE_CLOSE:
        close_window();
        break;
    case HUNTER_GUILD_ONLINE_QUEST_LIST_OPEN:
        return;
    }
}

void THunterGuildSeqOnline_Client::restore_player_state() {
    TShopSequence::restore_player_state();
    counter_camera = set_service_counter_camera(this, 1);
    set_state(HUNTER_GUILD_ONLINE_OPEN_GREETING);
}

void THunterGuildSeqOnline_Client::open_greeting() {
    NJS_POINT2 window_size;
    window_size.x = 332.0f;
    window_size.y = 80.0f;
    create_message_window(get_window_layout_position(44), &window_size);
    display_guild_message(GUILD_TEXT_WELCOME, 1);
    check_step = 0;
    set_state(HUNTER_GUILD_ONLINE_RESOLVE_ACTIVE_QUEST_RESULT);
}

void THunterGuildSeqOnline_Client::resolve_active_quest_result() {
    if (!is_message_ready()) {
        return;
    }
    switch (check_step) {
    case 1:
        return;
    case 0:
        if (is_quest_active()) {
            if (TQuestThread::get_register(quest_mission_manager, 0xFF) != 0) {
                display_guild_message(GUILD_TEXT_JOB_COMPLETE_REWARD, 1);
                if (quest_result_callbacks[QUEST_RESULT_CALLBACK_SUCCESS] != -1) {
                    quest_thread = TQuestThread::create_in_root(quest_result_callbacks[QUEST_RESULT_CALLBACK_SUCCESS]);
                }
                set_state(HUNTER_GUILD_ONLINE_QUEST_SUCCESS_ACK);
            } else if (TQuestThread::get_register(quest_mission_manager, 0xFD) != 0) {
                display_guild_message(GUILD_TEXT_MORE_DIFFICULT, 1);
                if (quest_result_callbacks[QUEST_RESULT_CALLBACK_FAILURE] != -1) {
                    quest_thread = TQuestThread::create_in_root(quest_result_callbacks[QUEST_RESULT_CALLBACK_FAILURE]);
                }
                set_state(HUNTER_GUILD_ONLINE_QUEST_FAILURE_ACK);
            } else {
                display_guild_message(GUILD_TEXT_WORKING_ON_QUEST, 1);
                set_state(HUNTER_GUILD_ONLINE_OPEN_CANCEL_CHOICE);
            }
        } else if (is_decide_pressed() || is_cancel_pressed()) {
            display_guild_message(GUILD_TEXT_LEADER_ONLY_SELECT, 1);
            set_state(HUNTER_GUILD_ONLINE_LEADER_ONLY_ACK);
        }
        break;
    }
}

void THunterGuildSeqOnline_Client::handle_close() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        exit_action = HUNTER_GUILD_ONLINE_EXIT_CLOSE;
        set_state(HUNTER_GUILD_ONLINE_CLOSE);
    }
}

void THunterGuildSeqOnline_Client::handle_quest_success_ack() {
    if (quest_thread != NULL) {
        if (quest_thread->all_parents_unqueued_for_destruction()) {
            return;
        }
        quest_thread = NULL;
    }
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        exit_action = HUNTER_GUILD_ONLINE_EXIT_CLEAR_QUEST_SOURCE;
        set_state(HUNTER_GUILD_ONLINE_CLOSE);
    }
}

void THunterGuildSeqOnline_Client::handle_quest_failure_ack() {
    if (quest_thread != NULL) {
        if (quest_thread->all_parents_unqueued_for_destruction() == 1) {
            return;
        }
        quest_thread = NULL;
    }
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        exit_action = HUNTER_GUILD_ONLINE_EXIT_CLEAR_QUEST_SOURCE;
        set_state(HUNTER_GUILD_ONLINE_CLOSE);
    }
}

void THunterGuildSeqOnline_Client::open_cancel_choice() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        choice_menu = create_yes_no_window(get_window_layout_position(43), player->get_entity_id(), NULL, NULL);
        choice_menu->set_selected_index(1);
        choice_menu->set_position_xy(get_scale(), get_scale());
        display_guild_message(GUILD_TEXT_CANCEL_JOB_CONFIRM, 1);
        set_state(HUNTER_GUILD_ONLINE_CANCEL_CHOICE);
    }
}

void THunterGuildSeqOnline_Client::handle_cancel_choice() {
    if ((choice_menu != NULL) && choice_menu->is_decided()) {
        switch (choice_menu->get_selected_value()) {
        case 0:
            choice_menu->close();
            choice_menu = NULL;
            display_guild_message(GUILD_TEXT_JOB_CANCELLED, 1);
            exit_action = HUNTER_GUILD_ONLINE_EXIT_CLEAR_QUEST_SOURCE;
            if (quest_result_callbacks[QUEST_RESULT_CALLBACK_CANCEL] != -1) {
                quest_thread = TQuestThread::create_in_root(quest_result_callbacks[QUEST_RESULT_CALLBACK_CANCEL]);
            }
            set_state(HUNTER_GUILD_ONLINE_CLOSE);
            break;
        case 1:
            choice_menu->close();
            choice_menu = NULL;
            display_guild_message(GUILD_TEXT_HAPPY_TO_HEAR, 1);
            exit_action = HUNTER_GUILD_ONLINE_EXIT_CLOSE;
            set_state(HUNTER_GUILD_ONLINE_CLOSE);
            break;
        }
    }
    if ((choice_menu != NULL) && choice_menu->is_cancelled()) {
        choice_menu->close();
        choice_menu = NULL;
        display_guild_message(GUILD_TEXT_HAPPY_TO_HEAR, 1);
        exit_action = HUNTER_GUILD_ONLINE_EXIT_CLOSE;
        set_state(HUNTER_GUILD_ONLINE_CLOSE);
    }
}

void THunterGuildSeqOnline_Client::close_window() {
    if (quest_thread != NULL) {
        if (quest_thread->all_parents_unqueued_for_destruction()) {
            return;
        }
        quest_thread = NULL;
    }
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        switch (exit_action) {
        case HUNTER_GUILD_ONLINE_EXIT_CLEAR_QUEST_SOURCE: {
            new TFadeOut(tl_00, end_online_quest);
            set_shop_slot_active(player->get_entity_id());
            break;
        }
        case HUNTER_GUILD_ONLINE_EXIT_CLOSE:
            break;
        case HUNTER_GUILD_ONLINE_EXIT_SET_ONLINE_QUEST_SOURCE:
            break;
        }
        TShopSequence::close_window();
        queue_destruction();
    }
}
