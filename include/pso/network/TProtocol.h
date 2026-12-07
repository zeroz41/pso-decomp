#ifndef PSO_NETWORK_TPROTOCOL_H
#define PSO_NETWORK_TPROTOCOL_H

#include "types.h"
#include <string.h>
#include "pso/macros.h"
#include "pso/forward.h"
#include "pso/network/protocol/packet_classes.h"
#include "pso/network/protocol/protocol.h"
#include "pso/network/protocol/choice_search.h"
#include "pso/network/PSOV3EncryptionTCP.h"
#include "pso/system/THeap.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/TMenuList.h"
#include "pso/system/task/TObject.h"
#include "pso/player/TPlyCharData.h"
#include "pso/player/TPlyClientConfig.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/player/TPlySmth.h"
#include "pso/item/TItemData.h"
#include "pso/network/TSocket.h"
#include "pso/network/TTcpSocket.h"

/* TProtocol - PSO network protocol handler.
 * Derived from pso-gc-reference decomp (mrb0nk500).
 * Adapted for GPOE8P (PSO EP I&II Plus, MWCC 2.6).
 */

EXTERN_OBJECT_NAME(TProtocol);
extern int enable_v2_features;
extern u32 new_ip_addr;
extern u16 new_port;
extern TPlyMeetUserExtension meet_user_settings;
extern const char *lobby_server_greeting_text;
extern const char *port_map_copyright;
extern u32 game_variations[16][2];
void set_lobby_count_value();

// C6: the guild card numbers of the players the client blocks; header.flags is the count
// (TProtocol::send_c6_packet).
class TBlockedSenders {
public:
    packet_header header;
    u32 blocked_senders[30];

public:
    void bswap();
    // Fills the list with the ids of the active guild cards; header.flags holds their count.
    void collect_active_card_ids();
};

LAYOUT_ASSERT(TBlockedSendersSize, sizeof(TBlockedSenders) == 0x7C);

// The serial number goes out as 8 hex digits (the player types it as 10 decimal ones) and the
// access key as 12 characters; the buffers that carry them have room to spare.
enum SerialNumberLength { SERIAL_NUMBER_LENGTH = 8 };

enum AccessKeyLength { ACCESS_KEY_LENGTH = 12 };

// 90: the serial number and access key the client answers the port map's 91 greeting with
// (TProtocol::recv_pso_regist_connect).
class TSendPsoRegistConnect {
public:
    packet_header header;
    char serial_number[17];
    char access_key[17];
    u16 padding;

public:
    void bswap();
};

// 02, 17/9B and 91: a server greeting with its copyright text and the two encryption keys.
// TProtocol::handle_cmd_02 answers the lobby server's 02 with 9E (TSendLogin); handle_cmd_9B answers the
// port map's 17 and 9B with DB (TSendVerifyLicense); recv_pso_regist_connect answers 91 with 90.
class TRecvPsoRegistConnect {
public:
    packet_header header;
    char copyright[64];
    u32 server_key;
    u32 client_key;

public:
    void bswap();
};

LAYOUT_ASSERT(TRecvPsoRegistConnectSize, sizeof(TRecvPsoRegistConnect) == 0x4C);

// DB: the account check the client answers a 9B greeting with.
class TSendVerifyLicense {
public:
    TSendVerifyLicense();
    void bswap();

    packet_header header;
    char serial_number_v1[16];
    char access_key_v1[16];
    char serial_number[16];
    char access_key[16];
    TPlySmth hardware_id;
    u32 sub_version;
    char serial_number2[48];
    char access_key2[48];
    char password[48];
};

LAYOUT_ASSERT(TSendVerifyLicenseSize, sizeof(TSendVerifyLicense) == 0xE0);

// 9E: the login the client sends after the lobby server's 02 greeting. Without the
// meet-user extension only the first 0xEC bytes go out.
class TSendLogin {
public:
    TSendLogin();
    void bswap();

