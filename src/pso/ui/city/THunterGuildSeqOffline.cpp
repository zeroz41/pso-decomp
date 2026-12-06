#include "types.h"
#include "pso/ui/city/TShopWindowBase.h"
#include "pso/ui/city/THunterGuildSeqOffline.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/quest/QuestOpcodeHandlers.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/network/TLobby.h"
#include "pso/system/TScreenFadeOut.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/quest/TQuestListChallenge.h"
#include "pso/quest/TQuestListOffline.h"
#include "pso/system/GameModeQueries.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/city/THunterGuildWarning.h"
#include "pso/item/shop/TShopGenerator.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/quest/TQuestThread.h"
#include "pso/ui/city/TShopSequence.h"
#include "pso/object/base/TObjBase.h"
#include "pso/quest/TQuestManager.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/city/THunterGuildSeqOnline.h"
#include "pso/system/task/TObject.h"
#include <stddef.h>
#include "pso/camera/TCameraCtrl.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/player/OtherPlayersHold.h"
#include "pso/quest/QuestActiveFlag.h"
#include "ArrayCount.h"
#include "pso/ui/CounterTextLookup.h"

// The quest-list callbacks before the guild sequence proper are built in source order;
// the rest of the file uses deferred code generation (reverse order in .text).
#pragma defer_codegen off

void THunterGuildSeqOffline::on_challenge_quest_list_cancelled(TShopWindowBase *) {
    if (active_instance != NULL) {
        active_instance->display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        active_instance->exit_action = HUNTER_GUILD_OFFLINE_EXIT_CLOSE;
        active_instance->set_state(HUNTER_GUILD_OFFLINE_CLOSE);
    }
}

void THunterGuildSeqOffline::on_challenge_quest_accepted(TShopWindowBase *) {
    if (active_instance != NULL) {
        active_instance->display_guild_message(GUILD_TEXT_GOOD_LUCK, 1);
        active_instance->exit_action = HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_OFFLINE_FILE_REFRESH;
        active_instance->set_state(HUNTER_GUILD_OFFLINE_CLOSE);
    }
}

void THunterGuildSeqOffline::handle_quest_list_error_ack() {
    if (is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        display_guild_message(GUILD_TEXT_RECOMMENDATIONS, 1);
        set_state(HUNTER_GUILD_OFFLINE_OPEN_QUEST_LIST);
    }
}

void THunterGuildSeqOffline::on_download_list_finished() {
    if (active_instance != NULL) {
        active_instance->display_guild_message(GUILD_TEXT_GOOD_LUCK, 1);
        active_instance->exit_action = HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_MEMCARD_DOWNLOAD;
        active_instance->set_state(HUNTER_GUILD_OFFLINE_CLOSE);
    }
}

void THunterGuildSeqOffline::on_download_list_error() {
    active_instance->set_state(HUNTER_GUILD_OFFLINE_QUEST_LIST_ERROR_ACK);
}

void THunterGuildSeqOffline::on_download_list_closed() {
    if (active_instance != NULL) {
        active_instance->display_guild_message(GUILD_TEXT_RECOMMENDATIONS, 1);
        active_instance->set_state(HUNTER_GUILD_OFFLINE_OPEN_QUEST_LIST);
    }
}

void THunterGuildSeqOffline::create_quest_list_vm(TShopWindowBase *) {
    TQuestListVM *vm = new TQuestListVM(tl_05, active_instance, active_instance->player);
    if (vm != NULL) {
        vm->on_close = on_download_list_closed;
        vm->on_error = on_download_list_error;
        vm->on_finish = on_download_list_finished;
    }
}

void THunterGuildSeqOffline::on_quest_list_cancelled(TShopWindowBase *) {
    if (active_instance != NULL) {
        active_instance->display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        active_instance->exit_action = HUNTER_GUILD_OFFLINE_EXIT_CLOSE;
        active_instance->set_state(HUNTER_GUILD_OFFLINE_CLOSE);
    }
}

void THunterGuildSeqOffline::start_offline_file_refresh_quest(TObject *) {
    set_quest_active_flag();
    quest_source = QUEST_SOURCE_OFFLINE_FILE_REFRESH;
    request_area_reload();
}

void THunterGuildSeqOffline::start_offline_file_quest(TObject *) {
    set_quest_active_flag();
    quest_source = QUEST_SOURCE_OFFLINE_FILE;
    request_area_reload();
}

