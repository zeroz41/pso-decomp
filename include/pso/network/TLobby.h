#ifndef PSO_NETWORK_TLOBBY_H
#define PSO_NETWORK_TLOBBY_H

#include "types.h"
#include "pso/network/LobbyRuleSettings.h"

struct NJS_SPRITE;
struct BmlResource;
struct AsyncFileReadRequest;
struct EnemySetRecord;
struct TChallenge;
struct TShopSequence;
class TEnemyTaskList;
template <size_t size> struct TPlyText;
class TPlyJoinGame;
struct PlayerSyncRecord;
struct G_ClientIDHeader;
struct G_ResumeGame_6x72;
struct G_SetQuestFlags_V2_V3_6x6F;
struct AdxfHandle;
struct extended_game_command_header;
struct FloorObjectSetRow;
struct QuestChunkHeader;
struct ObjectSetData;
class GameListEntry;
class QuestListEntry;
template <typename T, int num_entries, int num_pad_entries> class TMenuList;
struct GuildCardRecord;

struct ShortMailEntry;
struct player_stats;
struct AttackParams;
struct SymbolChatPayload;
struct TAdDialingMessageWindow;
struct ObjectSetData;
struct TObjQuestColApcINW;
struct ActorParamBlock;
union BattleMovementParams;
#include <cri/adx/AdxCallbacks.h>
#include <cri/gcrna/GcrnaError.h>
#include "pso/system/task/TObject.h"
#include "pso/item/TItemData.h"

struct NJS_TEXLIST;
class TObjPlayer;
class TProtocol;
class TUserAns;
class TWindowMenuIconLine;
struct TWindowMessage;
struct TPlyChallenge;
struct TRecvInfoBoard;
class TRecvDownload;
struct TRecvChoiceSearchOptions;
struct ChoiceSearchResultList;
s32 LoadBmlExec(BmlResource *bml, const char *name);

struct AdxbDecoder;
struct SjRingBuffer;
struct GcrnaStream;

struct TObjTombstone;
struct TObjTombstoneSpot;
class TPlyJoinLobbyEntry;

// A lobby server's host name and port.
struct LobbyServerAddress {
    const char *host;
    s32 port;
};

// TLobby::lobby_state values, named after the run_task handler or the function that sets them.
enum lobby_state_id {
    LOBBY_STATE_IDLE = 0,
    LOBBY_STATE_TEAM_SELECT = 1,
    LOBBY_STATE_WARP_MENU = 3,
    LOBBY_STATE_TEAM_MENU = 4,
    LOBBY_STATE_SHIP_BLOCK_MENU = 5,
    LOBBY_STATE_GAME_LIST = 6,
    LOBBY_STATE_SHIP_SELECT = 7,
    LOBBY_STATE_BLOCK_SELECT = 8,
    LOBBY_STATE_KEYBOARD = 9,
    LOBBY_STATE_MAKE_TEAM_WINDOW = 10,
    LOBBY_STATE_CONNECTION_LOST = 12,
    LOBBY_STATE_MESSAGE = 13,
    LOBBY_STATE_UI_DESTROYED = 14,
    LOBBY_STATE_BURST_DONE = 15,
    LOBBY_STATE_CARD_LIST = 17,
    LOBBY_STATE_ACTION_SENT = 18,
    LOBBY_STATE_ROOM_CHANGE = 19,
    LOBBY_STATE_ERROR_MESSAGE = 20,
    LOBBY_STATE_GAME_LIST_SELECT = 21,
    LOBBY_STATE_LOBBY_TEXT = 22,
    LOBBY_STATE_DEFERRED_SETUP = 23,
    LOBBY_STATE_MAKE_TEAM_MENU = 24,
    LOBBY_STATE_ARROW_MENU = 25,
    LOBBY_STATE_SCROLL_TEXT = 26,
};

// TLobby::deferred_player_setup_state: what process_deferred_player_setup runs.
enum deferred_player_setup_id {
    DEFERRED_SETUP_NONE = 0,
    DEFERRED_SETUP_LOBBY_PLAYERS = 2,   // add_lobby_members: construct_lobby_players
    DEFERRED_SETUP_MAKE_PLAYERS = 4,    // handle_game_join: make_players
    DEFERRED_SETUP_UPDATE_LOCATION = 5, // update_state_with_location
};

struct TLobby : public TObject {
    TLobby(TObject *parent);
    virtual ~TLobby();
    virtual void run_task();
    static void on_game_player_add(TPlyJoinLobbyEntry *entries, int leader_id, int disable_udp);
    static s32 get_filtered_event_theme();
    static void dispatch_by_index(s32 index);
    static void open_scroll_text_window(const char *text);
    void render();
    static void install_game_join_handlers();
    static void build_location_text();
    static void send_status_packet();
    // Empty free half of set_ending_callback in the scene load/free tables
    static void clear_game_join_handlers();
    static void disconnect_protocol();

    static s32 is_idle();
    static void send_game_character();
    static void make_players();