    packet_header header;
    TPlyGuildCardTag tag;
    TPlySmth hardware_id;
    u32 sub_version;
    u8 is_extended;
    u8 language;
    u8 pad_1A[2];
    char serial_number_v1[16];
    char access_key_v1[16];
    char serial_number[16];
    char access_key[16];
    char serial_number2[48];
    char access_key2[48];
    char name[16];
    TPlyClientConfig client_config;
    TPlyMeetUserExtension extension;
};

LAYOUT_ASSERT(TSendLoginConfigOffset, offsetof(TSendLogin, client_config) == 0xCC);
LAYOUT_ASSERT(TSendLoginSize, sizeof(TSendLogin) == 0x150);

struct _packet {
    void bswap() {
        header.bswap();
    };

    packet_header header;
    u8 data[0x7c00 - sizeof(packet_header)];
};

union packet {
    struct _packet pkt;
    u8 bytes[0x7c00];
};

// 8A: the name of the lobby the client is in, the answer to TProtocol::send_lobby_name_request.
// start_lobby_name_request installs receive_lobby_name as the handler before it asks.
enum LobbyNameLength { LOBBY_NAME_LENGTH = 16 };

struct TRecvLobbyName {
    packet_header header;
    char name[LOBBY_NAME_LENGTH];

    void bswap();
};

LAYOUT_ASSERT(TRecvLobbyNameSize, sizeof(TRecvLobbyName) == 0x14);

// 88: one player's lobby arrow colour.
struct TArrowColorEntry {
    TPlyGuildCardTag tag;
    u32 color;

    void bswap();
};

LAYOUT_ASSERT(TArrowColorEntrySize, sizeof(TArrowColorEntry) == 0xC);

// 88: the lobby arrow colours of the players in the lobby (TProtocol::handle_cmd_88 passes them to
// apply_arrow_colors). The client sets its own with 89 (TProtocol::send_lobby_arrow, colour in
// header.flags).
struct TArrowColorList {
    packet_header header;
    TArrowColorEntry entries[16];

    void bswap();
};

LAYOUT_ASSERT(TArrowColorListSize, sizeof(TArrowColorList) == 0xC4);

// B1: the server's current time as text, the answer to TProtocol::send_server_time_request. The three
// bytes after it carry the lobby state flags (lobby_state_flags). TProtocol::handle_cmd_B1 passes the text
// to TLobby::reset_lobby_state.
struct TRecvServerTime {
    packet_header header;
    char time[25];
    s8 time_flags_low;
    s8 time_flags_mid;
    s8 time_flags_high;

    void bswap();
};

LAYOUT_ASSERT(TRecvServerTimeSize, sizeof(TRecvServerTime) == 0x20);

// 96: the character's creation time and save counter, sent before it is saved
// (TProtocol::send_character_save_info).
struct CharacterSaveInfoPacket {
    packet_header header;
    u32 creation_timestamp;
    u32 event_counter;

    void bswap();
};

// A0 and A1: ask for the ship or block list (TProtocol::send_ship_list_request,
// send_block_list_request). The server answers with a menu list of the same command.
struct ChangeShipOrBlockPacket {
    ChangeShipOrBlockPacket();

    packet_header header;
    TPlyGuildCardTag tag;
    u8 unused[16];

    void bswap();
};

// D8: one player's name and info board text.
struct TInfoBoardEntry {
    char name[16];
    char text[172];
};

LAYOUT_ASSERT(TInfoBoardEntrySize, sizeof(TInfoBoardEntry) == 0xBC);

// D8: the info boards of the players in the lobby, the answer to TProtocol::send_info_board_request.
// TProtocol::handle_cmd_D8 passes them to TLobby::handle_info_board.
struct TRecvInfoBoard {
    packet_header header;
    TInfoBoardEntry entries[12];

    void bswap();
};