void THunterGuildSeqOffline::end_offline_quest(TObject *) {
    TLobby::clear_quest_active_flag();
    quest_source = QUEST_SOURCE_NONE;
    request_area_reload();
}

void THunterGuildSeqOffline::on_quest_accepted(TShopWindowBase *) {
    if (active_instance != NULL) {
        active_instance->display_guild_message(GUILD_TEXT_GOOD_LUCK, 1);
        active_instance->exit_action = HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_OFFLINE_FILE;
        active_instance->set_state(HUNTER_GUILD_OFFLINE_CLOSE);
    }
}

void THunterGuildSeqOffline::handle_cancel_choice() {
    s32 selected_menu_value;
    TWindowMenu *menu = choice_menu;
    if (menu != NULL) {
        if (menu->is_decided()) {
            selected_menu_value = choice_menu->get_selected_value();
            if (selected_menu_value == 0) {
                choice_menu->close();
                this->choice_menu = NULL;
                this->display_guild_message(GUILD_TEXT_JOB_CANCELLED, 1);
                exit_action = HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_NONE;
                if (quest_result_callbacks[QUEST_RESULT_CALLBACK_CANCEL] != -1) {
                    quest_thread = TQuestThread::create_in_root(quest_result_callbacks[QUEST_RESULT_CALLBACK_CANCEL]);
                }
                this->set_state(HUNTER_GUILD_OFFLINE_CLOSE);
                return;
            }
            if (selected_menu_value == 1) {
                choice_menu->close();
                this->choice_menu = NULL;
                this->display_guild_message(GUILD_TEXT_HAPPY_TO_HEAR, 1);
                exit_action = HUNTER_GUILD_OFFLINE_EXIT_CLOSE;
                this->set_state(HUNTER_GUILD_OFFLINE_CLOSE);
                return;
            }
        }
        if (choice_menu->is_cancelled()) {
            choice_menu->close();
            this->choice_menu = NULL;
            this->display_guild_message(GUILD_TEXT_HAPPY_TO_HEAR, 1);
            exit_action = HUNTER_GUILD_OFFLINE_EXIT_CLOSE;
            this->set_state(HUNTER_GUILD_OFFLINE_CLOSE);
        }
    }
}

void THunterGuildSeqOffline::close_window() {
    if (quest_thread != 0) {
        if (quest_thread->all_parents_unqueued_for_destruction() == 1) {
            return;
        }
        quest_thread = 0;
    }
    if (!is_message_ready()) {
        return;
    }
    if (!is_decide_pressed() && !is_cancel_pressed()) {
        return;
    }
    switch (exit_action) {
    case HUNTER_GUILD_OFFLINE_EXIT_CLOSE:
        break;
    case HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_NONE:
        new TScreenFadeOut(tl_00, end_offline_quest);
        set_shop_slot_active(player->get_entity_id());
        break;
    case HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_OFFLINE_FILE:
        new TScreenFadeOut(tl_00, start_offline_file_quest);
        set_shop_slot_active(player->get_entity_id());
        break;
    case HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_MEMCARD_DOWNLOAD:
        new TScreenFadeOut(tl_00, TQuestListVM::start_memcard_download_quest);
        set_shop_slot_active(player->get_entity_id());
        break;
    case HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_OFFLINE_FILE_REFRESH:
        new TScreenFadeOut(tl_00, start_offline_file_refresh_quest);
        set_shop_slot_active(player->get_entity_id());
        break;
    }
    TShopSequence::close_window();
    release_other_players_hold(this);
    THunterGuildWarning::queue_destruction();
    queue_destruction();
}

void THunterGuildSeqOffline::open_quest_list() {
    TQuestListChallenge *challenge;
    TQuestListOffline *offline;
    if (!is_message_ready())
        return;
    switch (get_game_play_mode()) {
    case GAME_PLAY_MODE_BATTLE:
        challenge = new TQuestListChallenge(tl_05, this, player);
        if (challenge != NULL) {
            challenge->on_accept = on_quest_accepted;
            challenge->on_cancel = on_quest_list_cancelled;
            set_state(HUNTER_GUILD_OFFLINE_QUEST_LIST_OPEN);
        }
        break;
    case GAME_PLAY_MODE_CHALLENGE:
        challenge = new TQuestListChallenge(tl_05, this, player);
        if (challenge != NULL) {
            challenge->on_accept = on_challenge_quest_accepted;
            challenge->on_cancel = on_challenge_quest_list_cancelled;
            set_state(HUNTER_GUILD_OFFLINE_QUEST_LIST_OPEN);
        }
        break;
    case GAME_PLAY_MODE_NORMAL:
    default:
        offline = new TQuestListOffline(tl_05, this, player);
        if (offline != NULL) {
            offline->on_accept = on_quest_accepted;
            offline->on_cancel = on_quest_list_cancelled;
            offline->on_download = create_quest_list_vm;
            set_state(HUNTER_GUILD_OFFLINE_QUEST_LIST_OPEN);
        }
        break;
    }
}

