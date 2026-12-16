/* The lobby server commands of Episode I & II Plus on GameCube, and the types that carry them.
 *
 * Every command starts with a packet_header (protocol.h): the command number, a flags byte whose
 * meaning depends on the command, and the size in bytes with the header. TProtocol::handle_command
 * (TProtocol.cpp) looks a received command up in its handler table. The handler copies the packet
 * into its type, swaps the bytes and passes it to the callback in TProtocol::m_recv_handlers, which
 * the TLobby constructor installs. The client sends its commands with the TProtocol::send_*
 * functions. The game subcommands that 60, 62, 6C and 6D carry are in subcmd_6x.h.
 *
 * The types are our own (TProtocol.h, packet_classes.h, choice_search.h); their comments give the
 * details. Their sizes agree with newserv (MIT licence, Copyright (c) 2024 Martin Michelsen; see
 * third_party/LICENSES/newserv-MIT.txt) except where our code says otherwise. Commands this client
 * neither sends nor handles are listed by number at the end.
 *
 * Received (handler table of TProtocol::handle_command):
 *   01        TMessageBox           RcvError -> handle_error
 *   02        TRecvPsoRegistConnect handle_cmd_02 (lobby server greeting; answered with 9E)
 *   03        packet_header         RcvRegist -> TLobby::handle_register_name_result (flags)
 *   04        TPlyRecvLogin         RcvLogin -> TLobby::handle_login_result (flags: error code)
 *   05        packet_header         RcvLogOut -> TLobby::queue_static_object_destruction
 *   06        TMessageBox           RcvChat -> TWindowCtrl::handle_recv_chat
 *   07 A0 A1  TMenuList<GameListEntry, 64, 1>  RcvDirList -> TLobby::open_ship_block_select_menu
 *   08        TMenuList<GameListEntry, 64, 1>  RcvGameList -> handle_game_list
 *   0E        TPlyStartGame         RcvStartGame (no handler installed)
 *   11        TMessageBox           RcvMessage -> handle_server_message
 *   12 16 1C 14                     RcvBaner, RcvBanerHead, RcvSystemFile, RcvUpLoad: empty
 *   13 A7     TRecvDownload         RcvDownLoad, RcvVMDownLoad (acknowledged with TSendDownloadHead)
 *   17 9B     TRecvPsoRegistConnect handle_cmd_9B (port map greeting; answered with DB)
 *   18 90 9A  packet_header         RcvPsoRegistCheck, handle_cmd_9A -> TLobby::handle_regist_check_result (flags)
 *   19        TRecvPort             RcvPort (reconnect to the address it carries)
 *   1A D5     TPlyText<1024>, TPlyText<0x1000>  RcvText, handle_cmd_D5 -> TLobby::open_scroll_text_window
 *   1B        packet_header         RcvBattleData (ignored)
 *   1D        packet_header         RcvPing (answered with 1D)
 *   1F        TMenuList<GameListEntry, 64, 1>  RcvTextList -> TLobby::open_information_list
 *   41        TUserAns              RcvUserAns -> handle_user_search_answer
 *   44 A6     TRecvDownloadHead     RcvDownLoadHead, RcvVMDownLoadHead (acknowledged)
 *   60 62     TRecvPsoData          RcvPsoData (game subcommand)
 *   6C 6D     TRecvPsoDataLong      RcvPsoDataLong (long game subcommand)
 *   64        TPlyJoinGame          RcvStartGame3 -> TLobby::handle_game_join
 *   65 68     TPlyJoinLobby         RcvBurstGame, RcvBurstLobby -> TLobby::on_game_player_add,
 *                                   TLobby::on_lobby_player_add
 *   66 69     TRecvExit             RcvExitGame, RcvExitLobby -> TLobby::remove_player,
 *                                   TLobby::retire_lobby_player
 *   67        TPlyJoinLobby         RcvStartLobby2 -> TLobby::handle_lobby_enter
 *   80        TRecvGenerateID       RcvGenerateID -> handle_generate_id
 *   81        TChatMessage          RcvChatMessage -> receive_short_mail
 *   83        TMenuList<LobbyListEntry, 16, 0>  RcvRoomInfo (keeps the lobby list)
 *   88        TArrowColorList       handle_cmd_88 -> apply_arrow_colors
 *   8A        TRecvLobbyName        handle_cmd_8A -> receive_lobby_name
 *   91        TRecvPsoRegistConnect RcvPsoRegistConnect (port map greeting; answered with 90)
 *   92 9C     packet_header         RcvPsoRegist, handle_cmd_9C -> TLobby::handle_register_result (flags)
 *   95        packet_header         RcvRecognition -> TLobby::send_selected_character (sends 61)
 *   97        packet_header         RcvSaveCountCheck -> TLobby::handle_checksum_reply (flags)
 *   9F        packet_header         handle_cmd_9F (answered with TSendClientConfig)
 *   A2 A4     TMenuList<QuestListEntry, 30, 0>  recv_quest_menu_list, RcvQuestList ->
 *                                   copy_quest_list_data, TLobby::open_download_list_window
 *   A3 A5     TPlyText<288>         recv_quest_menu_info, recv_quest_info ->
 *                                   receive_quest_info, show_card_list_message
 *   AB        TRecvQuestStats       handle_cmd_AB -> the lobby's AB handler
 *   AC        packet_header         handle_cmd_AC -> handle_quest_ready (flags 0)
 *   B0        TMessageBox           RcvEmergencyCall -> TLobby::disable_window_flags
 *   B1        TRecvServerTime       RcvServerTime -> TLobby::reset_lobby_state
 *   C0        TRecvChoiceSearchOptions  handle_cmd_C0 -> TLobby::handle_choice_search_options
 *   C4        ChoiceSearchResultList    handle_cmd_C4 -> TLobby::handle_choice_search_results
 *   C5        TRecvChallengeData    handle_cmd_C5 -> TLobby::copy_player_records
 *   D1 D4     packet_header         recv_advance_trade_state, recv_trade_result -> apply_trade_items,
 *                                   handle_trade_result (flags)
 *   D3        TTradeList            handle_cmd_D3 -> handle_trade_received_items
 *   D7        packet_header         handle_cmd_D7 (sets lobby_count_value)
 *   D8        TRecvInfoBoard        handle_cmd_D8 -> TLobby::handle_info_board
 *   DA        packet_header         handle_cmd_DA -> TLobby::set_lobby_event_theme (flags: theme)
 *
 * Sent (TProtocol):
 *   03 04     TRegister             SndRegist, SndLogin2
 *   05        packet_header         SndLogout
 *   06        TMessageBox           SndChat
 *   08 1F     packet_header         SndGameList, SndTextList
 *   09 10     TSendAction           SndInfo, SndAction
 *   13 44 A6 A7  TSendDownloadHead  acknowledgements from the download handlers
 *   1D        packet_header         send_keepalive, RcvPing
 *   40        TFindUser             SndFindUser
 *   60 62     TRecvPsoData          SndPsoData, SndPsoData2
 *   61 98     TPlyJoinData          SndCharaData, SndUpdateCharaData
 *   6D        TRecvPsoDataLong      SndPsoDataLong2
 *   6F        packet_header         send_6F_burst_done
 *   81        TChatMessage          send_simple_mail
 *   84        TRoomChange           SndRoomChange
 *   89        packet_header         send_lobby_arrow (flags: arrow colour)
 *   8A        packet_header         send_lobby_name_request
 *   90        TSendPsoRegistConnect RcvPsoRegistConnect
 *   96        CharacterSaveInfoPacket  send_character_save_info
 *   99        packet_header         send_server_time_accepted
 *   9C        TSendPsoRegist        send_register_9c
 *   9E        TSendLogin            send_login_9e_extended, handle_cmd_02
 *   9F        TSendClientConfig     handle_cmd_9F
 *   A0 A1     ChangeShipOrBlockPacket  send_ship_list_request, send_block_list_request
 *   A2 A9     packet_header         send_quest_menu_request, send_quest_menu_closed
 *   AA        TSendQuestStatistic   send_statistic
 *   AC        packet_header         send_quest_barrier
 *   B1        packet_header         send_server_time_request
 *   C0 C8     packet_header         send_choice_search_options_request, send_disable_auto_reply
 *   C1        TCreateGame           SndCreateGame
 *   C2 C3     ChoiceSearchPacket    send_choice_search_parameters, send_choice_search
 *   C6        TBlockedSenders       send_c6_packet
 *   C7        TPlyText<512>         send_text_packet_c7
 *   D0        TTradeList            send_trade_list
 *   D2 D4 D6  packet_header         send_trade_ready, send_cancel_trade, send_message_box_closed
 *   D7        TSendDownloadHead     send_download_head
 *   D8        packet_header         send_info_board_request
 *   D9        TPlyText<172>         send_text_packet_D9
 *   DB        TSendVerifyLicense    handle_cmd_9B
 *
 * Not handled by this client (GameCube command numbers that other builds use):
 *   9D        login without the client config; this client logs in with 9E instead
 *   B2 B3     server code execution or memory checksum request, and the client's reply
 *   B7-BB C9-CC DC E0-EF  Episode III card game commands
 */