    // Returns 1 when a load step failed or a reset request arrived (the load is aborted), 0 when the area loaded.
    // Sets the callback run_reset_callback runs (reset_callback).
    // Empties the com card list on floor load and unload.
    static void reset_lobby_state(char *time);
    // Receive handlers for DA (lobby event), D8 (info boards), C4 (choice search results), C0 (choice search options).
    static void set_lobby_event_theme(int theme);
    // Empties the com card list and clears its flag.
    // Stores the local player's battle score in its score slot and returns it (0 with no player).
    // Members other code calls by their mangled names.
    static void add_lobby_members(TPlyJoinLobbyEntry *, int, int, int);
    static void close_all_windows();
    static void close_and_send_text_list();
    static void enter_action_sent();
    static void show_lobby_message(int msg);
    static void close_current_dialog();
    static void request_block_list();
    static void open_team_menu();
    static void destroy_all_objects();
    static void destroy_lobby_ui();
    static void handle_transport_menu();
    static void handle_password_keyboard();
    static void handle_create_game_window();
    static void handle_game_join(TPlyJoinGame &join_data);
    static void handle_game_list_select();
    static void handle_lobby_enter(TPlyJoinLobbyEntry *, int, int, int, int, int, int, int);
    static void handle_login_result(unsigned int);
    static void handle_regist_check(int);
    static void handle_register_name_result(int);
    static void handle_register_result(int);
    static void handle_short_list_input();
    static void handle_checksum_reply(int);
    static void handle_team_select();
    static void handle_regist_check_result(unsigned int);
    static void handle_warp_menu_input();
    static void open_marker_menu();
    static void open_download_list_window(int entry_count, TMenuList<QuestListEntry, 30, 0> &quest_list);
    static void open_information_list(int entry_count, GameListEntry *entries, GameListEntry &entry_0);
    static void open_keyboard_window();
    static void open_lobby_warp_menu();
    static void open_make_team_window(int);
    static void open_make_team_menu();
    static void open_ship_block_select_menu(int entry_count, GameListEntry *entries, GameListEntry &entry_0);
    static void open_transport_menu();
    static void process_deferred_player_setup();
    static void queue_static_object_destruction();
    static void remove_player(unsigned int, int, int);
    static void request_game_list();
    static void disconnect_with_message(int msg);
    static void reset_state_flags();
    static void request_ship_list();
    static void run_join_lobby_connect(TObject *parent);
    static void send_logout();
    static void send_position_update();
    static void send_room_change(int);
    static void send_selected_character();
    static void show_select_ship_prompt();
    static void show_select_block_prompt();
    static void show_information_prompt();
    static void show_online_message(int);
    static void update();
    static void update_block_jump_list();
    static void update_card_list_window();
    static void handle_marker_menu();
    static void update_game_list_menu();
    static void update_make_team_menu();
    static void handle_team_menu();
    static void update_scroll_close();
    static void update_ship_select_window();
    static void update_short_list();
    static void update_state();
    void queue_join_entry_exit_on_input();

    // Lobby state shared by the lobby screens.
    static TProtocol *protocol_instance;
    static TWindowMenuIconLine *list_window;
    static s32 lobby_state; // the run_task state
    static TWindowMessage *current_dialog_window;
    static TWindowMessage *download_list_window;
    static TWindowMessage *join_entry_window_obj;
    static TWindowMessage *card_list_window;
    static s32 event_theme_id;
    static s32 lobby_number;
    static s32 deferred_player_setup_state;
    static s32 join_state_flag;
    static TLobby *join_lobby_controller;
    static s16 pending_member_count;
    static s32 idle_timeout_active;
    static s32 block_number; // from the 0x67 lobby join packet
    static s32 join_lobby_idle_timer;
    static s32 player_setup_pending;
    static s16 pending_local_client_id; // add_lobby_members' client id, for construct_lobby_players
    static int date_seconds;
    static s32 card_list_selected_index;
    static s32 room_change_pending; // set by send_room_change, cleared when the lobby is entered
    static s32 login_pending_flag;
    static s32 connection_lost;
    static s32 lobby_entered_flag;
    static s32 lobby_block_high; // high byte of the 0x67 lobby join packet's block number; never read
};

// The team menu's third choice (LOBBY_TEAM_MENU_CLOSE_UNUSED, never added): closes every lobby window.
void close_all_windows();

void send_6x75_quest_flag(u16 flag, s16 action, s32 difficulty);
void send_6x75_quest_flag_cur_difficulty(u16 flag, s16 action);

void destroy_global_object();

void destroy_download_server(TObject *fade);

void queue_destruction_and_cleanup(TObject *fade);

void release_scene_resources();

void init_fadeout_state(void (*callback)());

LAYOUT_ASSERT(TLobby_size, sizeof(TLobby) == 0x1C);
// The object set entry new ground items take their placement from, and
// whether placing one shows the drop effect.
extern ObjectSetData *item_object_set_data;
extern s32 item_ground_placement_enabled;

// 1 when the local player stands on another floor than the current one (never in split screen).
s32 is_local_player_off_current_floor();

class TPlyCharData;

class TQuestThread;
// The AB (quest stats response) handler: starts the quest thread at `label`.
TQuestThread *create_quest_stats_thread(s32 label);