void THunterGuildSeqOffline::handle_quest_failure_ack() {
    TQuestThread *object = quest_thread;

    if (object != NULL) {
        if (object->all_parents_unqueued_for_destruction() == 1) {
            return;
        }
        quest_thread = NULL;
    }
    if (this->is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        this->display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        exit_action = HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_NONE;
        set_state(HUNTER_GUILD_OFFLINE_CLOSE);
    }
}

#pragma defer_codegen on

s32 quest_result_callbacks[QUEST_RESULT_CALLBACK_COUNT];
s32 THunterGuildSeqOffline::instance_table[4];
THunterGuildSeqOffline *THunterGuildSeqOffline::active_instance;

const char *hunter_guild_seq_offline_class_name = "THunterGuildSeqOffline";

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
            new TScreenFadeOut(tl_00, end_online_quest);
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

s32 get_online_client_state(void) {
    if (hunter_guild_seq_online_client_instance != NULL) {
        return hunter_guild_seq_online_client_instance->state;
    }
    return -1;
}

void THunterGuildSeqOffline::reset_quest_result_callbacks() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(quest_result_callbacks); i++)
        quest_result_callbacks[i] = -1;
}

void THunterGuildSeqOffline::unload_quest_result_callbacks() {
    reset_quest_result_callbacks();
}

void THunterGuildSeqOffline::notify_quest_thread() {
    s32 v = quest_result_callbacks[QUEST_RESULT_CALLBACK_EXIT];
    if (v != -1) {
        TQuestThread *thread = TQuestThread::create(v);
        if (thread != NULL) {
            thread->run_task();
        }
    }
}

void clear_offline_instance_table(void) {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(THunterGuildSeqOffline::instance_table); i++)
        THunterGuildSeqOffline::instance_table[i] = 0;
}

void THunterGuildSeqOffline::clear_instance_table() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(instance_table); i++)
        instance_table[i] = 0;
}

THunterGuildSeqOffline::THunterGuildSeqOffline(TObject *parent, TObjPlayer *player) : TShopSequence(parent) {
    m_name = hunter_guild_seq_offline_class_name;
    state = HUNTER_GUILD_OFFLINE_RESTORE_PLAYER_STATE;
    choice_menu = NULL;
    this->player = player;
    counter_camera = NULL;
    quest_thread = 0;
    exit_action = HUNTER_GUILD_OFFLINE_EXIT_CLOSE;
    active_instance = this;
    instance_table[get_split_screen_slot()] = 1;
}

THunterGuildSeqOffline::~THunterGuildSeqOffline() {
    if (counter_camera != NULL) {
        counter_camera->queue_destruction();
        counter_camera = NULL;
    }
    close_message_window();
    if (choice_menu != NULL) {
        choice_menu->close();
        choice_menu = NULL;
    }
    if (quest_thread != 0) {
        ((TObject *)quest_thread)->queue_destruction();
        quest_thread = 0;
    }
    instance_table[get_split_screen_slot()] = 0;
    active_instance = NULL;
}

void THunterGuildSeqOffline::update_state() {
    switch (state) {
    case HUNTER_GUILD_OFFLINE_RESTORE_PLAYER_STATE:
        restore_player_state();
        break;
    case HUNTER_GUILD_OFFLINE_OPEN_GREETING:
        open_greeting();
        break;
    case HUNTER_GUILD_OFFLINE_RESOLVE_ACTIVE_QUEST_RESULT:
        resolve_active_quest_result();
        break;
    case HUNTER_GUILD_OFFLINE_OPEN_CANCEL_CHOICE:
        open_cancel_choice();
        break;
    case HUNTER_GUILD_OFFLINE_OPEN_QUEST_LIST:
        open_quest_list();
        break;
    case HUNTER_GUILD_OFFLINE_CLOSE:
        close_window();
        break;
    case HUNTER_GUILD_OFFLINE_CANCEL_CHOICE:
        handle_cancel_choice();
        break;
    case HUNTER_GUILD_OFFLINE_QUEST_SUCCESS_ACK:
        handle_quest_success_ack();
        break;
    case HUNTER_GUILD_OFFLINE_QUEST_FAILURE_ACK:
        handle_quest_failure_ack();
        break;
    case HUNTER_GUILD_OFFLINE_QUEST_LIST_ERROR_ACK:
        handle_quest_list_error_ack();
        break;
    case HUNTER_GUILD_OFFLINE_QUEST_LIST_OPEN:
        break;
    }
}