#ifndef PSO_PROTOCOL_COMMANDS_H
#define PSO_PROTOCOL_COMMANDS_H

// The command numbers. The names follow the functions, callbacks or types that send or handle
// them (list above); the greetings (02, 17, 91, 9B) are named after the comments there.
enum lobby_command_id {
    CMD_01_ERROR = 0x01,
    CMD_02_LOBBY_SERVER_GREETING = 0x02,
    CMD_03_REGIST = 0x03,
    CMD_04_LOGIN = 0x04,
    CMD_05_LOGOUT = 0x05,
    CMD_06_CHAT = 0x06,
    CMD_07_DIR_LIST = 0x07,
    CMD_08_GAME_LIST = 0x08,
    CMD_09_INFO = 0x09,
    CMD_0E_START_GAME = 0x0E,
    CMD_10_ACTION = 0x10,
    CMD_11_MESSAGE = 0x11,
    CMD_12_BANNER = 0x12,
    CMD_13_DOWNLOAD = 0x13,
    CMD_14_UPLOAD = 0x14,
    CMD_16_BANNER_HEAD = 0x16,
    CMD_17_PORT_MAP_GREETING = 0x17,
    CMD_18_REGIST_CHECK = 0x18,
    CMD_19_PORT = 0x19,
    CMD_1A_TEXT = 0x1A,
    CMD_1B_BATTLE_DATA = 0x1B,
    CMD_1C_SYSTEM_FILE = 0x1C,
    CMD_1D_PING = 0x1D,
    CMD_1F_TEXT_LIST = 0x1F,
    CMD_40_FIND_USER = 0x40,
    CMD_41_USER_ANS = 0x41,
    CMD_44_DOWNLOAD_HEAD = 0x44,
    CMD_60_PSO_DATA = 0x60,
    CMD_61_CHARA_DATA = 0x61,
    CMD_62_PSO_DATA = 0x62,
    CMD_64_JOIN_GAME = 0x64,
    CMD_65_BURST_GAME = 0x65,
    CMD_66_EXIT_GAME = 0x66,
    CMD_67_JOIN_LOBBY = 0x67,
    CMD_68_BURST_LOBBY = 0x68,
    CMD_69_EXIT_LOBBY = 0x69,
    CMD_6C_PSO_DATA_LONG = 0x6C,
    CMD_6D_PSO_DATA_LONG = 0x6D,
    CMD_6F_BURST_DONE = 0x6F,
    CMD_80_GENERATE_ID = 0x80,
    CMD_81_SIMPLE_MAIL = 0x81,
    CMD_83_ROOM_INFO = 0x83,
    CMD_84_ROOM_CHANGE = 0x84,
    CMD_88_ARROW_COLOR_LIST = 0x88,
    CMD_89_LOBBY_ARROW = 0x89,
    CMD_8A_LOBBY_NAME = 0x8A,
    CMD_90_REGIST_CHECK = 0x90, // also sent: the reply to the port map greeting (TSendPsoRegistConnect)
    CMD_91_PORT_MAP_GREETING = 0x91,
    CMD_92_REGISTER = 0x92,
    CMD_95_REQUEST_CHARACTER_DATA = 0x95,
    CMD_96_CHARACTER_SAVE_INFO = 0x96,
    CMD_97_CHECKSUM_REPLY = 0x97,
    CMD_98_UPDATE_CHARA_DATA = 0x98,
    CMD_99_SERVER_TIME_ACCEPTED = 0x99,
    CMD_9A_REGIST_CHECK = 0x9A,
    CMD_9B_PORT_MAP_GREETING = 0x9B,
    CMD_9C_REGISTER = 0x9C,
    CMD_9E_LOGIN_EXTENDED = 0x9E,
    CMD_9F_CLIENT_CONFIG = 0x9F,
    CMD_A0_SHIP_LIST = 0xA0,
    CMD_A1_BLOCK_LIST = 0xA1,
    CMD_A2_QUEST_MENU_LIST = 0xA2,
    CMD_A3_QUEST_MENU_INFO = 0xA3,
    CMD_A4_QUEST_LIST = 0xA4,
    CMD_A5_QUEST_INFO = 0xA5,
    CMD_A6_VM_DOWNLOAD_HEAD = 0xA6,
    CMD_A7_VM_DOWNLOAD = 0xA7,
    CMD_A9_QUEST_MENU_CLOSED = 0xA9,
    CMD_AA_QUEST_STATISTIC = 0xAA,
    CMD_AB_QUEST_STATS = 0xAB,
    CMD_AC_QUEST_BARRIER = 0xAC,
    CMD_B0_EMERGENCY_CALL = 0xB0,
    CMD_B1_SERVER_TIME = 0xB1,
    CMD_C0_CHOICE_SEARCH_OPTIONS = 0xC0,
    CMD_C1_CREATE_GAME = 0xC1,
    CMD_C2_CHOICE_SEARCH_PARAMETERS = 0xC2,
    CMD_C3_CHOICE_SEARCH = 0xC3,
    CMD_C4_CHOICE_SEARCH_RESULTS = 0xC4,
    CMD_C5_CHALLENGE_DATA = 0xC5,
    CMD_C6_BLOCKED_SENDERS = 0xC6,
    CMD_C7_TEXT_PACKET = 0xC7,
    CMD_C8_DISABLE_AUTO_REPLY = 0xC8,
    CMD_D0_TRADE_LIST = 0xD0,
    CMD_D1_ADVANCE_TRADE_STATE = 0xD1,
    CMD_D2_TRADE_READY = 0xD2,
    CMD_D3_EXECUTE_TRADE = 0xD3,
    CMD_D4_TRADE_RESULT = 0xD4, // also sent: send_cancel_trade
    CMD_D5_TEXT = 0xD5,
    CMD_D6_MESSAGE_BOX_CLOSED = 0xD6,
    CMD_D7_DOWNLOAD_HEAD = 0xD7, // sent by send_download_head; received, it only sets lobby_count_value
    CMD_D8_INFO_BOARD = 0xD8,
    CMD_D9_TEXT_PACKET = 0xD9,
    CMD_DA_LOBBY_EVENT = 0xDA,
    CMD_DB_VERIFY_LICENSE = 0xDB,
};

