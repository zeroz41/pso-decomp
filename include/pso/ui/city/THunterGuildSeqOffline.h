#ifndef PSO_UI_CITY_THUNTERGUILDSEQOFFLINE_H
#define PSO_UI_CITY_THUNTERGUILDSEQOFFLINE_H

#include "types.h"
#include "pso/ui/city/TShopSequence.h"
#include "pso/system/task/TMainTask.h"

class TObjPlayer;
class TQuestThread;
struct TWindowMenu;

// THunterGuildSeqOffline::state, named after what update_state runs for each one.
enum hunter_guild_offline_state_id {
    HUNTER_GUILD_OFFLINE_RESTORE_PLAYER_STATE = 0,
    HUNTER_GUILD_OFFLINE_OPEN_GREETING = 1,
    HUNTER_GUILD_OFFLINE_RESOLVE_ACTIVE_QUEST_RESULT = 2,
    HUNTER_GUILD_OFFLINE_OPEN_CANCEL_CHOICE = 3, // "Do you want to cancel this job?"
    HUNTER_GUILD_OFFLINE_OPEN_QUEST_LIST = 4,
    HUNTER_GUILD_OFFLINE_CLOSE = 5,
    HUNTER_GUILD_OFFLINE_CANCEL_CHOICE = 6,
    HUNTER_GUILD_OFFLINE_QUEST_SUCCESS_ACK = 7,    // after the reward message and the success callback
    HUNTER_GUILD_OFFLINE_QUEST_FAILURE_ACK = 8,    // after the failure message and callback
    HUNTER_GUILD_OFFLINE_QUEST_LIST_ERROR_ACK = 9, // the download quest list's on_error; goes back to the list
    HUNTER_GUILD_OFFLINE_QUEST_LIST_OPEN = 10,     // a no-op: the quest list's callbacks set the next state
};

// THunterGuildSeqOffline::exit_action: just close, or leave through a fade-out whose callback
// sets quest_source (none, offline file, memory card download or offline file refresh).
enum hunter_guild_offline_exit_action_id {
    HUNTER_GUILD_OFFLINE_EXIT_CLOSE = 0,
    HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_NONE = 1,
    HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_OFFLINE_FILE = 2,
    HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_MEMCARD_DOWNLOAD = 3,
    HUNTER_GUILD_OFFLINE_EXIT_QUEST_SOURCE_OFFLINE_FILE_REFRESH = 4,
};

struct THunterGuildSeqOffline : public TShopSequence {
    static THunterGuildSeqOffline *active_instance;
    static s32 instance_table[4];
    THunterGuildSeqOffline(TObject *parent, TObjPlayer *player);
    virtual ~THunterGuildSeqOffline();
    virtual void close_window();
    virtual void restore_player_state();
    void update_state();
    void handle_quest_success_ack();
    void open_cancel_choice();
    void resolve_active_quest_result();
    void open_greeting();
    static void clear_instance_table();
    static void notify_quest_thread();
    static void reset_quest_result_callbacks();
    static void unload_quest_result_callbacks();
    static THunterGuildSeqOffline *create(TObjPlayer *player);
    static void on_challenge_quest_list_cancelled(TShopWindowBase *sequence);
    static void on_challenge_quest_accepted(TShopWindowBase *sequence);
    void handle_quest_list_error_ack();
    static void on_download_list_finished();
    static void on_download_list_error();
    static void on_download_list_closed();
    static void create_quest_list_vm(TShopWindowBase *sequence);
    static void on_quest_list_cancelled(TShopWindowBase *sequence);
    static void start_offline_file_refresh_quest(TObject *fade);
    static void start_offline_file_quest(TObject *fade);
    static void end_offline_quest(TObject *fade);
    static void on_quest_accepted(TShopWindowBase *sequence);
    void handle_cancel_choice();
    void open_quest_list();
    void handle_quest_failure_ack();
    TWindowMenu *choice_menu;   // 0x2C: create_yes_no_window
    TObject *counter_camera;    // 0x30: set_service_counter_camera
    TQuestThread *quest_thread; // 0x34: TQuestThread::create_in_root
    hunter_guild_offline_exit_action_id exit_action;
};

LAYOUT_ASSERT(THunterGuildSeqOffline_size, sizeof(THunterGuildSeqOffline) == 0x3C);

// Slots of quest_result_callbacks: the quest thread ids started per quest result; -1 when unset.
enum quest_result_callback_id {
    QUEST_RESULT_CALLBACK_FAILURE = 0,
    QUEST_RESULT_CALLBACK_SUCCESS = 1,
    QUEST_RESULT_CALLBACK_CANCEL = 2,
    QUEST_RESULT_CALLBACK_EXIT = 3,
    QUEST_RESULT_CALLBACK_COUNT = 4,
};

extern "C" s32 quest_result_callbacks[QUEST_RESULT_CALLBACK_COUNT];

s32 get_online_client_state(void);
void clear_offline_instance_table(void);

void set_quest_failure_callback(s32 quest_failure_callback);
void set_quest_cancel_callback(s32 quest_cancel_callback);
void set_quest_exit_callback(s32 quest_exit_callback);
void set_quest_success_callback(s32 quest_success_callback);

// Nonzero while a THunterGuildSeqOnline (client or server side) or a THunterGuildSeqOffline runs for the client.
inline s32 get_offline_instance(s32 client_id) {
    return THunterGuildSeqOffline::instance_table[client_id];
}

inline THunterGuildSeqOffline *THunterGuildSeqOffline::create(TObjPlayer *player) {
    return new THunterGuildSeqOffline(tl_05, player);
}

s32 is_near_designated_player(void);

#endif