void THunterGuildSeqOffline::restore_player_state() {
    TShopSequence::restore_player_state();
    impose_other_players_hold(this);
    THunterGuildWarning::create_instance(HUNTER_GUILD_WARNING_LEADER_SELECTING);
    set_state(HUNTER_GUILD_OFFLINE_OPEN_GREETING);
}

void THunterGuildSeqOffline::open_greeting() {
    NJS_POINT2 window_size;
    window_size.x = 332.0f;
    window_size.y = 80.0f;
    this->create_message_window(get_window_layout_position(44), &window_size);
    this->display_guild_message(GUILD_TEXT_WELCOME, 1);
    counter_camera = set_service_counter_camera(this, 1);
    this->set_state(HUNTER_GUILD_OFFLINE_RESOLVE_ACTIVE_QUEST_RESULT);
}

void THunterGuildSeqOffline::resolve_active_quest_result() {
    if (this->is_message_ready() && (this->is_decide_pressed() || this->is_cancel_pressed())) {
        if (is_quest_active() == 1) {
            if (TQuestThread::get_register(quest_mission_manager, 0xFF) == 1) {
                this->display_guild_message(GUILD_TEXT_JOB_COMPLETE_REWARD, 1);
                if (quest_result_callbacks[QUEST_RESULT_CALLBACK_SUCCESS] != -1) {
                    this->quest_thread =
                        TQuestThread::create_in_root(quest_result_callbacks[QUEST_RESULT_CALLBACK_SUCCESS]);
                }
                this->set_state(HUNTER_GUILD_OFFLINE_QUEST_SUCCESS_ACK);
                return;
            }
            if (TQuestThread::get_register(quest_mission_manager, 0xFD) == 1) {
                this->display_guild_message(GUILD_TEXT_MORE_DIFFICULT, 1);
                if (quest_result_callbacks[QUEST_RESULT_CALLBACK_FAILURE] != -1) {
                    this->quest_thread =
                        TQuestThread::create_in_root(quest_result_callbacks[QUEST_RESULT_CALLBACK_FAILURE]);
                }
                this->set_state(HUNTER_GUILD_OFFLINE_QUEST_FAILURE_ACK);
                return;
            }
            this->display_guild_message(GUILD_TEXT_WORKING_ON_QUEST, 1);
            this->set_state(HUNTER_GUILD_OFFLINE_OPEN_CANCEL_CHOICE);
            return;
        }
        this->display_guild_message(GUILD_TEXT_RECOMMENDATIONS_REGISTERED, 1);
        this->set_state(HUNTER_GUILD_OFFLINE_OPEN_QUEST_LIST);
    }
}

void THunterGuildSeqOffline::open_cancel_choice() {
    if (this->is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        this->choice_menu =
            create_yes_no_window(get_window_layout_position(43), this->player->get_entity_id(), NULL, NULL);
        this->choice_menu->set_selected_index(1);
        this->choice_menu->set_position_xy(get_scale(), get_scale());
        this->display_guild_message(GUILD_TEXT_CANCEL_JOB_CONFIRM, 1);
        set_state(HUNTER_GUILD_OFFLINE_CANCEL_CHOICE);
    }
}

void THunterGuildSeqOffline::handle_quest_success_ack() {
    TQuestThread *p = this->quest_thread;
    if (p != NULL) {
        if (p->all_parents_unqueued_for_destruction() == 1) {
            return;
        }
        this->quest_thread = NULL;
    }
    if (this->is_message_ready() && (is_decide_pressed() || is_cancel_pressed())) {
        this->display_guild_message(GUILD_TEXT_COME_AGAIN, 1);
        this->exit_action = HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_NONE;
        set_state(HUNTER_GUILD_OFFLINE_CLOSE);
    }
}
