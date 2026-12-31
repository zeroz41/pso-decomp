#ifndef PSO_PLAYER_TPLAYERBATTLECTRL_H
#define PSO_PLAYER_TPLAYERBATTLECTRL_H

#include "pso/system/task/TObject.h"
#include "pso/player/BattleTimedEventState.h"
#include "types.h"
#include "pso/player/BattleRanking.h"

struct TWindowMessage;
struct BattleRules;
struct game_subcommand;
struct TWindowMenu;
struct TWindowDuelResult;

// Window size {width, height} passed to TWindowMessage::create.
struct BattleIntroWindowSize {
    f32 x, y;
};

// Score or player count of the two teams.
struct BattleTeamTotals {
    s32 team[2];
};

// The entries of the "Do you want to fight the same rules?" menu both battle controllers show after a match.
enum battle_rematch_choice {
    BATTLE_REMATCH_YES = 1,
    BATTLE_REMATCH_NO = 2,
    BATTLE_REMATCH_EXIT = 3, // "Lobby" online, "Exit" in split screen
};

// G_SetBattleModeData_6x7D::what, as handle_6x7D_set_battle_mode_data reads it (2 only sets a flag and has no sender).
enum battle_mode_data_kind {
    BATTLE_MODE_DATA_STATE = 0,        // switch the controller to the packet's state (send_battle_mode_params)
    BATTLE_MODE_DATA_SCORE = 3,        // a player's score and alive flag (send_battle_mode_state)
    BATTLE_MODE_DATA_PLAYER_READY = 4, // send_player_ready
    BATTLE_MODE_DATA_TIMED_EVENT = 5,  // request_timed_event on every client
    BATTLE_MODE_DATA_REMATCH = 6,      // the rematch: reload the floor and respawn in the shuffled order in params
};

class TPlayerBattleCtrl : public TObject {
public:
    // state_20 is the step inside the current state: run_task runs the old state's handler once with LEAVE before it
    // enters a new state at step 0. Each handler has its own steps.
    enum step_id {
        STEP_LEAVE = -1,
        STEP_ENTER = 0,
    };

    // The steps of update_battle_intro.
    enum intro_step_id {
        INTRO_OPEN_WINDOW = 0,
        INTRO_SHOW_TEXT = 1,
        INTRO_WAIT_FOR_TEXT = 2,
        INTRO_SHOW_TEAM_MATCHUP = 3,
        INTRO_WAIT_FOR_TEAM_MATCHUP = 4,
        INTRO_BEGIN_PLAYERS_SHOWN_WAIT = 5,
        INTRO_WAIT_FOR_PLAYERS_SHOWN = 6,
        INTRO_WAIT_FOR_PLAYERS_READY = 7,
        INTRO_WAIT_FOR_START_COUNTDOWN = 8,
    };

    // The steps of update_timed_wait.
    enum timed_wait_step_id {
        TIMED_WAIT_START_DUEL = 0,
        TIMED_WAIT_UPDATE = 1,
    };

    // The steps of update_duel_result.
    enum duel_result_step_id {
        RESULT_BEGIN = 0,
        RESULT_WAIT_BEFORE_SENDING_SCORE = 1,
        RESULT_WAIT_AFTER_SENDING_SCORE = 2,
        RESULT_WAIT_FOR_SCORE_REPORTS = 3,
        RESULT_OPEN_RESULT_WINDOW = 4,
        RESULT_WAIT_FOR_RESULT_WINDOW_CLOSE = 5,
        RESULT_UPDATE_REMATCH_MENU = 6,
        RESULT_CLOSE_REMATCH_MENU = 7,
        RESULT_WAIT_FOR_REMATCH_MENU_BUTTON = 8,
        RESULT_DONE = 9,
    };

    // The steps of show_lobby_transport_notice.
    enum transport_notice_step_id {
        TRANSPORT_NOTICE_SHOW = 0,
        TRANSPORT_NOTICE_WAIT_FOR_START = 1,
    };

    // The states update_state runs (state_1c), named after their handlers. run_task
    // enters state_24 when it differs; send_battle_mode_params sends one to the
    // other players.
    enum state_id {
        STATE_INITIALIZE = 0,
        STATE_INTRO = 1,
        STATE_TIMED_WAIT = 2,
        STATE_DUEL_RESULT = 3,
        STATE_END_CLEANUP = 4,
        STATE_LOBBY_TRANSPORT_NOTICE = 5,
        STATE_REMATCH_SEQUENCE = 6,
    };

    // The steps of update_battle_rematch_sequence.
    enum rematch_step_id {
        REMATCH_STEP_HOLD_PLAYER = 0,
        REMATCH_STEP_WAIT_BEFORE_FADE = 1,
        REMATCH_STEP_WAIT_FOR_FADE = 2,
        REMATCH_STEP_DONE = 3,
    };