LAYOUT_ASSERT(TRecvInfoBoardSize, sizeof(TRecvInfoBoard) == 0x8D4);

// C5: the challenge mode records of the players in the lobby; header.flags is the record count.
// TProtocol::handle_cmd_C5 passes them to TLobby::copy_player_records.
struct TRecvChallengeData {
    packet_header header;
    TPlyChallenge records[12];

    void bswap();
};

LAYOUT_ASSERT(TRecvChallengeDataSize, sizeof(TRecvChallengeData) == 0xD54);

// D0 and D3: the items one player offers in a trade. TProtocol::send_trade_list sends the client's offer
// (D0); TProtocol::handle_cmd_D3 passes the partner's (D3) to handle_trade_received_items.
struct TTradeList {
    packet_header header;
    u16 target_client_id;
    u16 item_count;
    TItemData items[32];

    void bswap();
    // Fills the list with the local player's offer, addressed to the trade partner.
    void build_from_trade_window();
};

LAYOUT_ASSERT(TTradeListSize, sizeof(TTradeList) == 0x288);

// AA: a quest statistic the client reports to the server (TProtocol::send_statistic, the quest opcode
// send_statistic).
struct TSendQuestStatistic {
    packet_header header;
    u16 id;
    u16 unused;
    u16 first_label;
    u16 second_label;
    u32 values[8];

    void bswap();
};

LAYOUT_ASSERT(TSendQuestStatisticSize, sizeof(TSendQuestStatistic) == 0x2C);

// AB: the server's answer to a quest statistic query. TProtocol::handle_cmd_AB passes the value to the
// lobby's AB handler.
struct TRecvQuestStats {
    packet_header header;
    u16 value;

    void bswap();
};

// 9F: the client config, the answer to the server's 9F (TProtocol::handle_cmd_9F).
struct TSendClientConfig {
    packet_header header;
    TPlyClientConfig config;

    void bswap();
};

LAYOUT_ASSERT(TSendClientConfigSize, sizeof(TSendClientConfig) == 0x24);

