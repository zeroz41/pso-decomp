#define TLOBBY_CPP
#include "pso/system/TLanguage.h"
#include "pso/enemy/EnemyStateRecord.h"
#include "pso/network/protocol/commands.h"
#include "pso/network/protocol/packet_classes.h"
#include "pso/network/TradeSession.h"
#include "pso/network/GuildCardRecord.h"
#include "pso/player/LocalClientId.h"
#include "pso/ui/window/WindowMenuFactory.h"
#include "pso/ui/window/TWindowBase.h"
#include "types.h"
#include "pso/network/TProtocol.h"
#include "pso/ui/city/TShopJudgmentItemWindow.h"
#include "pso/system/task/TObject.h"
#include "pso/quest/TQuestVmDownLoadServer.h"
#include "pso/quest/challenge/ChallengeModeState.h"
#include "pso/network/TLobbyIdleTimer.h"
#include "pso/system/date.h"
#include "pso/system/memory.h"
#include "pso/system/byteswap.h"
#include "pso/system/Lzss.h"
#include "pso/system/main_loop.h"
#include "pso/ui/window/TWindowMessage.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/window/TWindowMessagePage.h"
#include "pso/ui/window/TWindowSubComCardList.h"
#include "pso/ui/window/TWindowMenu.h"
#include "pso/ui/window/TWindowMenuIconLine.h"
#include "pso/ui/frontend/TAdDialingMessageWindow.h"
#include <stddef.h>
#include <string.h>
#include "pso/system/ControllerInputState.h"
// Placement new, for the idle timer off CodeWarrior.
#ifndef __MWERKS__
#include <new>
#endif
#include "pso/network/TPacket.h"
#include "pso/network/TGameProtocol.h"
#include "pso/network/TLobby.h"
#include "pso/system/TextGroup.h"
#include "pso/network/LobbyEventTheme.h"
#include "pso/map/AreaEventSet.h"
#include "pso/network/TLobbyAutoReply.h"
#include "pso/quest/challenge/ChallengeMode.h"
#include "pso/map/FloorPopulation.h"
#include "pso/network/LegacyEnemyKill.h"
#include "pso/ui/city/TCheckRoomSequence.h"
#include "pso/ui/keyboard/TKeyBoardControl.h"
#include <ginja/ChunkMaterialState.h>
#include "pso/ui/keyboard/KeyboardKeyState.h"
#include "pso/quest/TQuestListOnline.h"
#include "pso/ui/window/TWindowCtrl.h"
#include "pso/ui/window/TWindowKeyBoardHard.h"
#include "pso/ui/window/TWindowMakeTeam.h"
#include "pso/ui/window/TWindowOptionCtrl.h"
#include "pso/ui/window/TWindowSubComCard.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdChrSelASlotGC.h"
#include "pso/ui/frontend/TAdEnterSerialAccessGC.h"
#include "pso/ui/frontend/TAdScrollWinGC.h"
#include "pso/ui/window/TWindowRoom.h"
#include "pso/ui/Language.h"
#include "pso/system/ControllerInput.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/TPlyInventory.h"
#include <stdio.h>
#include "pso/network/TPlyJoinLobbyEntry.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/ui/frontend/TAdEnterPasswordGC.h"
#include "pso/system/THeap.h"
#include "pso/ui/window/WindowLayout.h"
#include "pso/object/warp/TObjCityMainWarp.h"
#include "pso/player/PlayerSlots.h"
#include "pso/ui/window/TWindowSubComCard_CardSlots.h"
#include "pso/map/FloorWaveEvents.h"
#include "pso/boss/darkfalz/TOBoss4Rock.h"
#include "pso/enemy/BattleParamTables.h"
#include "pso/ui/font/TFontSmallTask.h"
#include "pso/map/TSetManager.h"
#include "pso/object/base/TObjBase.h"
#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/network/client_id.h"
#include "pso/network/NetworkWaitIcon.h"
#include "pso/ui/window/TWindowMenuTeamStatus.h"
#include "pso/ui/keyboard/SystemBootInit.h"
#include "pso/object/warp/TObjLaboMapWarp.h"
#include "pso/object/ambient/TObjLight_SceneLights.h"
#include "pso/network/NetworkConnect.h"
#include "pso/map/Episode.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/ui/frontend/TTitleScene.h"
#include "pso/object/switch/TSwitch.h"
#include "pso/player/TObjPlayerCreate.h"
#include "pso/player/PlayerSyncRecord.h"
#include "pso/map/FloorMapSelection.h"
#include "pso/ui/chat/ShortMail.h"
#include "pso/quest/QuestFloorDesignation.h"
#include "pso/ui/frontend/TAdPlayerLoadGC_MemCard.h"
#include "pso/ui/frontend/TAdPlayerLoadGC.h"
#include "pso/network/protocol/choice_search.h"
#include "pso/quest/TQuestThread.h"
#include "pso/ui/frontend/TAdEnterBaseGC.h"
#include "pso/quest/challenge/TChallenge.h"
#include "pso/system/scene/OnlineLobbyScene.h"
#include "pso/network/TradeSession.h"
#include "pso/quest/QuestStoryFlags.h"
#include "pso/map/MapSetData.h"
#include "pso/object/TObjControl.h"
#include "pso/ui/city/THunterGuildSeqOnline.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/ui/window/DeferredPackets.h"
#include "pso/ui/city/THunterGuildSeqOnlineTask.h"
#include "pso/ui/frontend/CardLoadSequenceState.h"
#include "pso/object/base/EntityId.h"
#include "ArrayCount.h"
#include "pso/system/GameModeQueries.h"
#include "pso/network/TLobbyHelperDecls.h"

// Entry values of the lobby menus (TLobby_warp_menu_window, then the team and transport menus it opens),
// named after the entry texts (TEXT_ONLINE_MESSAGES_ORGANIZE_TEAM, _TRANSPORT and _CHANGE_MARKER, _JOIN_A_TEAM and
// _CREATE_A_TEAM, _CHANGE_SHIP and _CHANGE_BLOCK). The episode menu of "Create a TEAM" uses EPISODE_1 and EPISODE_2
// (TEXT_ONLINE_MESSAGES_EPISODE_1 and _EPISODE_2).
enum lobby_warp_menu_id {
    LOBBY_WARP_MENU_ORGANIZE_TEAM = 0,
    LOBBY_WARP_MENU_TRANSPORT = 1,
    LOBBY_WARP_MENU_SEND_TEXT_LIST_UNUSED = 2,
    LOBBY_WARP_MENU_CHANGE_MARKER = 3,
};

enum lobby_team_menu_id { LOBBY_TEAM_MENU_JOIN = 0, LOBBY_TEAM_MENU_CREATE = 1, LOBBY_TEAM_MENU_CLOSE_UNUSED = 2 };

enum lobby_transport_menu_id { LOBBY_TRANSPORT_MENU_CHANGE_SHIP = 0, LOBBY_TRANSPORT_MENU_CHANGE_BLOCK = 1 };

typedef char LobbyPlayerName[16];

void lobby_debug_printf_stub(const char *fmt, ...);
extern "C" {
extern const NJS_POINT2 card_list_message_window_size[1];
extern NJS_POINT2 idle_timeout_window_size[1];
// TObject::render_shadows(), for CodeWarrior's hand-built idle timer vtable below.
#ifdef __MWERKS__
void render_shadows__7TObjectFv();
#endif
}

LAYOUT_ASSERT(ProtocolGameEntriesOffset, offsetof(TProtocol, m_game_entries) == 0x1DA8);
LAYOUT_ASSERT(ProtocolEntryCountOffset, offsetof(TProtocol, m_entry_count) == 0x1920);
LAYOUT_ASSERT(ProtocolInvalidPacketOffset, offsetof(TProtocol, m_is_invalid_packet) == 0x2A);
TProtocol *TLobby::protocol_instance;
s32 TLobby::lobby_entered_flag;
s32 TLobby::room_change_pending;
s16 TLobby::pending_local_client_id;
s16 TLobby::pending_member_count;
s32 TLobby::deferred_player_setup_state;
s32 TLobby::lobby_state;
s32 TLobby::join_state_flag;
s32 TLobby::date_seconds;
s32 TLobby::event_theme_id;
s32 TLobby::card_list_selected_index;
s32 TLobby::idle_timeout_active;
s32 TLobby::block_number;
s32 TLobby::lobby_number;
s32 TLobby::join_lobby_idle_timer;
s32 TLobby::lobby_block_high;
s32 TLobby::login_pending_flag;
s32 TLobby::connection_lost;
s32 lobby_login_result_flag;
TWindowMessage *TLobby::card_list_window;
TWindowMessage *TLobby::download_list_window;
TWindowMenuIconLine *TLobby::list_window;
TObject *lobby_player_construction_window;
TWindowMessage *TLobby::current_dialog_window;
TWindowMessage *TLobby::join_entry_window_obj;
TWindowMenu *TLobby_warp_menu_window;
TWindowMenu *lobby_com_card_window;
TWindowMenu *lobby_make_team_menu_window;
TWindowMakeTeam *lobby_make_team_window;
TWindowMenu *lobby_keyboard_prompt_window;
TKeyBoardControl *lobby_keyboard_controller;
TAdScrollWinGC *lobby_scroll_text_window;
s32 TLobby::player_setup_pending;
s32 lobby_selected_game_list_index;
TLobby *TLobby::join_lobby_controller;
TWindowMessage *lobby_idle_timeout_window;

const char *lobby_class_name = "TLobby";
// Lobby server host names (each listed twice in its table).
const char join_lobby_game04_server_host[] = "game04.st-pso.games.sega.net";
const char join_lobby_ss702_server_host[] = "ss702.sonicteam.com";
const char join_lobby_ddplanet_server_host[] = "ddplanet.sega.co.jp";
LobbyServerAddress join_lobby_server_table[2] = { { join_lobby_game04_server_host, 0x238F },
                                                  { join_lobby_game04_server_host, 0x238F } };
LobbyServerAddress join_lobby_ss702_server_table[2] = { { join_lobby_ss702_server_host, 0x238C },
                                                        { join_lobby_ss702_server_host, 0x238C } };
LobbyServerAddress join_lobby_ddplanet_server_table[2] = { { join_lobby_ddplanet_server_host, 0x2329 },
                                                           { join_lobby_ddplanet_server_host, 0x2329 } };

inline TPlyJoinLobbyEntry::TPlyJoinLobbyEntry() {}

TPlyJoinLobbyEntry lobby_join_entries[CLIENT_SLOT_COUNT];
char lobby_room_title[32];
TPlyChallenge lobby_player_status_records[CLIENT_SLOT_COUNT];
char lobby_ship_name[40];
char selected_game_name[20];
LobbyPlayerName lobby_player_names[CLIENT_SLOT_COUNT];
s32 game_join_pending_clients[4];

// OnlineLobbyScene calls this copy, which sits after __sinit.
SHARED_INLINE TPlyJoinLobbyData::TPlyJoinLobbyData() {}

TPlyJoinLobbyData game_join_player_records[4];
u32 lobby_join_message_buffer[64];
char player_joined_message[128];
char lobby_idle_timeout_text_buffer[256];
u8 lobby_scroll_text_buffer[0x1000];

// CodeWarrior: the original's idle timer vtable is built by hand, ahead of this file's jump tables.
#ifdef __MWERKS__
void *lobby_idle_timer_vtable[6] = { 0,
                                     0,
                                     (void *)__dt__15TLobbyIdleTimerFv,
                                     (void *)TLobby::update_idle_timeout,
                                     (void *)render_idle_timeout,
                                     (void *)render_shadows__7TObjectFv };

extern "C" {
void *__dt__15TLobbyIdleTimerFv(void *object, s16 dtor_flags) {
    if (object != NULL) {
        *(s32 **)((s8 *)object + 0x18) = (s32 *)lobby_idle_timer_vtable;
        __dt__7TObjectFv(object, 0);
        if (dtor_flags > 0) {
            TObject::operator delete(object);
        }
    }
    return object;
}
}
#else
TLobbyIdleTimer::~TLobbyIdleTimer() {}

void TLobbyIdleTimer::run_task() {
    TLobby::update_idle_timeout(this);
}

void TLobbyIdleTimer::render() {
    render_idle_timeout();
}
#endif

TQuestThread *create_quest_stats_thread(s32 label) {
    return TQuestThread::create_in_root(label);
}

void TLobby::dispatch_by_index(s32 index) {
    if (index > 3 || index < 0) {
        index = 0;
    }
    switch (index) {
    case 0:
        clear_state();
        return;
    case 1:
        store_serial_access_key(protocol_instance->m_serial_number2, protocol_instance->m_access_key2,
                                protocol_instance->m_password);
        return;
    case 2:
        clear_serial_buffer();
        return;
    }
}

void TLobby::open_scroll_text_window(const char *text) {
    void *obj;
    if (lobby_scroll_text_window == 0) {
        strncpy((char *)lobby_scroll_text_buffer, text, sizeof(lobby_scroll_text_buffer));
        lobby_scroll_text_buffer[sizeof(lobby_scroll_text_buffer) - 1] = 0;
        lobby_scroll_text_window =
            new TAdScrollWinGC(tl_window, TAdScrollWinGC::MODE_LOBBY_TEXT, (const char *)lobby_scroll_text_buffer);
    }
    lobby_state = LOBBY_STATE_SCROLL_TEXT;
}

void TLobby::render() {
    {
        (void)(get_card_load_sequence_state());
        return;
    }
}

// C5: the server's player records for the lobby.
void TLobby::copy_player_records(TPlyChallenge *records, s32 count) {
    for (s32 i = 0; i < count; i++) {
        // Off by one: a client id of CLIENT_SLOT_COUNT gets through and writes past the table.
        if (records[i].client_id > CLIENT_SLOT_COUNT) {
            return;
        }
        lobby_player_status_records[records[i].client_id] = records[i];
    }
}

// The 88 handler: the players whose guild card number matches an entry get that arrow colour.
void apply_arrow_colors(TArrowColorList *list) {
    TArrowColorEntry *e = list->entries;
    s32 i;
    for (i = 0; i < list->header.flags; i++, e++) {
        s32 j;
        for (j = 0; j < CLIENT_SLOT_COUNT; j++) {
            TObjPlayer *p = get_player_by_client_id(j);
            if (p != NULL && p->guild_card_tag.guildcard_number == e->tag.m_guildcard_number) {
                p->set_lobby_marker(e->color);
            }
        }
    }
}

s32 TLobby::get_option_state() {
    switch (TWindowOptionCtrl::get_udp_option()) {
    case 0:
        return net_session_mode;
    case 1:
        return 0;
    case 2:
        return 1;
    default:
        return 0;
    }
}