    TPlayerBattleCtrl(TObject *parent);
    virtual ~TPlayerBattleCtrl();
    void init_battle_round();
    void apply_game_settings(s32 use_config);
    void update_state();
    // States run by update_state.
    void update_battle_intro();
    void update_timed_wait();
    void end_battle_mode_cleanup();
    void start_duel_battle();
    void update_battle_sync(s32 t);
    s32 check_score_reports(s32 timer);
    void send_battle_mode_state();
    void request_timed_event();
    void reset_score_counters();
    void initialize_battle();
    void send_player_ready();
    // Tells the player they are being sent back to the visual lobby and waits for START.
    void show_lobby_transport_notice();
    void show_score_results();
    void init();
    s32 are_all_players_shown();
    s32 check_battle_end();
    s32 check_all_players_ready();
    s32 check_team_balance(s32 check_rule);
    s32 calc_player_rankings();
    void record_results();
    void send_6x7D_battle_rematch();
    void update_duel_result();
    virtual void run_task();
    void update_battle_rematch_sequence();
    s32 state_1c;
    s32 state_20;
    s32 state_24;
    s32 pad_28;
    s32 timer;
    s64 start_time;
    s32 time_left;
    s32 time_limit;
    const char **text; // player_battle_ctrl_text_japanese or _english
    s32 timeout;
    s32 end_wait;
    TWindowMessage *window_4c;
    TWindowMenu *window_50;
    TWindowDuelResult *window_54;
    s32 aborted_after_result; // a team emptied while the duel result was up, not mid-fight
    s32 pad_5c;
    s32 state_send_wait;
    s32 battle_ctrl_default; // battle_ctrl_default_value when the duel starts
    char intro_text[512];    // the quest's ba_start text, shown by the intro window
    s8 timed_event_flags[8]; // one per battle_event_second_table entry still to send
    battle_timed_event_state timed_event_state;
    s32 pad_274;

public:
    s32 calc_local_battle_score();
    void send_battle_timed_event();
};

#include <stddef.h>
LAYOUT_ASSERT(TPlayerBattleCtrl_state_1c_offset, offsetof(TPlayerBattleCtrl, state_1c) == 0x1c);
LAYOUT_ASSERT(TPlayerBattleCtrl_state_20_offset, offsetof(TPlayerBattleCtrl, state_20) == 0x20);
LAYOUT_ASSERT(TPlayerBattleCtrl_state_24_offset, offsetof(TPlayerBattleCtrl, state_24) == 0x24);
LAYOUT_ASSERT(TPlayerBattleCtrl_window_4c_offset, offsetof(TPlayerBattleCtrl, window_4c) == 0x4c);
LAYOUT_ASSERT(TPlayerBattleCtrl_window_50_offset, offsetof(TPlayerBattleCtrl, window_50) == 0x50);
LAYOUT_ASSERT(TPlayerBattleCtrl_window_54_offset, offsetof(TPlayerBattleCtrl, window_54) == 0x54);
LAYOUT_ASSERT(TPlayerBattleCtrl_intro_text_offset, offsetof(TPlayerBattleCtrl, intro_text) == 0x68);
LAYOUT_ASSERT(TPlayerBattleCtrl_timed_event_state_offset, offsetof(TPlayerBattleCtrl, timed_event_state) == 0x270);
LAYOUT_ASSERT(TPlayerBattleCtrl_size, sizeof(TPlayerBattleCtrl) == 0x278);

s32 is_battle_mode_running(void);
s32 get_ranked_battle_ctrl_value(void);
s32 is_duel_ranking_empty(void);
// Fade-in callback: sends the controller back to its first state for the next round.
void restart_battle_after_fade(void);
void free_char_slots(void);
s32 get_battle_time_limit_frames(void);
void clear_battle_player_ready_flags(void);
void handle_6x7E(game_subcommand *subcommand);
void handle_6x7D_set_battle_mode_data(game_subcommand *subcommand);
void handle_6x7F_battle_scores(game_subcommand *subcommand);
// Battle-mode setup run outside any battle controller.
void init_char_slots(void);
void init_battle_ctrl(BattleRules *config, const char *src);
void init_and_set_flag(void);
void finish_chr_select_scene_init(void);
void send_battle_mode_params(s8 command, s32 value, s32 extra);
void apply_battle_rules_to_players(void);
s32 get_battle_ctrl_default(void);

// Final places and scores of the current network battle.
extern BattleRanking duel_result_table[4];

// Plays the result jingle and lowers the music volume by 50 for duration frames.
void play_duel_result_stream(const char *file, s32 duration);

extern s32 battle_ctrl_default_value;

// The 12 saved character slots (init_char_slots); a battle copies each player into its slot and recreates
// the players from them.
extern struct PlayerCharDataEntry *lobby_char_slot_array;

// Battle event times in seconds; start_duel_battle arms one pending event per non-zero entry.
extern s16 battle_event_second_table[8];

// Battle score weights the quest opcodes ba_*_score set; the rule setup hands them to each player's
// score counters.
extern f32 battle_player_give_damage_score;
extern f32 battle_player_take_damage_score;
extern f32 battle_player_kill_score;
extern f32 battle_player_death_score;
extern f32 battle_enemy_give_damage_score;
extern f32 battle_enemy_kill_score;
extern f32 battle_enemy_death_score;
extern f32 battle_enemy_take_damage_score;
extern f32 battle_meseta_score;

struct UpdateBattleIntroName {
    char s[16];
};

void release_battle_player_hold(int client, s32 local);

void impose_battle_player_hold(int client, s32 local);

struct G_SetBattleModeData_6x7D;

void build_6x7D_set_battle_mode_data(G_SetBattleModeData_6x7D *cmd);

#endif