#define RECV_PACKET_HANDLERS                                                                                           \
    o(handle_unused_login, int ok) o(handle_03_recv_regist, int state) o(                                              \
        handle_04_recv_login, unsigned int error_code) o(handle_05_recv_logout, void)                                  \
        o(handle_07_A0_A1_recv_dir_list, int entry_count, GameListEntry *entries, GameListEntry &entry_0) o(           \
            handle_08_recv_game_list, int entry_count, GameListEntry *entries,                                         \
            GameListEntry &entry_0) o(handle_01_recv_error, const char *mesg) o(handle_06_recv_chat,                   \
                                                                                TPlyGuildCardTag &tag, char *mesg)     \
            o(handle_11_recv_message, const char *mesg, u8 unused) o(handle_1A_D5_recv_text, const char *text) o(      \
                handle_0E_recv_start_game, TPlyJoinLobbyData *entries, u8 entry_count, int lobby_entry_idx)            \
                o(unused7, void) o(handle_64_recv_start_game3, TPlyJoinGame &join_data) o(unused8, void) o(            \
                    handle_67_recv_start_lobby2, TPlyJoinLobbyEntry *entries, int entry_count, int client_id,          \
                    int leader_id, int lobby_number,                                                                   \
                    int block_number,                                                                                  \
                    int enable_battle_mode,                                                                            \
                    int event) o(handle_80_recv_generate_id,                                                           \
                                 TRecvGenerateID gen_id) o(unused9, void)                                              \
                    o(handle_65_recv_burst_game, TPlyJoinLobbyEntry *entries, int leader_id, int disable_udp) o(       \
                        handle_66_recv_exit_game,                                                                      \
                        unsigned int client_id,                                                                        \
                        int leader_id,                                                                                 \
                        int disable_udp) o(handle_68_recv_burst_lobby, TPlyJoinLobbyEntry *entries,                    \
                                           int leader_id) o(handle_69_recv_exit_lobby, int client_id, int leader_id)   \
                        o(handle_18_90_9A_recv_pso_regist_check, unsigned int state) o(                                \
                            handle_92_9C_register_response_packet,                                                     \
                            int state) o(unused10,                                                                     \
                                         void) o(handle_95_request_character_data_packet,                              \
                                                 void) o(handle_81_recv_chat_message, TChatMessage &chat_message)      \
                            o(handle_41_recv_user_ans, TUserAns &user_ans) o(send_96_unused, void) o(                  \
                                handle_97_checksum_reply_packet,                                                       \
                                int flags) o(handle_B1_current_time_packet, char *time)                                \
                                o(handle_C0_choice_search_option_packet, TRecvChoiceSearchOptions *options) o(         \
                                    handle_C4_choice_search_reply_packet,                                              \
                                    ChoiceSearchResultList                                                             \
                                        *results) o(handle_D8_infoboard_packet, TRecvInfoBoard *info_board)            \
                                    o(handle_A2_recv_quest_menu_list, TMenuList<QuestListEntry, 30, 0> &quest_list) o( \
                                        handle_A3_recv_quest_menu_info,                                                \
                                        TPlyText<288>                                                                  \
                                            &info) o(handle_44_recv_download_head, TRecvDownloadHead &download_head)   \
                                        o(handle_13_recv_download, TRecvDownload &download) o(                         \
                                            handle_A4_recv_quest_list,                                                 \
                                            int entry_count,                                                           \
                                            TMenuList<QuestListEntry, 30, 0>                                           \
                                                &quest_list) o(handle_A5_recv_quest_info, TPlyText<288> &info)         \
                                            o(handle_A6_recv_vm_download_head, TRecvDownloadHead &download_head) o(    \
                                                handle_A7_recv_vm_download,                                            \
                                                TRecvDownload                                                          \
                                                    &download) o(unused11, void)                                       \
                                                o(handle_1F_recv_text_list, int entry_count, GameListEntry *entries,   \
                                                  GameListEntry                                                        \
                                                      &entry_0) o(handle_B0_recv_emergency_call, const char *mesg)     \
                                                    o(handle_88_player_arrow_color_list_packet, TArrowColorList *list) \
                                                        o(handle_8A_lobby_name_packet, char *name) o(                  \
                                                            handle_C5_player_challenge_data_packet,                    \
                                                            TPlyChallenge *records,                                    \
                                                            s32 count) o(handle_DA_lobby_event_packet, int theme)      \
                                                            o(handle_AB_quest_stats_response_packet, u16 value) o(     \
                                                                handle_D3_execute_trade_packet,                        \
                                                                TTradeList *trade_list)                                \
                                                                o(handle_D4_trade_result_packet, s32 state)            \
                                                                    o(handle_D1_advance_trade_state_packet, u8 state)

#define recv_packet_handler(name) recv_packet_handler_##name

#define o(name, ...) typedef void (*recv_packet_handler(name))(__VA_ARGS__);
RECV_PACKET_HANDLERS;
#undef o

struct recv_packet_handlers {
#define o(name, ...) recv_packet_handler(name) name;
    RECV_PACKET_HANDLERS;
#undef o
};

typedef void (TProtocol::*command_handler)(packet &pkt);

struct command_handler_entry {
    int command;
    command_handler handler;
};

// What TProtocol::set_server_info returns: the host name did not resolve, or the socket did not open.
enum server_connect_result {
    SERVER_CONNECT_OK = 0,
    SERVER_CONNECT_OPEN_FAILED = 1,
    SERVER_CONNECT_RESOLVE_FAILED = 2,
};

