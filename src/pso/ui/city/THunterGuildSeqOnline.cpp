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
#include "pso/system/memory.h"
#include "pso/system/task/TMainTask.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/system/NinjaTypes.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/render/TDLGraph.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/system/main_loop.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/system/ControllerInput.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include <string.h>
#include "pso/player/PlayerSlots.h"
#include "pso/network/client_id.h"
#include "pso/system/ControllerInputState.h"

// Window sizes {width, height} of the quest download windows.
static const NJS_POINT2 quest_info_window_size = { 332.0f, 210.0f };
static const NJS_POINT2 download_window_size = { 332.0f, 80.0f };
static const NJS_POINT2 download_barrier_window_size = { 332.0f, 80.0f };

const char *hunter_guild_seq_online_task_name = "THunterGuildSeqOnlineTask";
const char *hunter_guild_seq_online_server_name = "THunterGuildSeqOnline_Server";
const char *hunter_guild_seq_online_client_name = "THunterGuildSeqOnline_Client";

void reset_globals(void) {
    online_quest_download_window = NULL;
    online_quest_info_window = NULL;
    online_quest_download_barrier_window = NULL;
    quest_download_active = 0;
    memset(&quest_list_online_dat_download_state, 0, sizeof(OnlineQuestDownloadState));
    memset(&quest_list_online_bin_download_state, 0, sizeof(OnlineQuestDownloadState));
    online_quest_bin_download_complete = 0;
    online_quest_dat_download_complete = 0;
    quest_download_received_bytes = 0;
    quest_download_graph_current_bytes = 0;
}

void init_quest_list_online_buffers() {
    quest_list_online_quest_list_buffer = (OnlineQuestMenu *)alloc(sizeof(OnlineQuestMenu));
    quest_list_online_selected_quest_info = (OnlineQuestInfo *)alloc(sizeof(OnlineQuestInfo));
    online_quest_download_window = NULL;
    online_quest_info_window = NULL;
    online_quest_download_barrier_window = NULL;
    quest_download_active = 0;
    memset(&quest_list_online_dat_download_state, 0, sizeof(OnlineQuestDownloadState));
    memset(&quest_list_online_bin_download_state, 0, sizeof(OnlineQuestDownloadState));
    online_quest_bin_download_complete = 0;
    online_quest_dat_download_complete = 0;
    quest_list_online_instance = 0;
}

void release_resources() {
    if (quest_list_online_bin_download_state.buffer != NULL) {
        delete[] quest_list_online_bin_download_state.buffer;
        quest_list_online_bin_download_state.buffer = NULL;
    }
    if (quest_list_online_dat_download_state.buffer != NULL) {
        delete[] quest_list_online_dat_download_state.buffer;
        quest_list_online_dat_download_state.buffer = NULL;
    }
    if (quest_list_online_selected_quest_info != NULL) {
        safe_free(quest_list_online_selected_quest_info);
        quest_list_online_selected_quest_info = NULL;
    }
    if (quest_list_online_quest_list_buffer != NULL) {
        safe_free(quest_list_online_quest_list_buffer);
        quest_list_online_quest_list_buffer = NULL;
    }
    if (online_quest_download_window != NULL) {
        online_quest_download_window->close();
        online_quest_download_window = NULL;
    }
    if (online_quest_info_window != NULL) {
        online_quest_info_window->close();
        online_quest_info_window = NULL;
    }
    if (online_quest_download_barrier_window != NULL) {
        online_quest_download_barrier_window->close();
        online_quest_download_barrier_window = NULL;
    }
    quest_download_active = 0;
    memset(&quest_list_online_dat_download_state, 0, sizeof(OnlineQuestDownloadState));
    memset(&quest_list_online_bin_download_state, 0, sizeof(OnlineQuestDownloadState));
    online_quest_bin_download_complete = 0;
    online_quest_dat_download_complete = 0;
    quest_list_online_instance = 0;
}

void copy_quest_list_data(OnlineQuestMenu &menu) {
    if (quest_list_online_quest_list_buffer != NULL) {
        memcpy(quest_list_online_quest_list_buffer, &menu, sizeof(OnlineQuestMenu));
        set_quest_list_online_state(QUEST_LIST_ONLINE_BUILD_LIST);
    }
}

void receive_quest_info(OnlineQuestInfo &info) {
    if (quest_list_online_selected_quest_info != NULL) {
        memcpy(quest_list_online_selected_quest_info, &info, sizeof(OnlineQuestInfo));
        set_quest_list_online_state(QUEST_LIST_ONLINE_SHOW_INFO);
        if (is_near_designated_player()) {
            TWindowCtrl::suppress_slot(local_client_id);
            if (online_quest_info_window != NULL) {
                online_quest_info_window->close();
                online_quest_info_window = NULL;
            }
            NJS_POINT2 p = quest_info_window_size;
            online_quest_info_window =
                TWindowMessage::create(get_window_layout_position(46), (const f32 *)&p, 1, local_client_id);
            online_quest_info_window->set_depth(37000.0f);
            online_quest_info_window->append_line(quest_list_online_selected_quest_info->text, 0x80);
            if (TCameraCtrl::get_camera_view_count() >= 2) {
                online_quest_info_window->set_position_xy(0.75f, 0.75f);
            }
        }
    }
}

