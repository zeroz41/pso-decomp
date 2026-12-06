#ifndef PSO_PLAYER_TPLAYERBATTLECTRL4P_H
#define PSO_PLAYER_TPLAYERBATTLECTRL4P_H
#include "pso/system/task/TObject.h"
#include "pso/player/BattleTimedEventState.h"
#include "pso/player/BattleRanking.h"

class TObjPlayer;
class TWindowBase;
struct BattleRules;
class TWindowMessage;
class TWindowMenu;

extern BattleRanking split_screen_battle_rankings[4];

s32 are_split_screen_battle_players_tied(void);
BattleRanking *get_split_screen_battle_rankings(void);

// phase, run by run_task's handler table, and each phase's steps (phase_state,
// run by the handler table of update_<phase>_phase), named after the handlers.
enum TPlayerBattleCtrl4P_phase {
    BATTLE_4P_PHASE_INITIALIZE = 0,
    BATTLE_4P_PHASE_INTRO = 1,
    BATTLE_4P_PHASE_BATTLE = 2,
    BATTLE_4P_PHASE_RESULTS = 3,
    BATTLE_4P_PHASE_RETURN = 4,
    BATTLE_4P_PHASE_RELOAD = 5,
    BATTLE_4P_PHASE_COUNT = 6,
};

enum TPlayerBattleCtrl4P_intro_step {
    BATTLE_4P_OPEN_INTRO_WINDOW = 0,
    BATTLE_4P_SHOW_INTRO_TEXT = 1,
    BATTLE_4P_WAIT_FOR_INTRO_TEXT = 2,
    BATTLE_4P_SHOW_TEAM_MATCHUP = 3,
    BATTLE_4P_WAIT_FOR_TEAM_MATCHUP = 4,
    BATTLE_4P_BEGIN_READY_WAIT = 5,
    BATTLE_4P_UPDATE_READY_WAIT = 6,
    BATTLE_4P_WAIT_FOR_START_COUNTDOWN = 7,
    BATTLE_4P_CLOSE_INTRO_AND_START_BATTLE = 8,
    BATTLE_4P_INTRO_STEP_COUNT = 9,
};

enum TPlayerBattleCtrl4P_battle_step {
    BATTLE_4P_START_BATTLE = 0,
    BATTLE_4P_UPDATE_BATTLE_TIME_AND_RANKINGS = 1,
    BATTLE_4P_BATTLE_STEP_COUNT = 2,
};

enum TPlayerBattleCtrl4P_results_step {
    BATTLE_4P_BEGIN_BATTLE_RESULTS = 0,
    BATTLE_4P_WAIT_AFTER_BATTLE_END = 1,
    BATTLE_4P_WAIT_BEFORE_RECORDING_RESULTS = 2,
    BATTLE_4P_OPEN_RESULT_WINDOWS = 3,
    BATTLE_4P_WAIT_FOR_RESULT_WINDOW_CLOSE = 4,
    BATTLE_4P_UPDATE_REMATCH_MENU = 5,
    BATTLE_4P_CLOSE_REMATCH_MENU = 6,
    BATTLE_4P_WAIT_FOR_REMATCH_MENU_BUTTON = 7,
    BATTLE_4P_RECORD_BATTLE_RESULTS_AFTER_DELAY = 8,
    BATTLE_4P_CLOSE_BATTLE_RESULTS = 9,
    BATTLE_4P_RESULTS_STEP_COUNT = 10,
};

enum TPlayerBattleCtrl4P_return_step {
    BATTLE_4P_RETURN_TO_HUNTERS_GUILD = 0,
    BATTLE_4P_IDLE_RETURN_STEP1 = 1,
    BATTLE_4P_IDLE_RETURN_STEP2 = 2,
    BATTLE_4P_RETURN_STEP_COUNT = 3,
};

enum TPlayerBattleCtrl4P_reload_step {
    BATTLE_4P_BEGIN_BATTLE_RELOAD = 0,
    BATTLE_4P_BEGIN_BATTLE_RELOAD_FADE = 1,
    BATTLE_4P_FINISH_BATTLE_RELOAD = 2,
    BATTLE_4P_IDLE_RELOAD_DONE = 3,
    BATTLE_4P_RELOAD_STEP_COUNT = 4,
};