void TLobby::install_game_join_handlers() {
    protocol_instance->m_recv_handlers.handle_64_recv_start_game3 = TLobby::handle_game_join;
    protocol_instance->m_recv_handlers.handle_65_recv_burst_game = TLobby::on_game_player_add;
}

void TLobby::clear_counters() {
    protocol_instance->m_recv_handlers.handle_64_recv_start_game3 = NULL;
    protocol_instance->m_recv_handlers.handle_65_recv_burst_game = NULL;
}

void TLobby::disconnect_protocol() {
    TProtocol *protocol;
    protocol = protocol_instance;
    if (protocol != NULL) {
        protocol->send_logout();
    }
}

void TLobby::set_lobby_event_theme(int theme) {
    event_theme_id = theme;
}

void TLobby::handle_info_board(TRecvInfoBoard *info_board) {
    init_once(info_board);
}

void TLobby::handle_choice_search_results(ChoiceSearchResultList *results) {
    store_choice_search_results(results);
}

void TLobby::handle_choice_search_options(TRecvChoiceSearchOptions *options) {
    store_choice_search_options(options);
}

void TLobby::reset_lobby_state(char *time) {
    set_clock_offset_from_server_time(time);
    protocol_instance->send_server_time_accepted();
}

void TLobby::send_game_character() {
    TPlyChoiceSearchConfig choice_search_config;
    TBlockedSenders blocked_senders;
    char c[172];
    TPlyChallenge challenge;
    TPlyText<512> auto_reply;
    CharacterSaveRecord *card;
    TAdSinglePlyChrSelectGC::init();
    card = get_character_save_record(0xFFFF);
    memset(&choice_search_config, 0, sizeof(choice_search_config));
    choice_search_config.disabled = TLobby::open_hard_keyboard(local_client_id) != 0 ? 1 : 0;
    copy_choice_search_selections(card->choice_search.entries, &choice_search_config);
    memset(c, 0, sizeof(c));
    strncpy(c, TLobby::get_info_board_text(), sizeof(c));
    memset(&blocked_senders, 0, sizeof(blocked_senders));
    ((TLobby *)&blocked_senders)->collect_active_card_ids();
    memset(&auto_reply, 0, sizeof(auto_reply));
    if (get_flag_bit0() != 0) {
        auto_reply.header.flags = 1;
        strncpy(auto_reply.text, (char *)get_card_window_area(), sizeof(auto_reply.text));
    }
    memset(&challenge, 0, sizeof(challenge));
    challenge.challenge = card->challenge;
    challenge.battle_place_count_1 = card->online_battle.place_counts[0];
    challenge.battle_place_count_2 = card->online_battle.place_counts[1];
    challenge.battle_place_count_3 = card->online_battle.place_counts[2];
    challenge.battle_place_count_4 = card->online_battle.place_counts[3];
    challenge.battle_disconnect_count = card->online_battle.disconnect_count;
    challenge.battle_reserved_count_1 = card->online_battle.reserved_counts[0];
    challenge.battle_reserved_count_2 = card->online_battle.reserved_counts[1];
    challenge.battle_reserved_value_1 = card->online_battle.reserved_values[0];
    challenge.battle_reserved_value_2 = card->online_battle.reserved_values[1];
    protocol_instance->send_update_chara_data_v2(*TAdSinglePlyChrSelectGC::get_char_index(0xFFFF), challenge,
                                                 choice_search_config, blocked_senders, auto_reply, c);
}

void TLobby::update_idle_timeout(TLobbyIdleTimer *t) {
    NJS_POINT2 tmp = idle_timeout_window_size[0];
    DateStamp ds;
    u32 limit;
    u32 elapsed;
    getDateStamp(&ds);
    DateToSeconds(&ds, &t->now);
    if (!has_window_task_root()) {
        lobby_idle_timeout_window = 0;
    }
    if (hardware_keyboard_state.has_any_key_pressed() || any_pad_input_active()) {
        t->start = t->now;
        t->state = TLobbyIdleTimer::STATE_COUNTING;
        if (lobby_idle_timeout_window != 0) {
            delete lobby_idle_timeout_window;
            lobby_idle_timeout_window = 0;
        }
    }
    t->limit = get_idle_timeout_limit(local_client_id);
    elapsed = t->now - t->start;
    switch (t->state) {
    case TLobbyIdleTimer::STATE_COUNTING:
        if (t->limit != 0 && elapsed + 30 > t->limit) {
            t->state = TLobbyIdleTimer::STATE_WARNING;
            if (lobby_idle_timeout_window == 0 && has_window_task_root()) {
                sprintf(lobby_idle_timeout_text_buffer,
                        (const char *)TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_IDLE_DISCONNECT_COUNTDOWN),
                        t->limit - elapsed);
                lobby_idle_timeout_window = TWindowMessage::create(
                    (const NJS_POINT2 *)(get_window_layout_position(202)), (const f32 *)(&tmp), 1);
                lobby_idle_timeout_window->append_line(lobby_idle_timeout_text_buffer, (int)0x80);
                lobby_idle_timeout_window->set_depth(30000.0f);
                lobby_idle_timeout_window->complete_reveal();
            }
        }
        break;
    case TLobbyIdleTimer::STATE_WARNING:
        limit = t->limit;
        if (elapsed > limit) {
            delete lobby_idle_timeout_window;
            lobby_idle_timeout_window = 0;
            idle_timeout_active = 1;
            t->queue_destruction();
        } else {
            sprintf(lobby_idle_timeout_text_buffer,
                    (const char *)TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_IDLE_DISCONNECT_COUNTDOWN),
                    limit - elapsed);
        }
        break;
    }
}

u8 *init_idle_timeout_timer(u8 *timer, TObject *parent) {
    TLobbyIdleTimer *t = (TLobbyIdleTimer *)timer;
    DateStamp date;
    // CodeWarrior: the base constructor by its linker name, then the hand-built vtable.
#ifdef __MWERKS__
    __ct__7TObjectFP7TObject(timer, parent);
    *(void ***)((s8 *)timer + 0x18) = lobby_idle_timer_vtable;
#else
    ::new (timer) TLobbyIdleTimer(parent);
#endif
    getDateStamp(&date);
    DateToSeconds(&date, &t->now);
    t->start = t->now;
    t->limit = get_idle_timeout_limit(local_client_id);
    t->state = TLobbyIdleTimer::STATE_COUNTING;
    lobby_idle_timeout_window = 0;
    return timer;
}

void TLobby::open_udp_socket_for_player(s32 client) {
    TPacket *o = new TPacket((TObject *)game_protocol_instance);
    if (o != NULL) {
        o->m_id = client;
        o->set_ip_address(game_join_player_records[client].ip_addr);
        o->m_dst_port = local_client_id + 4000;
        o->m_src_port = client + 4000;
        s32 v = o->open();
        lobby_debug_printf_stub(lobby_debug_udp_open_format, v, o->m_dst_addr.addr_bytes[0],
                                o->m_dst_addr.addr_bytes[1], o->m_dst_addr.addr_bytes[2], o->m_dst_addr.addr_bytes[3]);
    }
}

void handle_6x71_unblock_game_join(game_subcommand *) {
    TPlyJoinLobbyEntry *e;
    s32 *pend;
    TObjPlayer *p;
    s32 i;

    if (lobby_floor_reload_pending == 0) {
        p = create_player_object(local_client_id, PLAYER_CONTROL_ROLE_LOCAL,
                                 TAdSinglePlyChrSelectGC::get_char_index(0xFFFF));
        p->guild_card_tag.copy_from((PlayerGuildCardTag *)&TLobby::protocol_instance->m_guildcard_tag);
        p->reset_motion_fields();
        strncpy(lobby_player_names[local_client_id], p->get_name(), sizeof(lobby_player_names[0]));
        lobby_debug_printf_stub(lobby_debug_make_player_format, local_client_id);
        pend = game_join_pending_clients;
        for (i = 0; i < ARRAY_COUNT(game_join_pending_clients); i++) {
            if (pend[i] != 0) {
                TLobby::send_6x70_player_data(i);
                if (get_player_by_client_id(i) == NULL) {
                    e = lobby_join_entries;
                    e += i;
                    p = create_player_object(i, PLAYER_CONTROL_ROLE_REMOTE, &e->char_data);
                    p->guild_card_tag.copy_from((PlayerGuildCardTag *)&e->tag);
                    p->reset_motion_fields();
                    TLobby::open_udp_socket_for_player(i);
                    lobby_debug_printf_stub(lobby_debug_burst_player_format, i);
                } else {
                    lobby_debug_printf_stub(lobby_debug_duplicate_player_format, i);
                }
            }
            pend[i] = 0;
        }
        TLobby::protocol_instance->send_6F_burst_done();
        TAdSinglePlyChrSelectGC::load_character_from_card(0);
        TLobby::lobby_state = LOBBY_STATE_BURST_DONE;
    }
}

void TLobby::send_6x71_to_player(s32 client_id) {
    G_ClientIDHeader packet;
    packet.subcommand = SUBCMD_6x71_UNBLOCK_GAME_JOIN;
    packet.size = 1;
    packet.client_id = 0;
    bswap_client_id_header(&packet);
    ((game_command *)&packet)->send_to_client(client_id);
}

void handle_6x70_sync_player_disp_and_inventory(game_subcommand *subcommand) {
    PlayerSyncPacket *pkt = static_cast<PlayerSyncPacket *>(subcommand);
    TObjPlayer *plr;
    PlayerSyncRecord *disp;
    TObjPlayer *p;
    if (lobby_floor_reload_pending == 0 &&
        (TLobby::lobby_state == LOBBY_STATE_UI_DESTROYED || TLobby::lobby_state == LOBBY_STATE_BURST_DONE)) {
        disp = &pkt->record;
        TLobby::bswap_player_data(disp);
        if (disp->client_id != local_client_id) {
            p = get_player_by_client_id(disp->client_id);
            if (p != NULL) {
                delete p;
            }
            plr = create_remote_player_object(disp);
            strncpy(lobby_player_names[plr->get_entity_id()], plr->get_name(), sizeof(lobby_player_names[0]));
            TLobby::open_udp_socket_for_player(disp->client_id);
            lobby_debug_printf_stub(lobby_debug_create_player_format, plr->get_entity_id());
        }
    }
}

void TLobby::send_6x70_player_data(int client_id) {
    PlayerSyncRecord record;
    PlayerSyncPacket *packet;
    packet = (PlayerSyncPacket *)::operator new[](sizeof(PlayerSyncPacket));
    if (packet != NULL) {
        get_player_by_client_id(local_client_id)->fill_player_record(&packet->record);
        packet->header.subcommand = SUBCMD_6x70_SYNC_PLAYER_DISP_AND_INVENTORY;
        packet->header.size = 0;
        packet->header.client_id = local_client_id;
        packet->total_size = sizeof(PlayerSyncPacket);
        bswap_and_send_extended_subcommand(packet, client_id);
        ::operator delete[](packet);
    }
}

#pragma push
#pragma peephole off

void handle_6x6F_set_quest_flags_v2(game_subcommand *subcommand) {
    G_SetQuestFlags_V2_V3_6x6F *pkt = static_cast<G_SetQuestFlags_V2_V3_6x6F *>(subcommand);
    if (((s16)lobby_floor_reload_pending == 0) && (((s32)TLobby::lobby_state == LOBBY_STATE_UI_DESTROYED) ||
                                                   ((s32)TLobby::lobby_state == LOBBY_STATE_BURST_DONE))) {
        memcpy(quest_story_flags_by_difficulty, pkt->quest_flags, sizeof(quest_story_flags_by_difficulty));
    }
}

#pragma pop

void handle_6x6E_sync_game_state(game_subcommand *subcommand) {
    CompressedSyncPacket *pkt = static_cast<CompressedSyncPacket *>(subcommand);
    Lzss *lz;
    GameStateSyncScratch *buf;
    s32 n;
    if ((lobby_floor_reload_pending == 0) &&
        ((TLobby::lobby_state == LOBBY_STATE_UI_DESTROYED) || (TLobby::lobby_state == LOBBY_STATE_BURST_DONE))) {
        lobby_debug_printf_stub(lobby_debug_rcv_set_flag_format, pkt->total_size);
        buf = static_cast<GameStateSyncScratch *>(::operator new(sizeof(GameStateSyncScratch)));
        if (buf != 0) {
            lz = new Lzss;
            if (lz != 0) {
                lz->decode(pkt->data, pkt->total_size, buf);
                delete lz;
                buf->bswap();
                apply_floor_set_flags_packet(reinterpret_cast<FloorSetFlagsHeader *>(buf->payload),
                                             buf->floor_flags_size);
                n = buf->floor_flags_size;
                import_floor_event_flags(reinterpret_cast<s16 *>(&buf->payload[n]), buf->sync_records_size);

                if ((buf->sync_records_size && buf->sync_records_size) && buf->sync_records_size) {
                }
                n += buf->sync_records_size;
                restore_switch_table(&buf->payload[n], buf->switch_table_size);
                activate_triggered_floor_events();
            }
            ::operator delete((0, buf));
        }
    }
}

void handle_6x6D_sync_game_state(game_subcommand *subcommand) {
    CompressedSyncPacket *pkt = static_cast<CompressedSyncPacket *>(subcommand);
    s32 len;
    G_SyncItemState_6x6D_Decompressed *buf;
    Lzss *lz;
    if (lobby_floor_reload_pending == 0 &&
        (TLobby::lobby_state == LOBBY_STATE_UI_DESTROYED || TLobby::lobby_state == LOBBY_STATE_BURST_DONE)) {
        len = pkt->total_size - 8;
        lobby_debug_printf_stub(lobby_debug_rcv_item_condition_format, pkt->total_size);
        buf = (G_SyncItemState_6x6D_Decompressed *)::operator new[](0x8000);
        if (buf != NULL) {
            lz = new Lzss;
            if (lz != NULL) {
                lz->decode(pkt->data + 0, len, buf);
                delete lz;
            }
            buf->apply();
            ::operator delete[](buf);
        }
    }
}

void handle_6x6C_sync_game_state(game_subcommand *subcommand) {
    CompressedSyncPacket *pkt = static_cast<CompressedSyncPacket *>(subcommand);
    u32 r;
    QuestObjectEntry *p;
    Lzss *lz;
    s32 n;
    s32 i;
    if (lobby_floor_reload_pending == 0 &&
        (TLobby::lobby_state == LOBBY_STATE_UI_DESTROYED || TLobby::lobby_state == LOBBY_STATE_BURST_DONE)) {
        n = pkt->total_size - 8;
        lobby_debug_printf_stub(lobby_debug_rcv_object_condition_format, pkt->total_size);
        lz = new Lzss;
        if (lz != NULL) {
            r = lz->decode(pkt->data, n, quest_object_entries);
            delete lz;
            n = r >> 2;
            p = quest_object_entries;
            object_condition_count = n;
            for (i = 0; i < n; i++) {
                p[i].bswap();
            }
        }
    }
}

