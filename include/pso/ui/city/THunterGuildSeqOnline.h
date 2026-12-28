#ifndef PSO_UI_CITY_THUNTERGUILDSEQONLINE_H
#define PSO_UI_CITY_THUNTERGUILDSEQONLINE_H

#include "types.h"
#include "pso/ui/city/TShopSequence.h"
#include "pso/system/task/TMainTask.h"

class TQuestThread;
class TWindowBase;
struct TWindowMenu;

// The state of both online counters (they share the numbering), named after what each
// update_state runs. 2 and 11 are the client's, 3, 8-10 and 13 the server's.
enum hunter_guild_online_state_id {
    HUNTER_GUILD_ONLINE_RESTORE_PLAYER_STATE = 0,
    HUNTER_GUILD_ONLINE_OPEN_GREETING = 1,
    HUNTER_GUILD_ONLINE_RESOLVE_ACTIVE_QUEST_RESULT = 2,
    HUNTER_GUILD_ONLINE_PARTY_CHECK = 3,
    HUNTER_GUILD_ONLINE_QUEST_SUCCESS_ACK = 4,  // after the reward message and the success callback
    HUNTER_GUILD_ONLINE_QUEST_FAILURE_ACK = 5,  // after the failure message and callback
    HUNTER_GUILD_ONLINE_OPEN_CANCEL_CHOICE = 6, // "Do you want to cancel this job?"
    HUNTER_GUILD_ONLINE_CANCEL_CHOICE = 7,
    HUNTER_GUILD_ONLINE_OPEN_QUEST_LIST = 8,
    HUNTER_GUILD_ONLINE_QUEST_LIST_CANCELLED = 9, // also after a failed download
    // on_quest_list_state_10, the quest list's callback2c, which only its never-set state 10 runs; closes like
    // HUNTER_GUILD_ONLINE_QUEST_LIST_CANCELLED
    HUNTER_GUILD_ONLINE_QUEST_LIST_CALLBACK_2C_UNUSED = 10,
    HUNTER_GUILD_ONLINE_LEADER_ONLY_ACK = 11, // "Only the leader may select / confirm a quest."
    HUNTER_GUILD_ONLINE_CLOSE = 12,
    HUNTER_GUILD_ONLINE_PARTY_NOT_READY_ACK = 13, // "You cannot accept the quest unless all ... are ready."
    HUNTER_GUILD_ONLINE_QUEST_LIST_OPEN = 14,     // a no-op: the quest list's callbacks set the next state
};

// exit_action of both online counters, after the fade-out callback close_window uses. The
// client just closes on HUNTER_GUILD_ONLINE_EXIT_SET_ONLINE_QUEST_SOURCE.
enum hunter_guild_online_exit_action_id {
    HUNTER_GUILD_ONLINE_EXIT_CLOSE = 0,
    HUNTER_GUILD_ONLINE_EXIT_CLEAR_QUEST_SOURCE = 1,
    HUNTER_GUILD_ONLINE_EXIT_SET_ONLINE_QUEST_SOURCE = 2,
};

// THunterGuildSeqOnline_Server::check_step, the steps of handle_party_check. Nothing sets 3
// (it does nothing).
enum hunter_guild_check_step_id {
    HUNTER_GUILD_CHECK_PARTY = 0,
    HUNTER_GUILD_WAIT_FOR_PARTY = 1,
    HUNTER_GUILD_RESOLVE_QUEST = 2,
};

// The hunter's guild counter in an online lobby: the client side and the
// server side. Both derive straight from TShopSequence (their ctors call it).
struct THunterGuildSeqOnline_Client : public TShopSequence {
    THunterGuildSeqOnline_Client(TObject *parent, TObjPlayer *player);
    virtual ~THunterGuildSeqOnline_Client();
    static TShopSequence *create(TObjPlayer *player);
    void update_state();
    void hold_player_for_service();
    void close_window();
    void handle_cancel_choice();
    void open_cancel_choice();
    void handle_quest_failure_ack();
    void handle_quest_success_ack();
    void handle_close();
    void open_greeting();
    void resolve_active_quest_result();
    TObject *counter_camera; // 0x2C: set_service_counter_camera
    s32 check_step;
    hunter_guild_online_exit_action_id exit_action;
    TQuestThread *quest_thread; // 0x38: TQuestThread::create_in_root
    TWindowMenu *choice_menu;   // 0x3C: create_yes_no_window
};

LAYOUT_ASSERT(THunterGuildSeqOnline_Client_size, sizeof(THunterGuildSeqOnline_Client) == 0x40);

struct THunterGuildSeqOnline_Server : public TShopSequence {
    THunterGuildSeqOnline_Server(TObject *parent, TObjPlayer *player);
    virtual ~THunterGuildSeqOnline_Server();
    static TShopSequence *create(TObjPlayer *player);
    void update_state();
    void hold_player_for_service();
    void close_window();
    void init_window();
    void handle_party_check();
    void open_quest_list();
    void handle_quest_success_ack();
    void handle_quest_failure_ack();
    void create_judgment_item_window();
    void handle_judgment_choice();
    void confirm_and_close_if_valid();
    // The quest list's callbacks: list cancelled (its state 9), quest files decompressed
    // (state 7) and an empty quest list (state 11).
    static void on_quest_list_cancelled();
    static void on_quest_downloaded();
    static void on_quest_download_failed();
    TObject *counter_camera; // 0x2C: set_service_counter_camera
    hunter_guild_check_step_id check_step;
    hunter_guild_online_exit_action_id exit_action;
    TWindowMenu *choice_menu; // 0x38: create_yes_no_window
    TObject *quest_thread;    // 0x3C: TQuestThread::create_in_root
    s32 message_pending;
};

LAYOUT_ASSERT(THunterGuildSeqOnline_Server_size, sizeof(THunterGuildSeqOnline_Server) == 0x44);

// The live counter of each side; set by its ctor, cleared by its dtor.
extern THunterGuildSeqOnline_Server *hunter_guild_seq_online_server_instance;
extern THunterGuildSeqOnline_Client *hunter_guild_seq_online_client_instance;
// The state of the online guild counter's client sequence, or -1 when there is none.
s32 get_online_client_state(void);
extern s32 quest_download_active;
// Per-player slot flags, set by each class's ctor and cleared by its dtor.
extern s32 hunter_guild_online_server_instance_table[4];
extern s32 hunter_guild_online_client_instance_table[4];

inline s32 get_online_server_instance(s32 client_id) {
    return hunter_guild_online_server_instance_table[client_id];
}

inline s32 get_online_client_instance(s32 client_id) {
    return hunter_guild_online_client_instance_table[client_id];
}

inline TShopSequence *THunterGuildSeqOnline_Client::create(TObjPlayer *player) {
    return new THunterGuildSeqOnline_Client(tl_05, player);
}

inline TShopSequence *THunterGuildSeqOnline_Server::create(TObjPlayer *player) {
    return new THunterGuildSeqOnline_Server(tl_05, player);
}

void start_online_quest(TObject *fade);
void end_online_quest(TObject *fade);
void clear_slots();
void clear_slot_flags();
void zero_four_slots();

// --- C functions defined in THunterGuildSeqOnline.cpp ---
void clear_online_client_instance_table(void);
void on_quest_list_state_10(void);
// --- end of C functions

#endif