void begin_file_download(TRecvDownloadHead &file) {
    TRecvDownloadHead *head = &file;
    char buf[16];
    char *tok;
    OnlineQuestDownloadState *s;
    if (online_quest_download_window == NULL) {
        NJS_POINT2 p = download_window_size;
        online_quest_download_window = create_message_window_for_size(get_window_layout_position(44), &p);
        online_quest_download_window->append_line(get_guild_text(GUILD_TEXT_LOADING_ONLINE_QUEST), 1);
        online_quest_download_window->complete_reveal();
        online_quest_download_window->set_depth(37000.0f);
        main_task.begin_frame();
        main_task.run_tl_camera_tasks();
        main_task.render();
        main_task.render_screen_overlay();
        render_tick();
        main_task.begin_frame();
        main_task.run_tl_camera_tasks();
        main_task.render();
        main_task.render_screen_overlay();
        render_tick();
        main_task.begin_frame();
        main_task.run_tl_camera_tasks();
        main_task.render();
        main_task.render_screen_overlay();
        render_tick();
        TWindowCtrl::suppress_slot(local_client_id);
        main_task.toggle_pause_layers();
        quest_download_active = 1;
        quest_download_received_bytes = 0;
        quest_download_graph_current_bytes = 0;
    }
    if (head == NULL) {
        return;
    }
    memset(buf, 0, sizeof(buf));
    strncpy(buf, head->filename, sizeof(buf));
    if (strtok(buf, ".") == NULL) {
        return;
    }
    tok = strtok(NULL, "");
    if (tok == NULL) {
        return;
    }
    if (strncmp(tok, "dat", 4) == 0) {
        s = &quest_list_online_dat_download_state;
        if (s->buffer == NULL) {
            strncpy(s->name, head->filename, sizeof(head->filename));
            quest_list_online_dat_download_state.size = head->file_size;
            s->buffer = new u8[head->file_size];
            memset(s->buffer, 0, head->file_size);
            online_quest_dat_download_complete = 0;
            quest_download_received_bytes += head->file_size;
        }
    } else if (strncmp(tok, "bin", 4) == 0) {
        s = &quest_list_online_bin_download_state;
        if (s->buffer == NULL) {
            strncpy(s->name, head->filename, sizeof(head->filename));
            quest_list_online_bin_download_state.size = head->file_size;
            s->buffer = new u8[head->file_size];
            memset(s->buffer, 0, head->file_size);
            online_quest_bin_download_complete = 0;
            TDLGraph::update_graph(quest_download_graph_current_bytes,
                                   quest_download_received_bytes += head->file_size);
        }
    }
}

void handle_quest_download_chunk(TRecvDownload &download) {
    TRecvDownload *p = &download;
    int *flag;
    u8 *buf;
    if (p != NULL) {
        if (strncmp(quest_list_online_dat_download_state.name, p->filename, sizeof(p->filename)) == 0) {
            flag = &online_quest_dat_download_complete;
            buf = quest_list_online_dat_download_state.buffer;
        } else if (strncmp(quest_list_online_bin_download_state.name, p->filename, sizeof(p->filename)) == 0) {
            flag = &online_quest_bin_download_complete;
            buf = quest_list_online_bin_download_state.buffer;
        } else {
            return;
        }
        if (buf != NULL) {
            memcpy(buf + (p->header.flags << 10), p->data, p->data_size);
            quest_download_graph_current_bytes += p->data_size;
            TDLGraph::update_graph(quest_download_graph_current_bytes, quest_download_received_bytes);
            if (p->data_size < 1024) {
                *flag = 1;
            }
        } else {
            return;
        }
    }
    if (online_quest_bin_download_complete != 0 && online_quest_dat_download_complete != 0) {
        if (online_quest_download_barrier_window == NULL) {
            NJS_POINT2 pos = download_barrier_window_size;
            online_quest_download_barrier_window =
                create_message_window_for_size(get_window_layout_position(190), &pos);
            online_quest_download_barrier_window->append_line(
                get_message_text(TEXT_GAME_MESSAGES_WAIT_FOR_OTHER_DOWNLOADS), 1);
            online_quest_download_barrier_window->set_depth(36000.0f);
            online_quest_download_barrier_window->complete_reveal();
        }
        TLobby::protocol_instance->send_quest_barrier();
    }
}