class TProtocol : public TTcpSocket {
public:
    TPlySmth m_hardware_id;
    TPlyGuildCardTag m_guildcard_tag;
    u16 m_sub_version;
    int m_regist_state;
    int m_connected;
    int m_joined_game;
    int m_has_meet_user_settings;
    int m_handle_pings_only;
    int m_entry_count;
    int m_unused;
    int m_lobby_list_count;
    int m_unused2;
    int m_udp_disabled;
    int m_language;
    u8 m_unused3[80];
    TPlyCharData m_character_data;
    u32 m_unused4;
    GameListEntry m_game_entries[64];
    GameListEntry m_game_entries2[64];
    LobbyListEntry m_lobby_entries[16];
    QuestListEntry m_quest_entries[30];
    u8 m_unused5[128];
    char m_serial_number_v1[17];
    char m_access_key_v1[17];
    char m_serial_number[48];
    char m_access_key[48];
    char m_password[64];
    char m_player_name[16];
    char m_serial_number2[17];
    char m_access_key2[17];
    TPlyClientConfig m_client_config;
    int m_packet_offset;
    int m_packet_size;
    union packet m_packet;
    struct recv_packet_handlers m_recv_handlers;

public:
    static void *operator new(size_t size);
    static inline void operator delete(void *ptr);
    TProtocol(TObject *parent, u16 sub_version, int language, char *serial_number, char *access_key, char *password);
    virtual ~TProtocol();
    const u8 next();

    virtual void run_task();
    virtual short send(void *data, size_t size);

    void some_stub();
    void handle_cmd_90(packet &pkt);
    void handle_cmd_9B(packet &pkt);
    void handle_cmd_88(packet &pkt);
    void handle_cmd_8A(packet &pkt);
    void handle_cmd_92(packet &pkt);
    void handle_cmd_95(packet &pkt);
    void handle_cmd_97(packet &pkt);
    void handle_cmd_B1(packet &pkt);
    void handle_cmd_C0(packet &pkt);
    void handle_cmd_C4(packet &pkt);
    void handle_cmd_02(packet &pkt);
    void handle_cmd_9A(packet &pkt);
    void handle_cmd_9C(packet &pkt);
    void handle_cmd_C5(packet &pkt);
    void handle_cmd_D3(packet &pkt);
    void handle_cmd_D5(packet &pkt);
    void handle_cmd_D7(packet &pkt);
    void handle_cmd_D8(packet &pkt);
    void handle_cmd_DA(packet &pkt);
    void handle_cmd_9F(packet &pkt);
    void handle_cmd_AB(packet &pkt);
    void handle_cmd_AC(packet &pkt);
    int handle_command(union packet *pkt);
    void parse_packet();
    void seq_jump(TRecvPort &port_info, TPlyMeetUserExtension &extension);

    void recv_error(packet &pkt);
    void recv_text(packet &pkt);
    void recv_regist(packet &pkt);
    void recv_login(packet &pkt);
    void recv_logout(packet &pkt);
    void recv_chat(packet &pkt);
    void recv_dir_list(packet &pkt);
    void recv_game_list(packet &pkt);
    void recv_text_list(packet &pkt);
    void recv_start_game(packet &pkt);
    void recv_start_game3(packet &pkt);
    void recv_start_lobby2(packet &pkt);
    void recv_banner(packet &pkt);
    void recv_banner_head(packet &pkt);
    void recv_download_head(packet &pkt);
    void recv_vm_download_head(packet &pkt);
    void recv_vm_download(packet &pkt);
    void recv_download(packet &pkt);
    void recv_upload(packet &pkt);
    void recv_message(packet &pkt);
    void recv_port(packet &pkt);
    void recv_battle_data(packet &pkt);
    void recv_system_file(packet &pkt);
    void recv_pso_data(packet &pkt);
    void recv_pso_data_long(packet &pkt);
    void recv_generate_id(packet &pkt);
    void recv_room_info(packet &pkt);
    void recv_user_ans(packet &pkt);
    void recv_ping(packet &pkt);
    void recv_chat_message(packet &pkt);
    void recv_quest_menu_list(packet &pkt);
    void recv_quest_menu_info(packet &pkt);
    void recv_quest_list(packet &pkt);
    void recv_quest_info(packet &pkt);
    void recv_emergency_call(packet &pkt);
    void recv_burst_game(packet &pkt);
    void recv_exit_game(packet &pkt);
    void recv_burst_lobby(packet &pkt);
    void recv_exit_lobby(packet &pkt);
    void recv_pso_regist_connect(packet &pkt);
    void recv_pso_regist_check(packet &pkt);
    void recv_trade_result(packet &pkt);
    void recv_advance_trade_state(packet &pkt);