void handle_6x6B_sync_game_state(game_subcommand *subcommand) {
    CompressedSyncPacket *pkt = static_cast<CompressedSyncPacket *>(subcommand);
    u32 r;
    EnemyStateRecord *p;
    Lzss *lz;
    s32 n;
    s32 i;
    if (lobby_floor_reload_pending == 0 &&
        (TLobby::lobby_state == LOBBY_STATE_UI_DESTROYED || TLobby::lobby_state == LOBBY_STATE_BURST_DONE)) {
        n = pkt->total_size - 8;
        lobby_debug_printf_stub(lobby_debug_rcv_enemy_condition_format, pkt->total_size);
        lz = new Lzss;
        if (lz != NULL) {
            r = lz->decode(pkt->data, n, enemy_state_records);
            delete lz;
            n = r / sizeof(EnemyStateRecord);
            p = enemy_state_records;
            enemy_condition_count = n;
            for (i = 0; i < n; i++) {
                p[i].bswap();
            }
        }
    }
}

void send_6x6F_quest_flags(s32 client_id) {
    G_SetQuestFlags_V2_V3_6x6F packet;
    init_6x6F_quest_flags_packet(&packet);
    memcpy(packet.quest_flags, quest_story_flags_by_difficulty, sizeof(packet.quest_flags));
    TLobby::bswap_and_handle_packet(&packet, client_id);
}

void TLobby::send_6x6E_sync_game_state(int client_id) {
    s32 n;
    s32 len;
    CompressedSyncPacket *buf;
    GameStateSyncScratch *hdr;
    Lzss *lz;
    buf = (CompressedSyncPacket *)::operator new[](0x4000);
    if (buf != NULL) {
        memset(buf, 0, 0x4000);
        hdr = static_cast<GameStateSyncScratch *>(::operator new(sizeof(GameStateSyncScratch)));
        if (hdr != NULL) {
            memset(hdr, 0, sizeof(*hdr));
            hdr->floor_flags_size = serialize_area_set_flags(reinterpret_cast<FloorSetFlagsPayload *>(hdr->payload));
            n = hdr->floor_flags_size;
            hdr->sync_records_size = export_floor_event_flags(reinterpret_cast<s16 *>(&hdr->payload[n]));
            n += hdr->sync_records_size;
            hdr->switch_table_size = copy_switch_table(&hdr->payload[n]);
            n += hdr->switch_table_size;
            hdr->total_size = n;
            hdr->bswap();
            lz = new Lzss;
            if (lz != NULL) {
                len = lz->encode(hdr, n, buf->data);
                delete lz;
            }
            ::operator delete(hdr);
        }
        buf->header.subcommand = SUBCMD_6x6E_SYNC_SET_FLAG_STATE;
        buf->header.size = 0;
        buf->header.unused = 0;
        buf->total_size = ((len + 3) & ~3) + 8;
        bswap_and_send_extended_subcommand(buf, client_id);
        ::operator delete[](buf);
    }
}

void TLobby::send_6x6D_item_state(s32 client) {
    s32 n;
    s32 len;
    CompressedSyncPacket *buf;
    G_SyncItemState_6x6D_Decompressed *src;
    Lzss *lz;
    buf = (CompressedSyncPacket *)::operator new[](0x8000);
    if (buf != NULL) {
        memset(buf, 0, 0x8000);
        src = (G_SyncItemState_6x6D_Decompressed *)::operator new[](0x8000);
        if (src != NULL) {
            memset(src, 0, 0x8000);
            n = src->write();
            lz = new Lzss;
            if (lz != NULL) {
                len = lz->encode(src, n, buf->data);
                delete lz;
            }
            ::operator delete[](src);
        }
        buf->header.subcommand = SUBCMD_6x6D_SYNC_ITEM_STATE;
        buf->header.size = 0;
        buf->header.unused = 0;
        buf->total_size = ((len + 3) & ~3) + 8;
        bswap_and_send_extended_subcommand(buf, client);
        ::operator delete[](buf);
    }
}

void TLobby::send_compressed_packet_6c(s32 client) {
    QuestObjectEntry *src;
    s32 len;
    u32 size;
    CompressedSyncPacket *buf;
    Lzss *lz;
    u32 n;
    QuestObjectEntry *p;
    u32 i;
    buf = (CompressedSyncPacket *)::operator new[](0x8000);
    if (buf != NULL) {
        memset(buf, 0, 0x8000);
        lz = new Lzss;
        if (lz != NULL) {
            src = quest_object_entries;
            size = object_condition_count * 4;
            n = size / 4;
            p = (QuestObjectEntry *)::operator new[](size);
            memcpy(p, src, size);
            for (i = 0; i < n; i++) {
                p[i].bswap();
            }
            len = lz->encode(p, size, buf->data);
            delete[] p;
            delete lz;
            buf->header.subcommand = SUBCMD_6x6C_SYNC_OBJECT_STATE;
            buf->header.size = 0;
            buf->header.unused = 0;
            buf->total_size = ((len + 3) & ~3) + 8;
            bswap_and_send_extended_subcommand(buf, client);
        }
        ::operator delete[](buf);
    }
}

void TLobby::send_cmd_6B(s32 client) {
    EnemyStateRecord *src;
    s32 len;
    u32 size;
    CompressedSyncPacket *buf;
    Lzss *lz;
    u32 n;
    EnemyStateRecord *p;
    u32 i;
    buf = (CompressedSyncPacket *)::operator new[](0x8000);
    if (buf != NULL) {
        memset(buf, 0, 0x8000);
        lz = new Lzss;
        if (lz != NULL) {
            src = enemy_state_records;
            size = enemy_condition_count * sizeof(EnemyStateRecord);
            n = size / sizeof(EnemyStateRecord);
            p = new EnemyStateRecord[n];
            memcpy(p, src, size);
            for (i = 0; i < n; i++) {
                p[i].bswap();
            }
            len = lz->encode(p, size, buf->data);
            delete[] p;
            delete lz;
            buf->header.subcommand = SUBCMD_6x6B_SYNC_ENEMY_STATE;
            buf->header.size = 0;
            buf->header.unused = 0;
            buf->total_size = ((len + 3) & ~3) + 8;
            bswap_and_send_extended_subcommand(buf, client);
        }
        ::operator delete[](buf);
    }
}

void show_card_list_message(TPlyText<288> &info) {
    if (TLobby::card_list_window != 0) {
        TLobby::card_list_window->close();
        TLobby::card_list_window = 0;
    }
    if (TLobby::lobby_state == LOBBY_STATE_CARD_LIST) {
        NJS_POINT2 p = card_list_message_window_size[0];
        TLobby::card_list_window =
            TWindowMessage::create((const NJS_POINT2 *)(get_window_layout_position(201)), (const f32 *)(&p), 1);
        TLobby::card_list_window->append_line(info.text, (int)3);
        TLobby::card_list_window->set_depth(37000.0f);
    }
}

#pragma defer_codegen on

void TLobby::show_seq_phase_message(int id) {
    if (current_dialog_window == 0) {
        NJS_POINT2 tmp = { 342.0f, 144.0f };
        current_dialog_window = create_message_window_for_size((NJS_POINT2 *)get_window_layout_position(193), &tmp);
        current_dialog_window->set_depth(30001.0f);
    }
    current_dialog_window->append_line((TLobby::get_seq_phase(id)), (int)1);
}

void show_dialog_value_line(const char *text) {
    if (TLobby::current_dialog_window == 0) {
        NJS_POINT2 tmp = { 342.0f, 144.0f };
        TLobby::current_dialog_window =
            create_message_window_for_size((NJS_POINT2 *)get_window_layout_position(193), &tmp);
        TLobby::current_dialog_window->set_depth(30001.0f);
    }
    TLobby::current_dialog_window->append_line(text, (int)1);
}

void TLobby::close_com_card_window() {
    if (current_dialog_window != 0U) {
        current_dialog_window->close();
        current_dialog_window = 0U;
    }
}

void show_join_entry_message(s32 id) {
    if (TLobby::join_entry_window_obj == 0) {
        NJS_POINT2 tmp = { 558.0f, 224.0f };
        TLobby::join_entry_window_obj =
            create_message_window_for_size((NJS_POINT2 *)get_window_layout_position(194), &tmp);
    }
    TLobby::join_entry_window_obj->append_line((TLobby::get_seq_phase(id)), (int)1);
}

void TLobby::run_task() {
    s32 r;
    switch ((u32)lobby_state) {
    case LOBBY_STATE_TEAM_SELECT:
        handle_team_select();
        break;
    case 2:
        handle_team_select();
        break;
    case LOBBY_STATE_WARP_MENU:
        handle_warp_menu_input();
        break;
    case LOBBY_STATE_TEAM_MENU:
        update_menu_window();
        break;
    case LOBBY_STATE_GAME_LIST:
        update_game_list_menu();
        break;
    case LOBBY_STATE_KEYBOARD:
        handle_comcard_window();
        break;
    case LOBBY_STATE_MAKE_TEAM_WINDOW:
        handle_create_game_window();
        break;
    case LOBBY_STATE_SHIP_BLOCK_MENU:
        handle_com_card();
        break;
    case LOBBY_STATE_SHIP_SELECT:
        update_ship_select_window();
        break;
    case LOBBY_STATE_BLOCK_SELECT:
        update_block_jump_list();
        break;
    case LOBBY_STATE_CONNECTION_LOST:
        queue_join_entry_exit_on_input(this);
        return;
    case LOBBY_STATE_MESSAGE:
        update();
        break;
    case LOBBY_STATE_CARD_LIST:
        update_card_list_window();
        break;
    case LOBBY_STATE_ERROR_MESSAGE:
        update_short_list();
        break;
    case LOBBY_STATE_LOBBY_TEXT:
        handle_short_list_input();
        break;
    case LOBBY_STATE_GAME_LIST_SELECT:
        handle_game_list_select();
        break;
    case LOBBY_STATE_MAKE_TEAM_MENU:
        update_make_team_menu();
        break;
    case LOBBY_STATE_SCROLL_TEXT:
        update_scroll_close();
        break;
    case LOBBY_STATE_ARROW_MENU:
        update_com_card_window();
        break;
    case LOBBY_STATE_DEFERRED_SETUP:
        return;
    }
    if (quest_download_active != 0) {
        update_network_wait_icon();
    }
    r = query_task_active();
    if (protocol_instance->m_is_invalid_packet != 0 || get_link_status() == 0 || r < 0) {
        protocol_instance->m_is_invalid_packet = 0;
        close_windows_and_reset();
        if (r < 0) {
            TLobby::update_state();
            return;
        }
        while (poll_memcard_result((s8)TAdSinglePlyChrSelectGC::get_chr_select_state()) == MEMCARD_RESULT_BUSY) {
        }
        update_state_with_location();
    }
}

void TLobby::handle_team_select() {
    s32 idx;
    if (list_window != 0U) {
        if (list_window->is_decided()) {
            idx = list_window->get_cursor_value();
            list_window->close();
            list_window = 0U;
            protocol_instance->send_action(protocol_instance->m_game_entries[idx],
                                           (char *)lobby_window_title_taisen_team, "");
            TLobby::close_and_set_state_12();
            return;
        }
        if (controller_input_state.sources[0]->pressed & BUTTON_X) {
            idx = list_window->get_cursor_value();
            protocol_instance->send_info(protocol_instance->m_game_entries[idx].tag);
        }
    }
}

void TLobby::handle_game_list_select() {
    s32 cursor_value;

    if (list_window != 0U) {
        if (list_window->is_decided()) {
            cursor_value = list_window->get_cursor_value();
            list_window->close();
            list_window = 0U;
            protocol_instance->send_action(protocol_instance->m_game_entries[cursor_value], "", "");
            TLobby::close_and_set_state_12();
            return;
        }
        if (list_window->is_cancelled()) {
            list_window->close();
            list_window = 0U;
            TLobby::close_all_windows();
        }
    }
}

void TLobby::handle_warp_menu_input() {
    s32 selected_menu_value;

    if (TLobby_warp_menu_window != NULL) {
        if (TLobby_warp_menu_window->is_decided()) {
            selected_menu_value = TLobby_warp_menu_window->get_selected_value();
            switch (selected_menu_value) {
            case LOBBY_WARP_MENU_ORGANIZE_TEAM:
                TLobby::create_warp_menu();
                return;
            case LOBBY_WARP_MENU_TRANSPORT:
                TLobby::open_warp_menu();
                return;
            case LOBBY_WARP_MENU_SEND_TEXT_LIST_UNUSED:
                TLobby::close_and_send_text_list();
                return;
            case LOBBY_WARP_MENU_CHANGE_MARKER:
                TLobby::open_city_warp_menu();
                return;
            }
        } else if (TLobby_warp_menu_window->is_cancelled()) {
            TLobby::close_all_windows();
        }
    } else {
        TLobby::close_all_windows();
    }
}

void TLobby::update_menu_window() {
    s32 selected_menu_value;

    if (lobby_com_card_window != NULL) {
        selected_menu_value = lobby_com_card_window->get_selected_value();
        if (lobby_com_card_window->is_decided()) {
            switch (selected_menu_value) {
            case LOBBY_TEAM_MENU_JOIN:
                TLobby::request_game_list();
                return;
            case LOBBY_TEAM_MENU_CREATE:
                TLobby::open_menu_window();
                return;
            case LOBBY_TEAM_MENU_CLOSE_UNUSED:
                // The callee is called with no argument here; the (void *) in its symbol is a guess
                ((void (*)())(void (*)(void *))TLobby::close_all_windows)();
                return;
            }
        } else if (lobby_com_card_window->is_cancelled()) {
            TLobby::close_all_windows();
        }
    } else {
        TLobby::close_all_windows();
    }
}