void handle_quest_ready() {
    s32 i;
    TObjPlayer *p;
    OnlineQuestDownloadState *q;
    s32 r;
    quest_source_id m;
    if (TQuestListOnline::init() != 0) {
        q = &quest_list_online_bin_download_state;
        TQuestListOnline::decompress_quest_buffer(q->buffer, q->size);
        q = &quest_list_online_dat_download_state;
        decompress_online_quest_dat(q->buffer, q->size);
        set_quest_active_flag();
        r = is_challenge_mode();
        m = QUEST_SOURCE_ONLINE;
        if (r != 0) {
            m = QUEST_SOURCE_ONLINE_CHALLENGE;
        }
        quest_source = m;
        request_area_reload();
        TWindowCtrl::unsuppress_slot(local_client_id);
    } else {
        clear_quest_active_flag();
        quest_source = QUEST_SOURCE_NONE;
        clear_area_reload_pending();
        q = &quest_list_online_bin_download_state;
        if (q->buffer != NULL) {
            delete[] q->buffer;
            q->buffer = NULL;
        }
        q = &quest_list_online_dat_download_state;
        if (q->buffer != NULL) {
            delete[] q->buffer;
            q->buffer = NULL;
        }
        online_quest_bin_download_complete = 0;
        online_quest_dat_download_complete = 0;
        set_quest_list_online_state(QUEST_LIST_ONLINE_DOWNLOAD_FAILED);
    }
    if (online_quest_download_window != NULL) {
        online_quest_download_window->close();
        online_quest_download_window = NULL;
    }
    if (online_quest_info_window != NULL) {
        online_quest_info_window->close();
        online_quest_info_window = NULL;
    }
    if (online_quest_download_barrier_window != NULL) {
        online_quest_download_barrier_window->close();
        online_quest_download_barrier_window = NULL;
    }
    main_task.resume_layers();
    quest_download_active = 0;
    for (i = 0; i < 4; i++) {
        p = get_player_by_client_id(i);
        if (p != NULL) {
            p->end_service_hold();
            p->clear_hidden();
        }
    }
    TWindowCtrl::unsuppress_slot(local_client_id);
}

void close_windows_and_reset() {
    OnlineQuestDownloadState *q;
    if (is_area_reload_pending() == 0) {
        clear_quest_active_flag();
        quest_source = QUEST_SOURCE_NONE;
        clear_area_reload_pending();
        q = &quest_list_online_bin_download_state;
        if (q->buffer != NULL) {
            delete[] q->buffer;
            q->buffer = NULL;
        }
        q = &quest_list_online_dat_download_state;
        if (q->buffer != NULL) {
            delete[] q->buffer;
            q->buffer = NULL;
        }
        if (online_quest_download_window != NULL) {
            online_quest_download_window->close();
            online_quest_download_window = NULL;
        }
        if (online_quest_info_window != NULL) {
            online_quest_info_window->close();
            online_quest_info_window = NULL;
        }
        if (online_quest_download_barrier_window != NULL) {
            online_quest_download_barrier_window->close();
            online_quest_download_barrier_window = NULL;
        }
        online_quest_bin_download_complete = 0;
        online_quest_dat_download_complete = 0;
        set_quest_list_online_state(QUEST_LIST_ONLINE_DOWNLOAD_FAILED);
        TQuestListOnline::ensure_online_quests_loaded();
        main_task.resume_layers();
        TQuestVmDownLoadServer::reset_download();
    }
}

void handle_6x73_exit_quest(game_subcommand *) {
    new TFadeOut(tl_00, end_online_quest);
}

THunterGuildSeqOnlineTask::THunterGuildSeqOnlineTask(TObject *parent) : TObject(parent) {
    m_name = hunter_guild_seq_online_task_name;
}

THunterGuildSeqOnlineTask::~THunterGuildSeqOnlineTask() {}

void THunterGuildSeqOnlineTask::run_task() {
    ControllerInputContext *p;
    if (online_quest_info_window != NULL) {
        p = &controller_input_state.controllers[0];
        if (test_pressed_buttons_with_cstick(p, BUTTON_A) || test_pressed_buttons_with_cstick(p, BUTTON_B)) {
            online_quest_info_window->close();
            online_quest_info_window = NULL;
            TWindowCtrl::unsuppress_slot(local_client_id);
        }
    }
}

// Online quest download state, read by TQuestListOnline.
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
        hold_player_for_service();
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

void THunterGuildSeqOnline_Server::hold_player_for_service() {
    TShopSequence::hold_player_for_service();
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
    clear_quest_active_flag();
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
        hold_player_for_service();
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

void THunterGuildSeqOnline_Client::hold_player_for_service() {
    TShopSequence::hold_player_for_service();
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

s32 get_online_client_state(void) {
    if (hunter_guild_seq_online_client_instance != NULL) {
        return hunter_guild_seq_online_client_instance->state;
    }
    return -1;
}