    void send_character_save_info(int creation_timestamp, int event_counter);
    void send_quest_menu_request();
    void send_block_list_request();
    void send_ship_list_request();
    void send_simple_mail(TChatMessage &message);

    void send_quest_barrier();
    void send_statistic(u16 id, u16 first_label, u16 second_label, u32 *values);
    void send_download_head(u8 flags, const char *filename);
    void send_trade_list(TTradeList *list);
    void send_message_box_closed();
    void send_cancel_trade();
    void send_trade_ready();
    void send_info_board_request();
    void send_disable_auto_reply();
    void send_lobby_name_request();
    void send_lobby_arrow(int arrow);
    void send_choice_search_options_request();
    void send_choice_search(TPlyChoiceSearchConfig &parameters);
    void send_choice_search_parameters(TPlyChoiceSearchConfig &parameters);
    void send_server_time_request();
    void send_server_time_accepted();
    void send_quest_menu_closed();
    void send_6F_burst_done();
    void send_c6_packet(TBlockedSenders *senders);
    void send_text_packet_c7(char *str);
    void send_text_packet_D9(char *str);
    s32 send_login_9e_extended(const char *player_name, int udp_disabled);
    server_connect_result set_server_info(const char *serial_v1, const char *access_key_v1, const char *serial,
                                          const char *access_key, const char *host, u16 port);
    void send_keepalive();
    void send_register_9c();

    void send_regist();
    int send_login2(int disable_udp);
    int send_login3();
    void send_logout();
    void send_chat(TPlyGuildCardTag &tag, char *mesg);
    void send_action(GameListEntry &selection, const char *action_name, const char *password);
    void send_action(GameListEntry &selection, u8 flags, const char *action_name, const char *password);
    void send_info(TPlyGuildCardTag &tag);
    void send_game_list();
    void send_text_list();
    void send_chara_data_v2(TPlyCharData &char_data, TPlyChallenge &challenge,
                            TPlyChoiceSearchConfig &choice_search_config, TBlockedSenders &blocked_senders,
                            TPlyText<512> &auto_reply, char *info_board);
    void send_update_chara_data_v2(TPlyCharData &char_data, TPlyChallenge &challenge,
                                   TPlyChoiceSearchConfig &choice_search_config, TBlockedSenders &blocked_senders,
                                   TPlyText<512> &auto_reply, char *info_board);
    void send_pso_data(game_command_header &packet, u32 size);
    void send_pso_data2(u32 flags, game_command_header &packet, u32 size);
    void send_pso_data_long2(u32 flags, long_game_command &packet, size_t size);
    void send_room_change(int idx);
    void send_find_user(TPlyGuildCardTag tag, u32 gc_num);
    void send_create_game(const char *name, const char *password, u8 difficulty, u8 battle_mode, u8 challenge_mode,
                          s32 episode);
};

// The bits of lobby_state_flags the game reads: update_periodic_tick sends a keepalive every 900 frames, and
// tick_sound_voice leaves interrupts enabled around the MusyX start call.
enum lobby_state_flag {
    LOBBY_STATE_FLAG_KEEPALIVE = 0x1,
    LOBBY_STATE_FLAG_SOUND_START_UNMASKED = 0x2,
};

extern s32 lobby_state_flags;

#endif