void TLobby::update_game_list_menu() {
    if (list_window != 0U) {
        if (list_window->is_decided()) {
            lobby_selected_game_list_index = list_window->get_cursor_value();
            list_window->close();
            list_window = 0U;
            if (protocol_instance->m_game_entries[lobby_selected_game_list_index].flags & 2) {
                TLobby::open_keyboard_window();
                return;
            }
            protocol_instance->send_action(protocol_instance->m_game_entries[lobby_selected_game_list_index], "", "");
            TLobby::destroy_lobby_ui();
            return;
        }
        if (list_window->is_cancelled()) {
            list_window->close();
            list_window = 0U;
            TLobby::close_all_windows();
            return;
        }
        if (controller_input_state.sources[0]->pressed & BUTTON_X) {
            lobby_selected_game_list_index = list_window->get_cursor_value();
            if (lobby_selected_game_list_index < protocol_instance->m_entry_count) {
                protocol_instance->send_info(protocol_instance->m_game_entries[lobby_selected_game_list_index].tag);
            }
        }
    }
}

void TLobby::handle_com_card() {
    s32 selected_value;

    if (lobby_com_card_window != NULL) {
        if (lobby_com_card_window->is_decided()) {
            TLobby::close_com_card_window();
            selected_value = lobby_com_card_window->get_selected_value();
            switch (selected_value) {
            case LOBBY_TRANSPORT_MENU_CHANGE_SHIP:
                TLobby::return_to_main_menu();
                return;
            case LOBBY_TRANSPORT_MENU_CHANGE_BLOCK:
                TLobby::close_menu_windows();
                return;
            }
        } else if (lobby_com_card_window->is_cancelled()) {
            TLobby::close_all_windows();
        }
    } else {
        TLobby::close_all_windows();
    }
}

void TLobby::update_ship_select_window() {
    s32 idx;
    if (list_window != 0U) {
        if (list_window->is_decided()) {
            idx = list_window->get_cursor_value();
            list_window->close();
            list_window = 0U;
            protocol_instance->send_action(protocol_instance->m_game_entries[idx], (char *)lobby_window_title_ship_jump,
                                           "");
            TLobby::close_and_set_state_12();
            return;
        }
        if (controller_input_state.sources[0]->pressed & BUTTON_X) {
            idx = list_window->get_cursor_value();
            protocol_instance->send_info(protocol_instance->m_game_entries[idx].tag);
        }
    }
}

void TLobby::update_block_jump_list() {
    s32 idx;
    if (list_window != 0U) {
        if (list_window->is_decided()) {
            idx = list_window->get_cursor_value();
            list_window->close();
            list_window = 0U;
            protocol_instance->send_action(protocol_instance->m_game_entries[idx],
                                           (char *)lobby_window_title_block_jump, "");
            TLobby::close_and_set_state_12();
            return;
        }
        if (controller_input_state.sources[0]->pressed & BUTTON_X) {
            idx = list_window->get_cursor_value();
            protocol_instance->send_info(protocol_instance->m_game_entries[idx].tag);
        }
    }
}

void queue_join_entry_exit_on_input(TObject *task) {
    if ((controller_input_state.sources[0]->pressed & BUTTON_START) || TLobby::join_lobby_idle_timer++ > 3600) {
        TAdSinglePlyChrSelectGC::init();
        set_queued_main_phase(MAIN_PHASE_TITLE);
        request_main_phase(MAIN_PHASE_CHAR_SELECT);
        task->queue_destruction();
    }
}

void TLobby::update() {
    if (join_entry_window_obj != 0U) {
        if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_START)) {
            if (!((TWindowMessagePage *)join_entry_window_obj)->is_message_window_ready()) {
                join_entry_window_obj->complete_reveal();
            } else {
                join_entry_window_obj->close();
                join_entry_window_obj = 0U;
                TLobby::close_all_windows();
                protocol_instance->send_server_time_accepted();
            }
        }
    } else {
        TLobby::close_all_windows();
    }
    reset_controller_input_state();
}

void TLobby::handle_create_game_window() {
    const char *name;
    const char *password;
    u8 battle_mode;
    u8 difficulty;
    u8 challenge_mode;
    s32 episode;

    if (lobby_make_team_window != NULL) {
        if (lobby_make_team_window->test_flag_1d_bit0()) {
            name = lobby_make_team_window->get_name();
            if (name != NULL) {
                password = lobby_make_team_window->get_comment();
                battle_mode = (s8)lobby_make_team_window->read_mode() == GAME_PLAY_MODE_BATTLE;
                difficulty = lobby_make_team_window->is_enabled();
                challenge_mode = (s8)lobby_make_team_window->get_mode() == GAME_PLAY_MODE_CHALLENGE;
                episode = lobby_make_team_window->get_kind();
                protocol_instance->send_create_game((char *)name, (char *)password, difficulty, battle_mode,
                                                    challenge_mode, episode);
                TLobby::destroy_lobby_ui();
                return;
            }
            TLobby::close_all_windows();
            return;
        }
        if (lobby_make_team_window->test_flag_1d_bit1()) {
            TLobby::close_all_windows();
        }
    }
}

void TLobby::update_make_team_menu() {
    s32 selected_menu_value;
    static s32 last_selection = 0;
    if (lobby_make_team_menu_window != NULL) {
        selected_menu_value = lobby_make_team_menu_window->get_selected_value();
        if (last_selection != selected_menu_value) {
            last_selection = selected_menu_value;
            switch (selected_menu_value) {
            case EPISODE_1:
                TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_CREATE_EPISODE_1_TEAM);
                break;
            case EPISODE_2:
                TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_CREATE_EPISODE_2_TEAM);
                break;
            }
        }
        if (lobby_make_team_menu_window->is_decided()) {
            lobby_make_team_menu_window->close();
            lobby_make_team_menu_window = NULL;
            TLobby::close_com_card_window();
            if (TLobby_warp_menu_window != NULL) {
                TLobby_warp_menu_window->close();
                TLobby_warp_menu_window = NULL;
            }
            if (lobby_com_card_window != NULL) {
                lobby_com_card_window->close();
                lobby_com_card_window = NULL;
            }
            switch (selected_menu_value) {
            case EPISODE_1:
                TLobby::open_make_team_window(1);
                return;
            case EPISODE_2:
                TLobby::open_make_team_window(2);
                return;
            }
        } else if (lobby_make_team_menu_window->is_cancelled()) {
            TLobby::close_all_windows();
        }
    }
}

void TLobby::handle_comcard_window() {
    char *text;

    if (lobby_keyboard_controller != NULL) {
        if (lobby_keyboard_controller->is_cancelled()) {
            lobby_keyboard_controller->queue_destruction();
            lobby_keyboard_controller = NULL;
            TLobby::close_all_windows();
            return;
        }
        if (lobby_keyboard_controller->is_confirmed()) {
            text = lobby_keyboard_controller->realloc_buffer();
            protocol_instance->send_action(protocol_instance->m_game_entries[lobby_selected_game_list_index], "", text);
            delete[] text;
            lobby_keyboard_controller->queue_destruction();
            lobby_keyboard_controller = NULL;
            lobby_keyboard_prompt_window->close();
            lobby_keyboard_prompt_window = NULL;
            TLobby::destroy_lobby_ui();
        }
    }
}

GameListEntry::GameListEntry() {}

void TLobby::update_card_list_window() {
    s32 sel;
    u32 btn;
    if (list_window == 0) {
        return;
    }
    if (list_window->is_decided()) {
        sel = list_window->get_cursor_value();
        list_window->close();
        list_window = 0;
        GameListEntry e;
        __as__16TPlyGuildCardTagFRC16TPlyGuildCardTag(&e, &protocol_instance->m_quest_entries[sel]);
        protocol_instance->send_action(e, "", "");
        if (card_list_window != 0) {
            card_list_window->close();
            card_list_window = 0;
        }
        TLobby::close_all_windows();
        return;
    }
    if (download_list_window != 0) {
        sel = list_window->get_cursor_value();
        if (sel != card_list_selected_index) {
            download_list_window->append_line(protocol_instance->m_quest_entries[sel].short_description, (int)3);
            download_list_window->complete_reveal();
            if (card_list_window != 0) {
                card_list_window->close();
                card_list_window = 0;
            }
            card_list_selected_index = sel;
            return;
        }
    }
    btn = controller_input_state.sources[0]->pressed;
    if (btn & BUTTON_X) {
        sel = list_window->get_cursor_value();
        GameListEntry e2;
        __as__16TPlyGuildCardTagFRC16TPlyGuildCardTag(&e2, &protocol_instance->m_quest_entries[sel]);
        protocol_instance->send_info(e2.tag);
    } else if (btn & BUTTON_B) {
        if (card_list_window != 0) {
            card_list_window->close();
            card_list_window = 0;
        } else {
            TLobby::return_to_main_menu();
        }
    }
}

void TLobby::update_short_list() {
    ControllerInputContext *context;

    if (download_list_window != NULL) {
        context = &controller_input_state.controllers[0];
        if (test_pressed_buttons_packed(context, BUTTON_A)) {
            if (!((TWindowMessagePage *)download_list_window)->is_message_window_ready()) {
                download_list_window->complete_reveal();
            } else {
                download_list_window->close();
                download_list_window = 0U;
                TLobby::close_all_windows();
            }
        } else if (test_pressed_buttons_packed(context, BUTTON_B)) {
            download_list_window->close();
            download_list_window = 0U;
            TLobby::close_all_windows();
        }
    } else {
        TLobby::close_all_windows();
    }
    reset_controller_input_state();
}

void TLobby::handle_short_list_input() {
    ControllerInputContext *context;

    if (join_entry_window_obj != 0U) {
        context = &controller_input_state.controllers[0];
        if (test_pressed_buttons_packed(context, BUTTON_A)) {
            if (!((TWindowMessagePage *)join_entry_window_obj)->is_message_window_ready()) {
                join_entry_window_obj->complete_reveal();
            } else {
                join_entry_window_obj->close();
                join_entry_window_obj = 0U;
                TLobby::close_all_windows();
            }
        } else if (test_pressed_buttons_packed(context, BUTTON_B)) {
            join_entry_window_obj->close();
            join_entry_window_obj = 0U;
            TLobby::close_all_windows();
        }
    } else {
        TLobby::close_all_windows();
    }
    reset_controller_input_state();
}

void TLobby::update_scroll_close() {
    if (lobby_scroll_text_window != NULL) {
        if (test_pressed_buttons_packed(&controller_input_state.controllers[0], BUTTON_B | BUTTON_A | BUTTON_START)) {
            lobby_scroll_text_window->close();
            lobby_scroll_text_window = NULL;
            TLobby::destroy_lobby_ui();
            reset_controller_input_state();
            protocol_instance->send_message_box_closed();
        }
    } else {
        TLobby::close_all_windows();
    }
}

void TLobby::close_all_windows() {
    if (card_list_window != NULL) {
        card_list_window->close();
        card_list_window = 0U;
    }
    if (download_list_window != NULL) {
        download_list_window->close();
        download_list_window = 0U;
    }
    if (list_window != NULL) {
        list_window->close();
        list_window = 0U;
    }
    if (current_dialog_window != 0U) {
        current_dialog_window->close();
        current_dialog_window = 0U;
    }
    if (join_entry_window_obj != 0U) {
        join_entry_window_obj->close();
        join_entry_window_obj = 0U;
    }
    if (TLobby_warp_menu_window != NULL) {
        TLobby_warp_menu_window->close();
        TLobby_warp_menu_window = NULL;
    }
    if (lobby_com_card_window != NULL) {
        lobby_com_card_window->close();
        lobby_com_card_window = NULL;
    }
    if (lobby_make_team_menu_window != NULL) {
        lobby_make_team_menu_window->close();
        lobby_make_team_menu_window = NULL;
    }
    if (lobby_make_team_window != NULL) {
        lobby_make_team_window->queue_destruction();
        lobby_make_team_window = NULL;
    }
    if (lobby_keyboard_prompt_window != NULL) {
        lobby_keyboard_prompt_window->queue_destruction();
        lobby_keyboard_prompt_window = NULL;
    }
    if (lobby_keyboard_controller != NULL) {
        lobby_keyboard_controller->queue_destruction();
        lobby_keyboard_controller = NULL;
    }
    if (lobby_scroll_text_window != NULL) {
        lobby_scroll_text_window->queue_destruction();
        lobby_scroll_text_window = NULL;
    }
    TLobby::update_player_window();
    lobby_state = LOBBY_STATE_IDLE;
}

void TLobby::destroy_lobby_ui() {
    if (card_list_window != NULL) {
        card_list_window->close();
        card_list_window = NULL;
    }
    if (download_list_window != NULL) {
        download_list_window->close();
        download_list_window = NULL;
    }
    if (list_window != NULL) {
        list_window->close();
        list_window = NULL;
    }
    if (current_dialog_window != NULL) {
        current_dialog_window->close();
        current_dialog_window = NULL;
    }
    if (join_entry_window_obj != NULL) {
        join_entry_window_obj->close();
        join_entry_window_obj = NULL;
    }
    if (TLobby_warp_menu_window != NULL) {
        TLobby_warp_menu_window->close();
        TLobby_warp_menu_window = NULL;
    }
    if (lobby_com_card_window != NULL) {
        lobby_com_card_window->close();
        lobby_com_card_window = NULL;
    }
    if (lobby_make_team_menu_window != NULL) {
        lobby_make_team_menu_window->close();
        lobby_make_team_menu_window = NULL;
    }
    if (lobby_make_team_window != NULL) {
        lobby_make_team_window->queue_destruction();
        lobby_make_team_window = NULL;
    }
    if (lobby_keyboard_prompt_window != NULL) {
        lobby_keyboard_prompt_window->queue_destruction();
        lobby_keyboard_prompt_window = NULL;
    }
    if (lobby_scroll_text_window != NULL) {
        lobby_scroll_text_window->queue_destruction();
        lobby_scroll_text_window = NULL;
    }
    lobby_state = LOBBY_STATE_UI_DESTROYED;
}

void TLobby::set_menu_mode_0() {
    TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_SELECT_SHIP);
    lobby_state = LOBBY_STATE_TEAM_SELECT;
}

void TLobby::set_menu_mode_1() {
    TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_SELECT_BLOCK);
    lobby_state = LOBBY_STATE_TEAM_SELECT;
}

void TLobby::set_menu_mode_2() {
    TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_INFORMATION_WINDOW);
    lobby_state = LOBBY_STATE_GAME_LIST_SELECT;
}