class TPlayerBattleCtrl4P : public TObject {
private:
    TPlayerBattleCtrl4P(TObject *parent);
    virtual ~TPlayerBattleCtrl4P();
    void set_split_screen_battle_phase(s32 phase);
    void reset_phase();
    void clear_player_windows();
    s32 get_time_limit();
    void request_timed_event();
    void refresh_alive_flags();
    s32 calculate_rankings();
    void record_results();
    s32 calc_battle_score(TObjPlayer *player);
    void hold_player(u16 client_id, s32 hold_input);
    void release_player(u16 client_id, s32 release_input);
    void destroy_dead_spots(TObject *parent);
    void set_phase_state(s32 state);

public:
    void idle_return_step2();
    void idle_return_step1();
    void return_to_hunters_guild();
    void idle_reload_done();
    void finish_battle_reload();
    void begin_battle_reload_fade();
    void begin_battle_reload();
    void close_battle_results();
    void record_battle_results_after_delay();
    void wait_for_rematch_menu_button();
    void close_rematch_menu();
    void update_rematch_menu();
    void wait_for_result_window_close();
    void open_result_windows();
    void wait_before_recording_results();
    void wait_after_battle_end();
    void begin_battle_results();
    void update_battle_time_and_rankings();
    void start_battle();
    void close_intro_and_start_battle();
    void wait_for_start_countdown();
    void update_ready_wait();
    void begin_ready_wait();
    void wait_for_team_matchup();
    void show_team_matchup();
    void wait_for_intro_text();
    void show_intro_text();
    void open_intro_window();
    void update_reload_phase();
    void update_return_phase();
    void update_results_phase();
    void update_battle_phase();
    void update_intro_phase();
    void initialize_battle();
    virtual void run_task();

    BattleRules *rule_data;
    TWindowMessage *intro_window;
    TWindowMenu *menu_window;
    TWindowBase *player_windows[4];
    char intro_text[512];
    s8 timed_event_flags[8];
    s32 frame_timer;
    s32 battle_duration;
    s32 player_refresh_timer;
    s32 ready_timer;
    s64 battle_start_ticks;
    s32 remaining_seconds;
    s32 result_confirm_timer;
    battle_timed_event_state timed_event_state;
    s32 player_active[4];
    s32 player_teams[4];
    s32 battle_ctrl_default; // quest opcodes enable_win_pfx / disable_win_pfx
    u16 player_order[4];
    s32 battle_team_report_count; // only reset here; the online control counts 6x7D reports
    const char **message_table;
    s32 phase;
    s32 phase_state;

public:
    s32 close_windows_on_button();
    void close_player_windows();
    void create_result_windows();
    static s32 is_battle_mode_active();
    static void reset_ctrl_to_default();
    static void init();
    // Plays the result jingle and shows the duel result window for duration frames.
    void notify_lobby(const char *file, s32 duration);
    void reset_score_counters();
    s32 set_state();
    void update_players();
    void start_match();
    s32 is_battle_decided();
    s32 check_all_players_flag();
    void apply_rule_configuration(s32 use_rules);
    void update_all_players();
    void shuffle_order();
    void update();

    static void reset_random_enemies_mode(TObject *fade);
    static void init_instance_with_text(BattleRules *rules, const char *text);

    static const char *class_name;
    static TPlayerBattleCtrl4P *instance;
    // Set by init once the reload fade has reset the scene; finish_battle_reload waits for it.
    static s32 reload_ready;
    static const char *japanese_messages[7];
    static const char *english_messages[7];

public:
    void update_player_alive_flags();
    void update_timed_events(s32 frames);
    void reset_players();
    void start_duel();
    void init_battle();
};

#include <stddef.h>
LAYOUT_ASSERT(BattleCtrlSize, sizeof(TPlayerBattleCtrl4P) == 0x2A0);
LAYOUT_ASSERT(BattleCtrlOffset_rule_data, offsetof(TPlayerBattleCtrl4P, rule_data) == 0x1C);
LAYOUT_ASSERT(BattleCtrlOffset_intro_window, offsetof(TPlayerBattleCtrl4P, intro_window) == 0x20);
LAYOUT_ASSERT(BattleCtrlOffset_player_windows, offsetof(TPlayerBattleCtrl4P, player_windows) == 0x28);
LAYOUT_ASSERT(BattleCtrlOffset_intro_text, offsetof(TPlayerBattleCtrl4P, intro_text) == 0x38);
LAYOUT_ASSERT(BattleCtrlOffset_frame_timer, offsetof(TPlayerBattleCtrl4P, frame_timer) == 0x240);
LAYOUT_ASSERT(BattleCtrlOffset_battle_start_ticks, offsetof(TPlayerBattleCtrl4P, battle_start_ticks) == 0x250);
LAYOUT_ASSERT(BattleCtrlOffset_message_table, offsetof(TPlayerBattleCtrl4P, message_table) == 0x294);
LAYOUT_ASSERT(BattleCtrlOffset_phase, offsetof(TPlayerBattleCtrl4P, phase) == 0x298);
LAYOUT_ASSERT(BattleCtrlOffset_phase_state, offsetof(TPlayerBattleCtrl4P, phase_state) == 0x29C);
#endif