char *get_lobby_name();

struct game_subcommand;

// 6x6B-6x6E: the compressed game-state blocks a joining client receives; 6x70: a player's state and inventory.
void handle_6x6B_sync_game_state(game_subcommand *subcommand);
void handle_6x6C_sync_game_state(game_subcommand *subcommand);
void handle_6x6D_sync_game_state(game_subcommand *subcommand);
void handle_6x6E_sync_game_state(game_subcommand *subcommand);
void handle_6x70_sync_player_disp_and_inventory(game_subcommand *subcommand);

// The battle rule settings (0x24 bytes) the TLobby rule accessors read and write.

class TObject;

// A5: the quest info text, shown in the card list window.
void show_card_list_message(TPlyText<288> &info);
void show_join_entry_message(s32 id);
void handle_game_list(int entry_count, GameListEntry *entries, GameListEntry &entry_0);

// A copy of one player record of a 65 or 68 join (TLobby::on_game_player_add, on_lobby_player_add).
struct LobbyPlayerEntry {
    u8 tag[8];
    u32 ip_addr;
    s32 client_id;
    char name[16];
    u8 char_data[1052];
};

void construct_lobby_players(TPlyJoinLobbyEntry *records, s32 count, int self_id, s32 unused);

char *get_password_input_buffer(void);

extern TPlyChallenge lobby_player_status_records[];

TPlyJoinLobbyEntry *copy_join_lobby_entry(TPlyJoinLobbyEntry *dst, TPlyJoinLobbyEntry *src);

const char *get_connection_message_text(s32 id);
char *get_access_key_input_buffer(void);
char *get_raw_serial_input_buffer(void);
void set_quest_list_online_state(s32 state);

extern TObject *lobby_player_construction_window;

struct gc_tag;

// Defined near the end of TLobby.cpp (its included TLobbyHelpers.h); the code before calls them.
void init_6x6F_quest_flags_packet(G_SetQuestFlags_V2_V3_6x6F *packet);
void init_6x72_resume_packet(G_ResumeGame_6x72 *packet);
void bswap_and_send_extended_subcommand(void *p, u32 client_id);
void set_item_drop_server_seed(u32 seed);
void set_area_random_seed(int a0);
const char *get_online_message_text(s32 id);
TPlyCharData *copy_char_data(TPlyCharData *dst, TPlyCharData *src);
void copy_guild_card_tag_triplet(gc_tag *dst, gc_tag *src);

inline s32 TLobby::is_idle() {
    return (u8)(lobby_state == LOBBY_STATE_IDLE);
}

// Functions of other files whose callers include this header.
// Frees the resource files loaded under root (MallocLoadFilePrc.cpp).
void free_resource_files_with_root(const void *root);
// Starts a fade in from black; callback runs when it ends (TFadeCtrl.cpp).
void begin_fade_in_from_black(void (*callback)());
void clear_quest_active_flag();
void clear_challenge_task_created();
int get_short_mail_entry_count();
void send_find_user_self_tag(s32 gc_num);
void reset_com_card_list_on_unload();
void clear_short_mail_flag_4();
// The info board (InfoBoardState.cpp): the player's own text (CharacterSaveRecord), and the reply to
// request_info_board.
char *get_info_board_text();
void store_info_board_response(TRecvInfoBoard *info_board);

// Area loading and its resource tables (AreaResourceLoad.cpp).
void abort_area_load();
s32 load_area_resources();
s32 run_area_load_tables();
void free_area_resources();
void create_area_tasks();
// Four-player challenge clear times (ChallengeModeState.cpp).
s32 get_clamped_time_limit();
s32 is_challenge_4p_time_out_of_range(s32 seed);
// Online session helpers that keep none of TLobby's state (TLobby.cpp, TLobbyHelpers.h).
s32 is_choice_search_disabled(s32 client_id);
void set_lobby_player_count(int);
char *get_serial_number_string();
void send_packet_60(G_ResumeGame_6x72 *packet);
void bswap_header_fields(extended_game_command_header *header);
void bswap_and_handle_packet(G_SetQuestFlags_V2_V3_6x6F *packet, int client_id);
void bswap_player_data(PlayerSyncRecord *record);
s32 get_option_state();
void append_local_client_message(const char *mesg);
void store_lobby_player_status_records(TPlyChallenge *records, s32 count);
void init_player_window_effect();
void update_player_window();
const char *get_online_message(int);
void handle_choice_search_options(TRecvChoiceSearchOptions *options);
void handle_choice_search_results(ChoiceSearchResultList *results);
void handle_info_board(TRecvInfoBoard *info_board);
void on_lobby_player_add(TPlyJoinLobbyEntry *entries, int leader_id);
void open_udp_socket_for_player(s32 client);
void retire_lobby_player(int, int);
void send_6x6D_item_state(s32 client_id);
void send_6x6E_sync_game_state(int);
void send_6x70_player_data(int);
void send_6x71_to_player(s32 client_id);
void send_cmd_6B(s32 client_id);
void send_compressed_packet_6c(s32 client_id);

#endif