void TLobby::open_lobby_warp_menu() {
    const NJS_POINT2 *window_layout_position;
    TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_INFORMATION_COUNTER);
    window_layout_position = get_window_layout_position(180);
    if ((s32)lobby_number < 13) {
        TLobby_warp_menu_window = create_window_menu_default(window_layout_position, 2);
        TLobby_warp_menu_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_ORGANIZE_TEAM), 6,
                                                LOBBY_WARP_MENU_ORGANIZE_TEAM);
        TLobby_warp_menu_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_TRANSPORT), 6,
                                                LOBBY_WARP_MENU_TRANSPORT);
    } else {
        TLobby_warp_menu_window = create_window_menu_default(window_layout_position, 3);
        TLobby_warp_menu_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_ORGANIZE_TEAM), 6,
                                                LOBBY_WARP_MENU_ORGANIZE_TEAM);
        TLobby_warp_menu_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_TRANSPORT), 6,
                                                LOBBY_WARP_MENU_TRANSPORT);
        TLobby_warp_menu_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_CHANGE_MARKER), 6,
                                                LOBBY_WARP_MENU_CHANGE_MARKER);
    }
    TLobby_warp_menu_window->calc_window_size();
    TLobby_warp_menu_window->align_menu_entry_positions();
    TLobby_warp_menu_window->set_ready_flag();
    TLobby::init_player_window_effect();
    lobby_state = LOBBY_STATE_WARP_MENU;
}

void update_state_with_location(void) {
    if (TLobby::join_lobby_controller != NULL) {
        if ((s32)TLobby::player_setup_pending == 0) {
            if ((s32)TLobby::lobby_state != LOBBY_STATE_CONNECTION_LOST) {
                sprintf((char *)lobby_join_message_buffer,
                        (const char *)TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_LINE_DISCONNECTED), lobby_room_title);
                show_dialog_value_line((const char *)lobby_join_message_buffer);
                TLobby::current_dialog_window->reparent_to_main_ctrl();
                TLobby::init_player_window_effect();
                TLobby::join_lobby_idle_timer = 0;
                TLobby::lobby_state = LOBBY_STATE_CONNECTION_LOST;
                if (TLobby::protocol_instance != NULL) {
                    TLobby::protocol_instance->m_is_invalid_packet |= 1;
                }
            }
        } else {
            TLobby::deferred_player_setup_state = DEFERRED_SETUP_UPDATE_LOCATION;
            TLobby::lobby_state = LOBBY_STATE_DEFERRED_SETUP;
        }
        TLobby::connection_lost = 1;
    }
}

void TLobby::update_state() {
    if (join_lobby_controller != NULL) {
        if ((s32)player_setup_pending == 0) {
            if ((s32)lobby_state != LOBBY_STATE_CONNECTION_LOST) {
                TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_DHCP_LEASE_LOST);
                current_dialog_window->reparent_to_main_ctrl();
                TLobby::init_player_window_effect();
                join_lobby_idle_timer = 0;
                lobby_state = LOBBY_STATE_CONNECTION_LOST;
                if (protocol_instance != NULL) {
                    protocol_instance->m_is_invalid_packet |= 1;
                }
            }
        } else {
            deferred_player_setup_state = DEFERRED_SETUP_UPDATE_LOCATION;
            lobby_state = LOBBY_STATE_DEFERRED_SETUP;
        }
        TLobby::connection_lost = 1;
    }
}

void TLobby::reset_state(int msg) {
    show_join_entry_message(msg);
    TLobby::init_player_window_effect();
    join_lobby_idle_timer = 0;
    lobby_state = LOBBY_STATE_CONNECTION_LOST;
    TLobby::connection_lost = 1;
}

void TLobby::close_and_set_state_13(int msg) {
    show_join_entry_message(msg);
    TLobby::init_player_window_effect();
    lobby_state = LOBBY_STATE_MESSAGE;
}

void TLobby::create_warp_menu() {
    const NJS_POINT2 *window_layout_position;
    TLobby_warp_menu_window->open();
    window_layout_position = get_window_layout_position(181);
    lobby_com_card_window = create_window_menu_default(window_layout_position, 2);
    lobby_com_card_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_JOIN_A_TEAM), 6,
                                          LOBBY_TEAM_MENU_JOIN);
    lobby_com_card_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_CREATE_A_TEAM), 6,
                                          LOBBY_TEAM_MENU_CREATE);
    lobby_com_card_window->calc_window_size();
    lobby_com_card_window->align_menu_entry_positions();
    lobby_com_card_window->set_ready_flag();
    lobby_state = LOBBY_STATE_TEAM_MENU;
}

void TLobby::request_game_list() {
    TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_SELECT_TEAM);
    if (TLobby_warp_menu_window != NULL) {
        TLobby_warp_menu_window->close();
        TLobby_warp_menu_window = NULL;
    }
    if (lobby_com_card_window != NULL) {
        lobby_com_card_window->close();
        lobby_com_card_window = NULL;
    }
    protocol_instance->send_game_list();
    lobby_state = LOBBY_STATE_GAME_LIST;
}

void TLobby::open_menu_window() {
    TWindowMenu *menu = lobby_com_card_window;
    if (menu != NULL) {
        menu->open();
    }
    TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_CREATE_EPISODE_1_TEAM);
    lobby_make_team_menu_window = create_window_menu_default(get_window_layout_position(182), 2);
    lobby_make_team_menu_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_EPISODE_1), 6, EPISODE_1);
    lobby_make_team_menu_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_EPISODE_2), 6, EPISODE_2);
    lobby_make_team_menu_window->calc_window_size();
    lobby_make_team_menu_window->align_menu_entry_positions();
    lobby_make_team_menu_window->set_ready_flag();
    lobby_make_team_menu_window->set_selected_index(0);
    lobby_state = LOBBY_STATE_MAKE_TEAM_MENU;
}

void TLobby::open_make_team_window(int mode) {
    lobby_make_team_window = new TWindowMakeTeam((TObject *)join_lobby_controller, mode);
    lobby_state = LOBBY_STATE_MAKE_TEAM_WINDOW;
}

void TLobby::close_all_windows(void *) {
    TLobby::close_all_windows();
}

void TLobby::open_warp_menu() {
    const NJS_POINT2 *window_layout_position;
    TLobby_warp_menu_window->open();
    window_layout_position = get_window_layout_position(181);
    lobby_com_card_window = create_window_menu_default(window_layout_position, 2);
    lobby_com_card_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_CHANGE_SHIP), 6,
                                          LOBBY_TRANSPORT_MENU_CHANGE_SHIP);
    lobby_com_card_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_CHANGE_BLOCK), 6,
                                          LOBBY_TRANSPORT_MENU_CHANGE_BLOCK);
    lobby_com_card_window->calc_window_size();
    lobby_com_card_window->align_menu_entry_positions();
    lobby_com_card_window->set_ready_flag();
    lobby_state = LOBBY_STATE_SHIP_BLOCK_MENU;
}

void TLobby::return_to_main_menu() {
    TWindowBase *t;

    TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_SELECT_TRANSPORT_SHIP);
    t = TLobby_warp_menu_window;
    if (t != NULL) {
        t->close();
        TLobby_warp_menu_window = NULL;
    }
    t = lobby_com_card_window;
    if (t != NULL) {
        t->close();
        lobby_com_card_window = NULL;
    }
    t = download_list_window;
    if (t != NULL) {
        t->close();
        download_list_window = 0U;
    }
    t = card_list_window;
    if (t != NULL) {
        t->close();
        card_list_window = 0U;
    }
    t = list_window;
    if (t != NULL) {
        t->close();
        list_window = 0U;
    }
    protocol_instance->m_recv_handlers.handle_07_A0_A1_recv_dir_list = TLobby::open_ship_block_select_menu;
    protocol_instance->send_ship_list_request();
    lobby_state = LOBBY_STATE_SHIP_SELECT;
}

void TLobby::close_menu_windows() {
    TLobby::show_seq_phase_message(TEXT_ONLINE_MESSAGES_SELECT_TRANSPORT_SHIP);
    TLobby_warp_menu_window->close();
    TLobby_warp_menu_window = NULL;
    lobby_com_card_window->close();
    lobby_com_card_window = NULL;
    protocol_instance->m_recv_handlers.handle_07_A0_A1_recv_dir_list = TLobby::open_ship_block_select_menu;
    protocol_instance->send_block_list_request();
    lobby_state = LOBBY_STATE_BLOCK_SELECT;
}

void TLobby::close_and_send_text_list() {
    TLobby::close_all_windows();
    TLobby::init_player_window_effect();
    protocol_instance->send_text_list();
}

void TLobby::open_keyboard_window() {
    const NJS_POINT2 *window_layout_position;

    if (current_dialog_window != 0U) {
        current_dialog_window->close();
        current_dialog_window = 0U;
    }
    if (lobby_keyboard_prompt_window == NULL) {
        static const char *blank_entry = " ";
        window_layout_position = get_window_layout_position(195);
        lobby_keyboard_prompt_window = create_window_menu_default(window_layout_position, 2);
        lobby_keyboard_prompt_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_INPUT_PASSWORD), 2, 0);
        lobby_keyboard_prompt_window->add_text_entry(blank_entry, 2, 1);
        lobby_keyboard_prompt_window->calc_window_size();
        lobby_keyboard_prompt_window->align_menu_entry_positions();
        lobby_keyboard_prompt_window->disable_input();
    }
    lobby_keyboard_controller = new TKeyBoardControl(join_lobby_controller, 16, 0, 0, local_client_id);
    lobby_keyboard_controller->set_sub_position((u8 *)(get_window_layout_position(196)));
    lobby_keyboard_controller->set_hard_position((u8 *)get_window_layout_position(197));
    lobby_state = LOBBY_STATE_KEYBOARD;
}

void TLobby::close_and_set_state_12() {
    TLobby::close_all_windows();
    TLobby::init_player_window_effect();
    lobby_state = LOBBY_STATE_ACTION_SENT;
}

void TLobby::send_room_change(int idx) {
    room_change_pending = 1;
    TLobby::init_player_window_effect();
    protocol_instance->send_room_change(idx);
    lobby_state = LOBBY_STATE_ROOM_CHANGE;
}

void TLobby::open_city_warp_menu() {
    const NJS_POINT2 *window_layout_position;
    TLobby_warp_menu_window->open();
    window_layout_position = get_window_layout_position(181);
    lobby_com_card_window = create_window_menu_default(window_layout_position, 5);
    lobby_com_card_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_MARKER_NONE), 6, 0);
    lobby_com_card_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_MARKER_RED), 6, 1);
    lobby_com_card_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_MARKER_BLUE), 6, 2);
    lobby_com_card_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_MARKER_GREEN), 6, 3);
    lobby_com_card_window->add_text_entry(TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_MARKER_YELLOW), 6, 4);
    lobby_com_card_window->calc_window_size();
    lobby_com_card_window->align_menu_entry_positions();
    lobby_com_card_window->set_ready_flag();
    lobby_state = LOBBY_STATE_ARROW_MENU;
}

void TLobby::update_com_card_window() {
    s32 selected_menu_value;

    if (lobby_com_card_window != NULL) {
        selected_menu_value = lobby_com_card_window->get_selected_value();
        if (lobby_com_card_window->is_decided()) {
            protocol_instance->send_lobby_arrow(selected_menu_value);
            TLobby::close_all_windows();
            return;
        }
        if (lobby_com_card_window->is_cancelled()) {
            TLobby::close_all_windows();
        }
    } else {
        TLobby::close_all_windows();
    }
}

void TLobby::init_player_window_effect() {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != 0) {
        player->init_effect_5f0();
    }
    TWindowCtrl::suppress_slot(local_client_id);
}

void TLobby::update_player_window() {
    TObjPlayer *player = get_player_by_client_id(local_client_id);
    if (player != NULL) {
        player->clear_lobby_flag();
    }
    TWindowCtrl::unsuppress_slot(local_client_id);
}

void handle_error(const char *text) {
    if (TLobby::download_list_window == 0) {
        NJS_POINT2 tmp = { 224.0f, 188.0f };
        TLobby::download_list_window =
            create_message_window_for_size((NJS_POINT2 *)get_window_layout_position(198), &tmp);
    }
    TLobby::download_list_window->append_line(text, (int)3);
    TLobby::lobby_state = LOBBY_STATE_ERROR_MESSAGE;
    set_quest_list_online_state(QUEST_LIST_ONLINE_DOWNLOAD_FAILED);
}

TLobby::~TLobby() {
    TLobby::destroy_all_objects();
    protocol_instance = NULL;
    lobby_entered_flag = 0;
    room_change_pending = 0;
    pending_local_client_id = 0;
    pending_member_count = 0;
    deferred_player_setup_state = DEFERRED_SETUP_NONE;
    lobby_state = LOBBY_STATE_IDLE;
    join_state_flag = 1;
    date_seconds = 0;
    event_theme_id = LOBBY_EVENT_NONE;
    card_list_selected_index = 0;
    idle_timeout_active = 0;
    block_number = 0;
    lobby_number = 0;
    join_lobby_idle_timer = 0;
    lobby_block_high = 0;
    login_pending_flag = 1;
    TLobby::connection_lost = 0;
    player_setup_pending = 0;
    lobby_selected_game_list_index = 0;
    join_lobby_controller = NULL;
    lobby_challenge_mode = 0;
}

void TLobby::destroy_all_objects() {
    if (card_list_window != NULL) {
        card_list_window->queue_destruction();
        card_list_window = 0U;
    }
    if (download_list_window != NULL) {
        download_list_window->queue_destruction();
        download_list_window = 0U;
    }
    if (list_window != NULL) {
        list_window->queue_destruction();
        list_window = 0U;
    }
    if (lobby_player_construction_window != NULL) {
        lobby_player_construction_window->queue_destruction();
        lobby_player_construction_window = 0U;
    }
    if (current_dialog_window != 0U) {
        current_dialog_window->queue_destruction();
        current_dialog_window = 0U;
    }
    if (join_entry_window_obj != 0U) {
        join_entry_window_obj->queue_destruction();
        join_entry_window_obj = 0U;
    }
    if (TLobby_warp_menu_window != NULL) {
        TLobby_warp_menu_window->queue_destruction();
        TLobby_warp_menu_window = NULL;
    }
    if (lobby_com_card_window != NULL) {
        lobby_com_card_window->queue_destruction();
        lobby_com_card_window = NULL;
    }
    if (lobby_make_team_window != NULL) {
        lobby_make_team_window->queue_destruction();
        lobby_make_team_window = NULL;
    }
    if (lobby_keyboard_prompt_window != NULL) {
        lobby_keyboard_prompt_window->queue_destruction();
        lobby_keyboard_prompt_window = NULL;
    }
    if (lobby_keyboard_controller != NULL) {
        lobby_keyboard_controller->queue_destruction();
        lobby_keyboard_controller = NULL;
    }
    if (lobby_scroll_text_window != NULL) {
        lobby_scroll_text_window->queue_destruction();
        lobby_scroll_text_window = NULL;
    }
}