// The flags of the 04 login answer (TLobby::handle_login_result). The error codes are named after the message each
// one shows: "(No.103) Line is busy", "(No.104) You have already logged in", "(No.106) Wrong password", "(No.107) This
// serial number is suspended", "(No.108) The server is currently down for maintenance" and "(No.127) Wrong password".
// Any other code shows "(No.101) Attempt to connect to the server has failed".
enum login_result {
    LOGIN_RESULT_OK = 0,
    LOGIN_RESULT_LINE_BUSY = 1,
    LOGIN_RESULT_ALREADY_LOGGED_IN = 2,
    LOGIN_RESULT_WRONG_PASSWORD = 3,
    LOGIN_RESULT_SUSPENDED = 4,
    LOGIN_RESULT_MAINTENANCE = 5,
    LOGIN_RESULT_WRONG_PASSWORD_127 = 6,
};

// The flags of the 18 / 90 / 9A license check answers (TLobby::handle_regist_check_result). 0 and 2 log in, 1 registers
// first (send_register_9c); the rest are named after the message each one shows: "(No.125) Your PSO Access Key is
// invalid", "(No.126) Your PSO Serial Number is invalid", "(No.117) A valid HUNTERS LICENSE is required", "(No.116) The
// expiration date of the HUNTERS LICENSE cuts", "(No. 112)" to "(No. 114) Hunter's license is not registered under
// this Serial Number/Access Key", "(No.115) Connection Error", "(No.111) Your connection to the server has been
// suspended", "(No.118) All facility are under maintenance", "(No.119) The line was disconnected due to network
// error(s)" (also shown for any other code) and "(No.120) Line is busy".
enum regist_check_result {
    REGIST_CHECK_OK = 0,
    REGIST_CHECK_NOT_REGISTERED = 1,
    REGIST_CHECK_OK_2 = 2,
    REGIST_CHECK_BAD_ACCESS_KEY = 3,
    REGIST_CHECK_BAD_SERIAL_NUMBER = 4,
    REGIST_CHECK_LICENSE_REQUIRED = 7,
    REGIST_CHECK_LICENSE_EXPIRED = 8,
    REGIST_CHECK_NO_LICENSE_112 = 11,
    REGIST_CHECK_NO_LICENSE_113 = 12,
    REGIST_CHECK_NO_LICENSE_114 = 13,
    REGIST_CHECK_CONNECTION_ERROR = 14,
    REGIST_CHECK_SUSPENDED = 15,
    REGIST_CHECK_SUSPENDED_2 = 16,
    REGIST_CHECK_LICENSE_EXPIRED_2 = 17,
    REGIST_CHECK_LICENSE_REQUIRED_2 = 18,
    REGIST_CHECK_MAINTENANCE = 19,
    REGIST_CHECK_NETWORK_ERROR = 26,
    REGIST_CHECK_LINE_BUSY = 27,
};

#endif