void TLobby::reset_state_flags() {
    buffer_reset();
    protocol_instance->m_handle_pings_only = 1;
    player_setup_pending = 1;
    if ((s32)lobby_state == LOBBY_STATE_CONNECTION_LOST) {
        deferred_player_setup_state = DEFERRED_SETUP_UPDATE_LOCATION;
        lobby_state = LOBBY_STATE_DEFERRED_SETUP;
    }
    current_dialog_window = 0;
}

void TLobby::process_deferred_player_setup() {
    player_setup_pending = 0;
    switch (deferred_player_setup_state) {
    case 1:
    case DEFERRED_SETUP_LOBBY_PLAYERS:
        construct_lobby_players(lobby_join_entries, pending_member_count, pending_local_client_id,
                                designated_client_id);
        break;
    case 3:
    case DEFERRED_SETUP_MAKE_PLAYERS:
        TLobby::make_players();
        break;
    case DEFERRED_SETUP_UPDATE_LOCATION:
        update_state_with_location();
        break;
    }
    if (protocol_instance != NULL) {
        protocol_instance->m_handle_pings_only = 0;
        TLobby::drain_deferred_packets();
    }
    deferred_player_setup_state = DEFERRED_SETUP_NONE;
    pending_member_count = 0;
    pending_local_client_id = 0;
}

void TLobby::add_lobby_members(TPlyJoinLobbyEntry *src, int n, int client_id, int leader) {
    s32 i;
    deferred_player_setup_state = DEFERRED_SETUP_LOBBY_PLAYERS;
    pending_local_client_id = client_id;
    for (i = pending_member_count; i < pending_member_count + n; i++) {
        lobby_join_entries[i] = src[i];
    }
    pending_member_count += n;
    designated_client_id = leader;
}

void TLobby::handle_regist_check(int ok) {
    if (ok) {
        lobby_debug_printf_stub(lobby_msg_regist_check_ok);
        protocol_instance->send_login2(TLobby::get_option_state());
    } else {
        protocol_instance->send_regist();
    }
}

void TLobby::handle_verify_result(unsigned int result) {
    s32 option_state;
    switch (result) {
    case REGIST_CHECK_OK:
    case REGIST_CHECK_OK_2:
        lobby_debug_printf_stub(lobby_msg_regist_check_ok);
        TLobby::dispatch_by_index(1);
        option_state = TLobby::get_option_state();
        protocol_instance->send_login_9e_extended(TAdSinglePlyChrSelectGC::get_char_index(0xFFFF)->m_disp_part2.name,
                                                  (int)option_state);
        return;
    case REGIST_CHECK_NOT_REGISTERED:
        protocol_instance->send_register_9c();
        return;
    case REGIST_CHECK_BAD_ACCESS_KEY:
        TLobby::dispatch_by_index(0);
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_INVALID_ACCESS_KEY);
        return;
    case REGIST_CHECK_BAD_SERIAL_NUMBER:
        TLobby::dispatch_by_index(0);
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_INVALID_SERIAL_NUMBER);
        return;
    case REGIST_CHECK_LICENSE_REQUIRED:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_LICENSE_REQUIRED);
        return;
    case REGIST_CHECK_LICENSE_EXPIRED:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_LICENSE_EXPIRED);
        return;
    case REGIST_CHECK_NO_LICENSE_112:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_LICENSE_NOT_REGISTERED_112);
        return;
    case REGIST_CHECK_NO_LICENSE_113:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_LICENSE_NOT_REGISTERED_113);
        return;
    case REGIST_CHECK_NO_LICENSE_114:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_LICENSE_NOT_REGISTERED_114);
        return;
    case REGIST_CHECK_CONNECTION_ERROR:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_CONNECTION_ERROR);
        return;
    case REGIST_CHECK_SUSPENDED:
    case REGIST_CHECK_SUSPENDED_2:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_CONNECTION_SUSPENDED);
        return;
    case REGIST_CHECK_LICENSE_EXPIRED_2:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_LICENSE_EXPIRED);
        return;
    case REGIST_CHECK_LICENSE_REQUIRED_2:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_LICENSE_REQUIRED);
        return;
    case REGIST_CHECK_MAINTENANCE:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_ALL_FACILITIES_MAINTENANCE);
        return;
    case REGIST_CHECK_NETWORK_ERROR:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_NETWORK_ERROR);
        return;
    case REGIST_CHECK_LINE_BUSY:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_LINE_BUSY_120);
        return;
    default:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_NETWORK_ERROR);
        return;
    }
}

void TLobby::handle_register_name_result(int ok) {
    if (ok) {
        lobby_debug_printf_stub(lobby_msg_registed);
        protocol_instance->send_login2(TLobby::get_option_state());
    } else {
        lobby_debug_printf_stub(lobby_msg_name_taken);
        TLobby::dispatch_by_index(2);
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_WRONG_PASSWORD);
    }
}

void TLobby::handle_register_result(int registered) {
    s32 opt;
    if (registered != 0) {
        lobby_debug_printf_stub(lobby_msg_registed);
        get_player_by_client_id(local_client_id);
        opt = TLobby::get_option_state();
        protocol_instance->send_login_9e_extended(TAdSinglePlyChrSelectGC::get_char_index(0xFFFF)->m_disp_part2.name,
                                                  opt);
        TLobby::dispatch_by_index(1);
        return;
    }
    lobby_debug_printf_stub(lobby_msg_name_taken);
    TLobby::dispatch_by_index(2);
    TLobby::reset_state(TEXT_ONLINE_MESSAGES_WRONG_PASSWORD_127);
}

void TLobby::handle_login_result(unsigned int result) {
    s32 event_counter;
    switch (result) {
    case LOGIN_RESULT_OK:
        lobby_debug_printf_stub(lobby_msg_login_success);
        store_serial_access_key(protocol_instance->m_serial_number2, protocol_instance->m_access_key2,
                                protocol_instance->m_password);
        if (login_pending_flag != 0) {
            event_counter = TAdSinglePlyChrSelectGC::increment_frame();
            protocol_instance->send_character_save_info(TAdSinglePlyChrSelectGC::get_player_count(), event_counter);
            login_pending_flag = 0;
        }
        break;
    case LOGIN_RESULT_LINE_BUSY:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_LINE_BUSY);
        break;
    case LOGIN_RESULT_ALREADY_LOGGED_IN:
        TLobby::dispatch_by_index(0);
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_ALREADY_LOGGED_IN);
        break;
    case LOGIN_RESULT_WRONG_PASSWORD:
        TLobby::dispatch_by_index(2);
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_WRONG_PASSWORD);
        break;
    case LOGIN_RESULT_SUSPENDED:
        TLobby::dispatch_by_index(0);
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_SERIAL_NUMBER_SUSPENDED);
        break;
    case LOGIN_RESULT_MAINTENANCE:
        TLobby::dispatch_by_index(0);
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_SERVER_MAINTENANCE);
        break;
    case LOGIN_RESULT_WRONG_PASSWORD_127:
        lobby_login_result_flag = 1;
        TLobby::dispatch_by_index(2);
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_WRONG_PASSWORD_127);
        break;
    default:
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_SERVER_CONNECT_FAILED);
        break;
    }
}

void TLobby::send_selected_character() {
    TPlyChoiceSearchConfig choice_search_config;
    TBlockedSenders blocked_senders;
    char c[172];
    TPlyChallenge challenge;
    TPlyText<512> auto_reply;
    CharacterSaveRecord *card;
    card = get_character_save_record(0xFFFF);
    memset(&choice_search_config, 0, sizeof(choice_search_config));
    choice_search_config.disabled = TLobby::open_hard_keyboard(local_client_id) != 0 ? 1 : 0;
    copy_choice_search_selections(card->choice_search.entries, &choice_search_config);
    memset(c, 0, sizeof(c));
    strncpy(c, TLobby::get_info_board_text(), sizeof(c));
    memset(&blocked_senders, 0, sizeof(blocked_senders));
    ((TLobby *)&blocked_senders)->collect_active_card_ids();
    memset(&auto_reply, 0, sizeof(auto_reply));
    if (get_flag_bit0() != 0) {
        auto_reply.header.flags = 1;
        strncpy(auto_reply.text, (char *)get_card_window_area(), sizeof(auto_reply.text));
    }
    memset(&challenge, 0, sizeof(challenge));
    challenge.challenge = card->challenge;
    challenge.battle_place_count_1 = card->online_battle.place_counts[0];
    challenge.battle_place_count_2 = card->online_battle.place_counts[1];
    challenge.battle_place_count_3 = card->online_battle.place_counts[2];
    challenge.battle_place_count_4 = card->online_battle.place_counts[3];
    challenge.battle_disconnect_count = card->online_battle.disconnect_count;
    challenge.battle_reserved_count_1 = card->online_battle.reserved_counts[0];
    challenge.battle_reserved_count_2 = card->online_battle.reserved_counts[1];
    challenge.battle_reserved_value_1 = card->online_battle.reserved_values[0];
    challenge.battle_reserved_value_2 = card->online_battle.reserved_values[1];
    protocol_instance->send_chara_data_v2(*TAdSinglePlyChrSelectGC::get_char_index(0xFFFF), challenge,
                                          choice_search_config, blocked_senders, auto_reply, c);
}

void TLobby::queue_static_object_destruction() {
    join_lobby_controller->queue_destruction();
}

void TLobby::send_position_update() {
    s32 event_counter;
    s32 player_count;

    event_counter = TAdSinglePlyChrSelectGC::increment_frame();
    player_count = TAdSinglePlyChrSelectGC::get_player_count();
    protocol_instance->send_character_save_info(player_count, event_counter);
}

void TLobby::handle_state(int checksum_ok) {
    if (checksum_ok != 0) {
        TAdSinglePlyChrSelectGC::save_online_character();
        switch (get_post_save_lobby_action()) {
        case 0:
            protocol_instance->send_server_time_request();
            return;
        case 1:
            TLobby::close_and_set_state_13(TEXT_ONLINE_MESSAGES_BEHAVIOR_CAUTION);
            return;
        case 2:
            TLobby::close_and_set_state_13(TEXT_ONLINE_MESSAGES_BEHAVIOR_WARNING);
            return;
        }
    } else {
        TLobby::reset_state(TEXT_ONLINE_MESSAGES_SAVE_FILE_ERROR);
        TAdSinglePlyChrSelectGC::reset_character_data();
        TAdSinglePlyChrSelectGC::save_online_character();
    }
}

void handle_server_message(const char *text, u8) {
    if (TLobby::download_list_window == 0) {
        NJS_POINT2 tmp = { 224.0f, 188.0f };
        TLobby::download_list_window =
            create_message_window_for_size((NJS_POINT2 *)get_window_layout_position(199), &tmp);
    }
    TLobby::download_list_window->append_line(text, (int)3);
}

void handle_lobby_text(const char *text) {
    if (TLobby::join_entry_window_obj == 0) {
        NJS_POINT2 tmp = { 558.0f, 224.0f };
        TLobby::join_entry_window_obj =
            create_message_window_for_size((NJS_POINT2 *)get_window_layout_position(200), &tmp);
    }
    TLobby::join_entry_window_obj->append_line(text, (int)3);
    TLobby::lobby_state = LOBBY_STATE_LOBBY_TEXT;
}

void TLobby::disable_window_flags(const char *mesg) {
    TWindowCtrl::append_client_message(local_client_id, mesg);
}

void TLobby::open_ship_block_select_menu(int count, GameListEntry *list, GameListEntry &entry) {
    static void *tblA = (void *)lobby_window_title_ship_select;
    static void *tblB = (void *)lobby_window_title_block_select;
    void *tbl;
    s32 cmp;
    s32 i;

    cmp = strncmp(list->name, lobby_list_header_block, 5);
    if (cmp == 0) {
        tbl = tblB;
    } else {
        tbl = tblA;
    }
    if (list_window != 0) {
        list_window->queue_destruction();
        list_window = 0;
    }
    list_window = (TWindowMenuIconLine *)open_default((const char *)tbl);
    for (i = 0; i < count; i++) {
        list_window->add_text_entry(list[i].name, i);
    }
    list_window->calc_content_extent();
    if (cmp == 0) {
        TLobby::set_menu_mode_1();
    } else {
        TLobby::set_menu_mode_0();
    }
    if (strncmp(entry.name, lobby_list_header_block, 5) != 0) {
        // The copy is bounded by the entry's name field, not by lobby_ship_name (40 bytes).
        memset(lobby_ship_name, 0, 17);
        strncpy(lobby_ship_name, entry.name, sizeof(entry.name));
    }
}

void TLobby::open_information_list(int count, GameListEntry *list, GameListEntry &) {
    void *w = (void *)lobby_window_title_information;
    s32 i;
    TObject *old = list_window;
    if (old != 0) {
        old->queue_destruction();
        list_window = 0;
    }
    list_window = (TWindowMenuIconLine *)open_default((const char *)w);
    for (i = 0; i < count; i++) {
        list_window->add_text_entry(list[i].name, i);
    }
    list_window->calc_content_extent();
    TLobby::set_menu_mode_2();
}

void handle_game_list(int count, GameListEntry *entries, GameListEntry &selected) {
    static const char *tbl = lobby_msg_information_counter;
    TWindowMenuTeamStatus *w;
    s32 i;

    if (TLobby::list_window != 0) {
        TLobby::list_window->queue_destruction();
        TLobby::list_window = 0;
    }
    w = TWindowMenuTeamStatus::create(tbl);
    for (i = 0; i < count; i++) {
        GameListEntry *e = &entries[i];
        s32 flags = e->flags;
        s32 mode = GAME_PLAY_MODE_NORMAL;
        s8 episode;
        if (flags & 0x10) {
            mode = GAME_PLAY_MODE_BATTLE;
        }
        if (flags & 0x20) {
            mode = GAME_PLAY_MODE_CHALLENGE;
        }
        episode = 0;
        if (flags & 0x40) {
            episode = 1;
        }
        if (flags & 0x80) {
            episode = 2;
        }
        w->add_entry(flags & 2, e->name, e->num_players, 4, e->difficulty_tag - 0x22, mode, episode, i);
    }
    w->calc_content_extent();
    TLobby::list_window = w;
    memset(selected_game_name, 0, 17);
    strncpy(selected_game_name, selected.name, 17);
}

void TLobby::handle_game_join(TPlyJoinGame &join_data) {
    PlayerGuildCardTag tag;
    TObjPlayer *p;
    s32 i;
    s32 j;
    memcpy(game_join_player_records, join_data.lobby_data, sizeof(game_join_player_records));
    bswap_32(&game_join_player_records[0].ip_addr);
    bswap_32(&game_join_player_records[1].ip_addr);
    bswap_32(&game_join_player_records[2].ip_addr);
    bswap_32(&game_join_player_records[3].ip_addr);
    TLobby::destroy_all_objects();
    lobby_debug_printf_stub(lobby_debug_game_start_format, join_data.client_id);
    local_client_id = join_data.client_id;
    designated_client_id = join_data.leader_id;
    join_state_flag = join_data.disable_udp;
    TLobby::set_player_count(join_data.battle_mode);
    lobby_challenge_mode = join_data.challenge_mode;
    game_difficulty_selection = join_data.difficulty;
    event_theme_id = join_data.event;
    set_area_random_seed(join_data.rare_seed);
    leader_selection.set_section_id(join_data.section_id);
    // The join packet numbers episodes from 1 (2 = episode 2).
    if ((s32)join_data.episode == 2) {
        request_story_episode(EPISODE_2);
    } else {
        request_story_episode(EPISODE_1);
    }
    set_item_drop_server_seed(join_data.rare_seed);
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        p = get_player_by_client_id(i);
        if (p != NULL) {
            delete p;
            lobby_debug_printf_stub(lobby_debug_delete_player_format, i);
        }
    }
    for (j = 0; j < ARRAY_COUNT(game_join_pending_clients); j++) {
        game_join_pending_clients[j] = 0;
    }
    clear_enabled_main_warps();
    deferred_player_setup_state = DEFERRED_SETUP_MAKE_PLAYERS;
    floor_transition_state.set_next_floor(0, 0);
    TLobby::set_flag_and_update();
    mark_area_change_pending();
}

void TLobby::make_players() {
    TObjPlayer *p;
    TObjPlayer *q;
    if (online_lobby_check_stub() != 0) {
        p = create_player_object(local_client_id, PLAYER_CONTROL_ROLE_LOCAL,
                                 TAdSinglePlyChrSelectGC::get_char_index(0xFFFF));
        p->guild_card_tag.copy_from((PlayerGuildCardTag *)&protocol_instance->m_guildcard_tag);
        p->reset_motion_fields();
        strncpy(lobby_player_names[local_client_id], p->get_name(), sizeof(lobby_player_names[0]));
        lobby_debug_printf_stub(lobby_debug_make_player_format, local_client_id);
        protocol_instance->send_6F_burst_done();
        lobby_state = LOBBY_STATE_BURST_DONE;
        p = create_player_object(1 - local_client_id, PLAYER_CONTROL_ROLE_REMOTE,
                                 TAdSinglePlyChrSelectGC::get_char_index(0));
        if (p != NULL) {
            PlayerSyncRecord record;
            p->fill_player_record(&record);
            TLobby::bswap_player_data(&record);
            record.area = 0;
            record.floor = 0;
            delete p;
            q = create_remote_player_object(&record);
            if (q != NULL) {
                q->reset_motion_fields();
            }
        }
    } else if (local_client_id == designated_client_id) {
        p = create_player_object(local_client_id, PLAYER_CONTROL_ROLE_LOCAL,
                                 TAdSinglePlyChrSelectGC::get_char_index(0xFFFF));
        p->guild_card_tag.copy_from((PlayerGuildCardTag *)&protocol_instance->m_guildcard_tag);
        p->reset_motion_fields();
        strncpy(lobby_player_names[local_client_id], p->get_name(), sizeof(lobby_player_names[0]));
        lobby_debug_printf_stub(lobby_debug_make_player_format, local_client_id);
        protocol_instance->send_6F_burst_done();
        lobby_state = LOBBY_STATE_BURST_DONE;
    }
}

#pragma push
#pragma opt_propagation off

void TLobby::handle_lobby_enter(TPlyJoinLobbyEntry *ents, int n, int client_id, int leader, int lobby, int block,
                                int block_high, int event_theme) {
    s32 v4;
    TObjPlayer *p;
    s32 i;
    s32 j;
    TPacket *node;
    TLobby::destroy_all_objects();
    lobby_debug_printf_stub(lobby_debug_lobby_start_format, client_id);
    local_client_id = client_id;
    v4 = lobby;
    lobby_entered_flag = 1;
    join_state_flag = 1;
    lobby_number = lobby;
    block_number = block;
    lobby_block_high = block_high;
    TLobby::set_player_count(0);
    room_change_pending = 0;
    designated_client_id = leader;
    for (node = (TPacket *)game_protocol_instance->m_down; node != NULL; node = (TPacket *)node->m_next) {
        lobby_debug_printf_stub(lobby_debug_udp_close_ip_format, node->m_dst_addr.addr_bytes[0],
                                node->m_dst_addr.addr_bytes[1], node->m_dst_addr.addr_bytes[2],
                                node->m_dst_addr.addr_bytes[3]);
        delete node;
    }
    for (j = 0; j < CLIENT_SLOT_COUNT; j++) {
        lobby_player_names[j][0] = 0;
    }
    for (i = 0; i < n; i++) {
        strncpy(lobby_player_names[ents[i].client_id], ents[i].name, sizeof(lobby_player_names[0]));
    }
    for (i = 0; i < CLIENT_SLOT_COUNT; i++) {
        p = get_player_by_client_id(i);
        if (p != NULL) {
            delete p;
            lobby_debug_printf_stub(lobby_debug_delete_player_format, i);
        }
    }
    TLobby::add_lobby_members(ents, n, client_id, leader);
    set_floor_map_variant(get_current_floor(), v4);
    event_theme_id = event_theme;
    activate_keyboard();
    protocol_instance->m_recv_handlers.handle_1A_D5_recv_text = handle_lobby_text;
}

#pragma pop

void construct_lobby_players(TPlyJoinLobbyEntry *records, s32 count, int self_id, s32 unused) {
    s32 j;
    s32 i;
    TObjPlayer *plr;
    TObject *room;

    for (i = 0; i < count; i++) {
        if (self_id == records[i].client_id) {
            if (get_player_by_client_id(self_id) == NULL) {
                plr = create_player_object(self_id, PLAYER_CONTROL_ROLE_LOCAL,
                                           TAdSinglePlyChrSelectGC::get_char_index(0xFFFF));
                plr->guild_card_tag.copy_from((PlayerGuildCardTag *)&records[i].tag);
                plr->reset_motion_fields();
                lobby_debug_printf_stub(lobby_debug_my_player_format, self_id);
                lobby_debug_printf_stub(lobby_list_savedata_format, sizeof(records->char_data));
            } else {
                lobby_debug_printf_stub(lobby_list_duplicate_my_player_format, i);
            }
        }
    }
    for (j = 0; j < count; j++) {
        if (self_id != records[j].client_id) {
            if (get_player_by_client_id(records[j].client_id) == NULL) {
                plr = create_player_object(records[j].client_id, PLAYER_CONTROL_ROLE_REMOTE, &records[j].char_data);
                plr->guild_card_tag.copy_from((PlayerGuildCardTag *)&records[j].tag);
                plr->reset_motion_fields();
                lobby_debug_printf_stub(lobby_debug_create_player_format, records[j].client_id);
            } else {
                lobby_debug_printf_stub(lobby_debug_duplicate_player_format, records[j].client_id);
            }
        }
    }
    TLobby::protocol_instance->m_recv_handlers.handle_06_recv_chat = TWindowCtrl::handle_recv_chat;
    if (lobby_player_construction_window != NULL) {
        lobby_player_construction_window->queue_destruction();
        lobby_player_construction_window = NULL;
    }
    sprintf(lobby_room_title, lobby_list_block_range_format, lobby_ship_name, TLobby::block_number,
            TLobby::lobby_number + 1);
    room = new TWindowRoom(lobby_room_title);
    lobby_player_construction_window = room;
    TLobby::close_all_windows();
}

void TLobby::on_game_player_add(TPlyJoinLobbyEntry *entries, int leader_id, int disable_udp) {
    LobbyPlayerEntry e;
    G_ResumeGame_6x72 pkt;
    TObjPlayer *p;
    TPacket *n;
    TObjPlayer *plr;
    if (lobby_state != LOBBY_STATE_UI_DESTROYED && lobby_state != LOBBY_STATE_BURST_DONE) {
        return;
    }
    copy_join_lobby_entry((u8 *)&e, (u8 *)entries);
    if (e.client_id == local_client_id) {
        ((TPlyJoinLobbyEntry *)&e)->~TPlyJoinLobbyEntry();
        return;
    }
    __as__16TPlyGuildCardTagFRC16TPlyGuildCardTag(&game_join_player_records[e.client_id], &e);
    game_join_player_records[e.client_id].ip_addr = e.ip_addr;
    game_join_player_records[e.client_id].client_id = e.client_id;
    strncpy(game_join_player_records[e.client_id].name, e.name, sizeof(game_join_player_records[e.client_id].name));
    join_state_flag = disable_udp;
    sprintf(player_joined_message, (const char *)TLobby::get_seq_phase(TEXT_ONLINE_MESSAGES_PLAYER_JOINING), e.name);
    show_dialog_value_line(player_joined_message);
    current_dialog_window->complete_reveal();
    current_dialog_window->reparent_to_main_ctrl();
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
    main_task.toggle_pause_layers();
    designated_client_id = leader_id;
    p = get_player_by_client_id(e.client_id);
    if (p != NULL) {
        for (n = (TPacket *)game_protocol_instance->m_down; n != NULL; n = (TPacket *)n->m_next) {
            if (n->m_id == e.client_id) {
                lobby_debug_printf_stub(lobby_debug_udp_close_player_format, e.client_id, n->m_dst_addr.addr_bytes[0],
                                        n->m_dst_addr.addr_bytes[1], n->m_dst_addr.addr_bytes[2],
                                        n->m_dst_addr.addr_bytes[3]);
                delete n;
                break;
            }
        }
        delete p;
        lobby_debug_printf_stub(lobby_debug_delete_player_format, e.client_id);
    }
    if (local_client_id == designated_client_id) {
        TLobby::send_6x6D_item_state(e.client_id);
        TLobby::send_cmd_6B(e.client_id);
        TLobby::send_compressed_packet_6c(e.client_id);
        TLobby::send_6x6E_sync_game_state(e.client_id);
        send_6x6F_quest_flags(e.client_id);
        TLobby::send_6x71_to_player(e.client_id);
    }
    if (get_player_by_client_id(local_client_id) != NULL) {
        TLobby::send_6x70_player_data(e.client_id);
        if (get_player_by_client_id(e.client_id) == NULL) {
            plr = create_player_object(e.client_id, PLAYER_CONTROL_ROLE_REMOTE,
                                       reinterpret_cast<TPlyCharData *>(e.char_data));
            plr->guild_card_tag.copy_from((PlayerGuildCardTag *)e.tag);
            plr->reset_motion_fields();
            TLobby::open_udp_socket_for_player(e.client_id);
            lobby_debug_printf_stub(lobby_debug_burst_player_format, e.client_id);
        }
    } else {
        game_join_pending_clients[e.client_id] = 1;
        lobby_join_entries[e.client_id] = *(TPlyJoinLobbyEntry *)&e;
    }
    if (local_client_id == designated_client_id) {
        init_6x72_resume_packet(&pkt);
        TLobby::send_packet_60(&pkt);
    }
    ((TPlyJoinLobbyEntry *)&e)->~TPlyJoinLobbyEntry();
}

void handle_6x72_resume_game(game_subcommand *) {
    if (TLobby::current_dialog_window != NULL) {
        TLobby::current_dialog_window->close();
        TLobby::current_dialog_window = NULL;
    }
    main_task.resume_layers();
}

void TLobby::remove_player(unsigned int client, int new_leader_id, int join_state) {
    TObjPlayer *p;
    TPacket *n;
    designated_client_id = new_leader_id;
    join_state_flag = join_state;
    p = get_player_by_client_id(client);
    if (p != NULL) {
        for (n = (TPacket *)game_protocol_instance->m_down; n != NULL; n = (TPacket *)n->m_next) {
            if (n->m_id == client) {
                lobby_debug_printf_stub(lobby_debug_udp_close_ip_format, n->m_dst_addr.addr_bytes[0],
                                        n->m_dst_addr.addr_bytes[1], n->m_dst_addr.addr_bytes[2],
                                        n->m_dst_addr.addr_bytes[3]);
                delete n;
                break;
            }
        }
        delete p;
    }
    strncpy(lobby_player_names[client], "", sizeof(lobby_player_names[0]));
    if (lobby_state == LOBBY_STATE_UI_DESTROYED) {
        lobby_floor_reload_pending = 1;
    }
    if (current_dialog_window != 0) {
        current_dialog_window->close();
        current_dialog_window = 0;
    }
    if (quest_download_active == 0) {
        main_task.resume_layers();
    }
}

TPlyJoinLobbyEntry::~TPlyJoinLobbyEntry() {}

void TLobby::on_lobby_player_add(TPlyJoinLobbyEntry *entries, int leader_id) {
    LobbyPlayerEntry e;
    TObjPlayer *p;
    TObjPlayer *plr;
    copy_join_lobby_entry((u8 *)&e, (u8 *)entries);
    designated_client_id = leader_id;
    if (e.client_id == local_client_id) {
        lobby_debug_printf_stub(lobby_debug_burst_overwrite_format, e.client_id);
        ((TPlyJoinLobbyEntry *)&e)->~TPlyJoinLobbyEntry();
        return;
    }
    p = get_player_by_client_id(e.client_id);
    if (p != NULL) {
        delete p;
        lobby_debug_printf_stub(lobby_debug_delete_player_format, e.client_id);
    }
    strncpy(lobby_player_names[e.client_id], e.name, sizeof(lobby_player_names[0]));
    plr = create_player_object(e.client_id, PLAYER_CONTROL_ROLE_REMOTE, reinterpret_cast<TPlyCharData *>(e.char_data));
    plr->guild_card_tag.copy_from((PlayerGuildCardTag *)e.tag);
    plr->reset_motion_fields();
    lobby_debug_printf_stub(lobby_debug_burst_player_format, e.client_id);
    ((TPlyJoinLobbyEntry *)&e)->~TPlyJoinLobbyEntry();
}

void TLobby::retire_lobby_player(int idx, int v) {
    TObjPlayer *p;
    designated_client_id = v;
    p = get_player_by_client_id(idx);
    if (p) {
        delete p;
        lobby_debug_printf_stub(lobby_debug_player_exit_format, idx);
    }
    strncpy(lobby_player_names[idx], "", sizeof(lobby_player_names[0]));
}

void handle_generate_id(TRecvGenerateID) {}

void TLobby::open_download_list_window(int count, TMenuList<QuestListEntry, 30, 0> &list) {
    static void *tbl = (void *)lobby_window_title_download;
    s32 i;
    const NJS_POINT2 *w;

    if (list_window != 0) {
        list_window->queue_destruction();
        list_window = 0;
    }
    list_window = (TWindowMenuIconLine *)open_default((const char *)tbl);
    for (i = 0; i < count; i++) {
        switch (list.entries[i].tag.m_tag1) {
        case 0:
            list_window->add_list_entry(44, (const char *)list.entries[i].name, i);
            break;
        case 1:
            list_window->add_list_entry(23, (const char *)list.entries[i].name, i);
            break;
        case 2:
            list_window->add_list_entry(49, (const char *)list.entries[i].name, i);
            break;
        default:
            list_window->add_list_entry(44, (const char *)list.entries[i].name, i);
            break;
        }
    }
    list_window->calc_content_extent();
    if (download_list_window != 0) {
        download_list_window->queue_destruction();
        download_list_window = 0;
    }
    {
        NJS_POINT2 p = { 224.0f, 188.0f };
        w = get_window_layout_position(199);
        download_list_window = TWindowMessage::create(w, (const f32 *)(&p), 1);
        download_list_window->append_line(list.entries[0].short_description, (int)3);
    }
    card_list_selected_index = 0;
    lobby_state = LOBBY_STATE_CARD_LIST;
}

#pragma defer_codegen off

void TLobby::send_logout() {
    if (protocol_instance != NULL) {
        protocol_instance->send_logout();
    }
}

#define CONNECT_TO_LOBBY_SERVER(res, s)                                                                                \
    if (get_video_standard() == 0) {                                                                                   \
        res = TLobby::protocol_instance->set_server_info(                                                              \
            "", "", TLobby::init_serial_access(), (const char *)get_access_key_input_buffer(), s[0].host, s[0].port);  \
    } else {                                                                                                           \
        res = TLobby::protocol_instance->set_server_info(                                                              \
            "", "", TLobby::init_serial_access(), (const char *)get_access_key_input_buffer(), s[1].host, s[1].port);  \
    }

void TLobby::run_join_lobby_connect(TObject *parent) {
    DateStamp date;
    void *p;
    TAdDialingMessageWindow *win;
    server_connect_result res;

    if (TLobby::connection_lost == 0) {
        reset_controller_input_state();
        getDateStamp(&date);
        DateToSeconds(&date, (int *)&date_seconds);
        p = TObject::operator new(44);
        if (p != NULL) {
            init_idle_timeout_timer((u8 *)p, parent);
        }
        join_state_flag = 1;
        win = TLobby::create_dialing_message_window(
            get_connection_message_text(TEXT_CONNECTION_MESSAGES_CONNECTING_TO_DNS), 1);
        switch (lobby_server_choice_stub()) {
        case 0:
        case 1:
            CONNECT_TO_LOBBY_SERVER(res, join_lobby_server_table)
            break;
        case 2:
            CONNECT_TO_LOBBY_SERVER(res, join_lobby_ss702_server_table)
            break;
        case 3:
        default:
            CONNECT_TO_LOBBY_SERVER(res, join_lobby_ddplanet_server_table)
            break;
        }
        if (win != NULL) {
            win->queue_destruction();
        }
        switch (res) {
        case SERVER_CONNECT_OK:
            return;
        case SERVER_CONNECT_OPEN_FAILED:
            TLobby::reset_state(TEXT_ONLINE_MESSAGES_SERVER_CONNECT_FAILED);
            break;
        case SERVER_CONNECT_RESOLVE_FAILED:
            TLobby::reset_state(TEXT_ONLINE_MESSAGES_CHECK_PROVIDER_SETTINGS);
            break;
        default:
            TLobby::reset_state(TEXT_ONLINE_MESSAGES_SERVER_CONNECT_FAILED);
            break;
        }
    }
}

TLobby::TLobby(TObject *parent) : TObject(parent) {
    TProtocol *protocol;

    lobby_init_hook();
    m_name = lobby_class_name;
    join_lobby_controller = this;
    card_list_window = 0;
    download_list_window = 0;
    list_window = 0;
    lobby_player_construction_window = 0;
    current_dialog_window = 0;
    join_entry_window_obj = 0;
    TLobby_warp_menu_window = NULL;
    lobby_com_card_window = NULL;
    lobby_make_team_menu_window = NULL;
    lobby_make_team_window = NULL;
    lobby_keyboard_prompt_window = NULL;
    lobby_keyboard_controller = NULL;
    lobby_scroll_text_window = NULL;
    lobby_entered_flag = 0;
    room_change_pending = 0;
    pending_local_client_id = 0;
    pending_member_count = 0;
    deferred_player_setup_state = DEFERRED_SETUP_NONE;
    lobby_state = LOBBY_STATE_IDLE;
    join_state_flag = 1;
    date_seconds = 0;
    event_theme_id = LOBBY_EVENT_NONE;
    card_list_selected_index = 0;
    idle_timeout_active = 0;
    block_number = 0;
    lobby_number = 0;
    join_lobby_idle_timer = 0;
    lobby_block_high = 0;
    login_pending_flag = 1;
    TLobby::connection_lost = 0;
    lobby_login_result_flag = 0;
    player_setup_pending = 0;
    local_client_id = 0;
    designated_client_id = 0;
    memset(lobby_room_title, 0, sizeof(lobby_room_title));
    memset(lobby_player_names, 0, sizeof(lobby_player_names));
    memset(lobby_player_status_records, 0, sizeof(lobby_player_status_records));
    protocol = new TProtocol(this, 0x36, current_language, TLobby::init_serial_access(),
                             (char *)get_access_key_input_buffer(), (char *)get_password_input_buffer());
    protocol_instance = protocol;
    protocol->m_recv_handlers.handle_unused_login = TLobby::handle_regist_check;
    protocol_instance->m_recv_handlers.handle_03_recv_regist = TLobby::handle_register_name_result;
    protocol_instance->m_recv_handlers.handle_04_recv_login = TLobby::handle_login_result;
    protocol_instance->m_recv_handlers.handle_05_recv_logout = TLobby::queue_static_object_destruction;
    protocol_instance->m_recv_handlers.handle_06_recv_chat = NULL;
    protocol_instance->m_recv_handlers.handle_01_recv_error = handle_error;
    protocol_instance->m_recv_handlers.handle_07_A0_A1_recv_dir_list = TLobby::open_ship_block_select_menu;
    protocol_instance->m_recv_handlers.handle_08_recv_game_list = handle_game_list;
    protocol_instance->m_recv_handlers.handle_11_recv_message = handle_server_message;
    protocol_instance->m_recv_handlers.handle_0E_recv_start_game = NULL;
    protocol_instance->m_recv_handlers.unused7 = NULL;
    protocol_instance->m_recv_handlers.handle_64_recv_start_game3 = TLobby::handle_game_join;
    protocol_instance->m_recv_handlers.unused8 = NULL;
    protocol_instance->m_recv_handlers.handle_67_recv_start_lobby2 = TLobby::handle_lobby_enter;
    protocol_instance->m_recv_handlers.handle_1A_D5_recv_text = TLobby::open_scroll_text_window;
    protocol_instance->m_recv_handlers.handle_80_recv_generate_id = handle_generate_id;
    protocol_instance->m_recv_handlers.handle_65_recv_burst_game = TLobby::on_game_player_add;
    protocol_instance->m_recv_handlers.handle_66_recv_exit_game = TLobby::remove_player;
    protocol_instance->m_recv_handlers.handle_68_recv_burst_lobby = TLobby::on_lobby_player_add;
    protocol_instance->m_recv_handlers.handle_69_recv_exit_lobby = TLobby::retire_lobby_player;
    protocol_instance->m_recv_handlers.handle_81_recv_chat_message = receive_short_mail;
    protocol_instance->m_recv_handlers.handle_41_recv_user_ans = handle_user_search_answer;
    protocol_instance->m_recv_handlers.handle_18_90_9A_recv_pso_regist_check = TLobby::handle_verify_result;
    protocol_instance->m_recv_handlers.handle_92_9C_register_response_packet = TLobby::handle_register_result;
    protocol_instance->m_recv_handlers.handle_95_request_character_data_packet = TLobby::send_selected_character;
    protocol_instance->m_recv_handlers.send_96_unused = TLobby::send_position_update;
    protocol_instance->m_recv_handlers.handle_97_checksum_reply_packet = TLobby::handle_state;
    protocol_instance->m_recv_handlers.handle_B1_current_time_packet = TLobby::reset_lobby_state;
    protocol_instance->m_recv_handlers.handle_C0_choice_search_option_packet = TLobby::handle_choice_search_options;
    protocol_instance->m_recv_handlers.handle_C4_choice_search_reply_packet = TLobby::handle_choice_search_results;
    protocol_instance->m_recv_handlers.handle_A2_recv_quest_menu_list = copy_quest_list_data;
    protocol_instance->m_recv_handlers.handle_A3_recv_quest_menu_info = receive_quest_info;
    protocol_instance->m_recv_handlers.handle_44_recv_download_head = begin_file_download;
    protocol_instance->m_recv_handlers.handle_13_recv_download = handle_quest_download_chunk;
    protocol_instance->m_recv_handlers.handle_A4_recv_quest_list = TLobby::open_download_list_window;
    protocol_instance->m_recv_handlers.handle_A5_recv_quest_info = show_card_list_message;
    protocol_instance->m_recv_handlers.handle_A6_recv_vm_download_head = TQuestVmDownLoadServer::begin_file_download;
    protocol_instance->m_recv_handlers.handle_A7_recv_vm_download = TQuestVmDownLoadServer::receive_file_chunk;
    protocol_instance->m_recv_handlers.handle_B0_recv_emergency_call = TLobby::disable_window_flags;
    protocol_instance->m_recv_handlers.handle_1F_recv_text_list = TLobby::open_information_list;
    protocol_instance->m_recv_handlers.handle_88_player_arrow_color_list_packet = apply_arrow_colors;
    protocol_instance->m_recv_handlers.handle_C5_player_challenge_data_packet = TLobby::copy_player_records;
    protocol_instance->m_recv_handlers.handle_D3_execute_trade_packet = handle_trade_received_items;
    protocol_instance->m_recv_handlers.handle_D4_trade_result_packet = handle_reset_choice;
    protocol_instance->m_recv_handlers.handle_D1_advance_trade_state_packet = apply_trade_items;
    protocol_instance->m_recv_handlers.handle_D8_infoboard_packet = TLobby::handle_info_board;
    protocol_instance->m_recv_handlers.handle_DA_lobby_event_packet = TLobby::set_lobby_event_theme;
    protocol_instance->m_recv_handlers.handle_AB_quest_stats_response_packet =
        (recv_packet_handler_handle_AB_quest_stats_response_packet)create_quest_stats_thread;
    lobby_challenge_mode = 0;
}

const char *TLobby::get_seq_phase(int id) {
    return get_online_message_text(id);
}

#include "pso/network/TLobbyHelpers.h"

void lobby_init_hook(void) {}

void lobby_debug_printf_stub(const char *fmt, ...) {}

// Window positions copied by the message/menu openers above, and the lobby log and
// menu strings; defined after their users so each is addressed on its own.

__declspec(section ".rodata") const NJS_POINT2 card_list_message_window_size[1] = { { 332.0f, 200.0f } };
__declspec(section ".rodata") NJS_POINT2 idle_timeout_window_size[1] = { { 342.0f, 144.0f } };
__declspec(section ".rodata") const char lobby_debug_udp_open_format[] = "udp open %d %d.%d.%d.%d";
__declspec(section ".rodata") const char lobby_debug_make_player_format[] = "Make Player %d";
__declspec(section ".rodata") const char lobby_debug_burst_player_format[] = "burst player %d";
__declspec(section ".rodata") const char lobby_debug_duplicate_player_format[] = "Duplicate player %d";
__declspec(section ".rodata") const char lobby_debug_create_player_format[] = "create player %d";
__declspec(section ".rodata") const char lobby_debug_rcv_set_flag_format[] = "RcvSetFlag size %d";
__declspec(section ".rodata") const char lobby_debug_rcv_item_condition_format[] = "RcvItemCondition size %d";
__declspec(section ".rodata") const char lobby_debug_rcv_object_condition_format[] = "RcvObjectCondition size %d";
__declspec(section ".rodata") const char lobby_debug_rcv_enemy_condition_format[] = "RcvEnemyCondition size %d";
__declspec(section ".rodata") const char lobby_window_title_download[] = "Down Load";
__declspec(section ".rodata") const char lobby_debug_player_exit_format[] = "player %d exit";
__declspec(section ".rodata") const char lobby_debug_burst_overwrite_format[] = "OnBurstLobby over write player %d";
__declspec(section ".rodata") const char lobby_debug_delete_player_format[] = "delete player %d";
__declspec(section ".rodata") const char lobby_debug_udp_close_ip_format[] = "udp close %d.%d.%d.%d";
__declspec(section ".rodata") const char lobby_debug_udp_close_player_format[] = "udp close %d %d.%d.%d.%d";
__declspec(section ".rodata") const char lobby_debug_my_player_format[] = "My Player %d";
__declspec(section ".rodata") const char lobby_list_savedata_format[] = "SaveData %d";
__declspec(section ".rodata") const char lobby_list_duplicate_my_player_format[] = "Duplicate My player %d";
__declspec(section ".rodata") const char lobby_list_block_range_format[] = "%s:%02d-%02d";
__declspec(section ".rodata") const char lobby_debug_lobby_start_format[] = "Lobby start %d";
__declspec(section ".rodata") const char lobby_debug_game_start_format[] = "Game start %d";
__declspec(section ".rodata") const char lobby_msg_information_counter[] = "Information Counter";
__declspec(section ".rodata") const char lobby_window_title_information[] = "Information";
__declspec(section ".rodata") const char lobby_window_title_ship_select[] = "Ship Select";
__declspec(section ".rodata") const char lobby_window_title_block_select[] = "Block Select";
__declspec(section ".rodata") const char lobby_list_header_block[] = "BLOCK";

__declspec(section ".rodata") const char lobby_msg_login_success[] = "login success.";
__declspec(section ".rodata") const char lobby_msg_registed[] = "Registed.";
__declspec(section ".rodata") const char lobby_msg_name_taken[] = "already use this name.";
__declspec(section ".rodata") const char lobby_msg_regist_check_ok[] = "Regist check OK";
__declspec(section ".rodata") const char lobby_window_title_block_jump[] = "BlockJump";
__declspec(section ".rodata") const char lobby_window_title_ship_jump[] = "ShipJump";
__declspec(section ".rodata") const char lobby_window_title_taisen_team[] = "TAISEN TEAM";

u32 lbl_8050BEB8[2];
