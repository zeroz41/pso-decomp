#ifndef PSO_BOSS_DARKFALZ_TBOSS4DARKFALZ_H
#define PSO_BOSS_DARKFALZ_TBOSS4DARKFALZ_H

#include "types.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/enemy/EnemyPlacement.h"

class TBoss4Fade;
struct TBoss4Type1;
class TBoss4Type2;
struct game_subcommand;
struct TBoss4Type3;
struct TObjDFUsoTower;
struct BmlResource;

struct TBoss4DarkFalz : public TObjEnemy {
    // The rows of dark_falz_state_table, named after their name strings.
    enum state_id {
        STATE_EDITOR = 0,
        STATE_WAIT_CASKET = 1,
        STATE_DEMO_WARP0 = 2,
        STATE_DEMO_WARP1 = 3,
        STATE_ZAKO = 4,
        STATE_APP_TYPE1 = 5,
        STATE_TYPE1 = 6,
        STATE_APP_TYPE2 = 7,
        STATE_TYPE2 = 8,
        STATE_DIE_TYPE2 = 9,
        STATE_GET_RING = 10,
        STATE_DEMO_WARP2 = 11,
        STATE_DEMO_WARP3 = 12,
        STATE_TYPE3 = 13,
        STATE_DIE_TYPE3 = 14,
        STATE_OL_ENDING = 15,
        STATE_COUNT = 16,
    };

    TBoss4DarkFalz(TObject *parent, EnemyPlacement *set_data);
    virtual ~TBoss4DarkFalz();
    void run_state_leader_update();
    void run_state_update();
    void reset_child_ids();
    s32 alloc_child_ids(s16 *set_index_out, u16 *entity_id_out);
    virtual void run_death_reaction();
    s32 roar_timer;       // frames to the next roar sound, 300..600 (update_roar_sound_timer)
    s32 not_floor_leader; // 0 on the floor leader's client (update_visible_flag)
    s32 state_index;      // dark_falz_state_table entry, -1 before the first change_state
    s32 state_timer;      // per-state countdown: init_timer sets 30, update_timer decrements and tests < 0
    s32 next_child_index; // added to set_index / entity_id by alloc_child_ids
    s32 minions_spawned;
    s32 minions_lost;
    s32 active_player_count; // count_active_players() when the boss was built
    TObjDFUsoTower *intro_tower;
    TBoss4Fade *fade;
    Vec cinematic_position;
    s32 cinematic_angle;
    virtual void render();
    virtual void run_task();
    static void cleanup_global();
    static void load_resources();
    static TObjEnemy *create(EnemyPlacement *set_data);
    static TBoss4Type1 *get_instance();
    static TBoss4Type3 *get_type3_instance();
    static TBoss4Type2 *get_type2_instance();
    static TBoss4Type1 *type1_instance; // the first form while it is alive
    static TBoss4Type2 *type2_instance;
    static TBoss4Type3 *type3_instance;
    int is_floor_leader();

    void set_state();
    void update_fade_countdown();
    void request_action_e();
    void start_phase();
    void enter_demo_warp3();
    void init_state();
    void enter_get_ring();
    void update_timer();
    void request_type2_death();
    void update_parts();
    void update_spawn_type2_countdown();
    void start_demo1();
    void spawn_ancient_trap();
    void request_type2_appearance();
    void spawn_type1();
    void update_intro_demo();
    void start_effect();
    void play_zako_sound();
    void check_timeout();
    void init_timer();
    void start_demo();
    void check_players_near_center();
    static void clear_uro_link_state();
    // cleanup_global's counterpart of init_uro_link; only clears the Zako draw buffers again.
    // Name inferred.
    static void release_uro_link();
    static void init_uro_link();
    static s32 count_active_players();
    static int is_online_or_split_screen();
    void send_code_25_4(s32 arg);
    void send_action_packet(s32 arg);
    void change_state(s32 state);
    void update_visible_flag();
    s32 calc_rate_from_field();
    s32 is_timer_expired();
    void handle_defeat();
    static void spawn_defeat_effects();
    s32 force_action_stub();
    void set_fade(s32 color, f32 alpha);
    void place_players_on_ring();
    void place_players_for_demo();
    void refresh_player_equipment();
    void end_player_camera_pans();
    void hold_all_players_for_service();
    void update_roar_sound_timer();
    static void free_global_instance();
    static int get_instance_count();
    void push_players_out_of_zone(s32 zone);

    void begin_defeat_sequence();
    void update_countdown_shrink();
    s32 get_live_minion_count();
    s32 get_phase();
    void count_minion_spawned();
    void count_minion_lost();
    static s32 is_state_ready();
    static s32 is_active();
    // 1 while dark_falz_controller_instance is set.
    static s32 has_instance();
    // darkfalz_dat_resource, the archive the Dark Falz forms and demos draw from.
    static BmlResource *get_dat_resource();
    void spawn_zako_rings();
    void enter_demo2_phase();
    // State handlers installed in the state table dark_falz_state_table (TBoss4DarkFalz_States.cpp).
    void update_ol_ending();
    void update_type3();
    void update_demo_warp3();
    void update_get_ring();
    void update_leader_get_ring();
    void update_leader_die_type2();
    void update_type2();
    void update_leader_app_type2();
    void update_leader_app_type1();
    void enter_zako();
    void update_demo_warp1();
    void update_demo_warp0();
    void update_leader_editor();
    static const char *name;
};

typedef void (TBoss4DarkFalz::*TBoss4DarkFalzHandler)();

/* One state of the TBoss4DarkFalz state machine (16 records, names EDITOR .. OL ENDING).
 * change_state calls leave on the old state and enter on the new one; run_task calls
 * update_leader while not_floor_leader is 0 (cleared for the floor leader) and update every frame. */
struct TBoss4DarkFalzState {
    const char *name;
    TBoss4DarkFalzHandler enter;
    TBoss4DarkFalzHandler leave;
    TBoss4DarkFalzHandler update_leader;
    TBoss4DarkFalzHandler update;
};

LAYOUT_ASSERT(TBoss4DarkFalzHandler_size, sizeof(TBoss4DarkFalzHandler) == 0xC);
LAYOUT_ASSERT(TBoss4DarkFalzState_size, sizeof(TBoss4DarkFalzState) == 0x34);
LAYOUT_ASSERT(TBoss4DarkFalzState_enter_offset, offsetof(TBoss4DarkFalzState, enter) == 4);
LAYOUT_ASSERT(TBoss4DarkFalzState_leave_offset, offsetof(TBoss4DarkFalzState, leave) == 0x10);
LAYOUT_ASSERT(TBoss4DarkFalzState_leader_offset, offsetof(TBoss4DarkFalzState, update_leader) == 0x1C);
LAYOUT_ASSERT(TBoss4DarkFalzState_update_offset, offsetof(TBoss4DarkFalzState, update) == 0x28);

extern TBoss4DarkFalzState dark_falz_state_table[16];
extern "C" TBoss4DarkFalz *dark_falz_controller_instance;

/* What TBoss4Type1/2/3::create hand their constructors: the Dark Falz that spawns the
 * form, then a copy of its set entry renumbered past its own ids (0x1FE..0x200) with the
 * form's room (1 for the first two forms, 2 for the third). */
struct TBoss4FormSetData {
    TBoss4DarkFalz *owner;
    EnemyPlacement entry;
};

// The placement the constructor was given (child_count 0x200), kept with child_count cleared;
// the spawners copy it and renumber it with alloc_child_ids.
extern EnemyPlacement dark_falz_set_entry;
// Which Dark Falz form the fight is in (2 from the third form on).
extern s32 dark_falz_form_index;
// Handler of subcommand 6x19 (TGameProtocol's table).
void handle_6x19_dark_falz_actions(game_subcommand *subcommand);

LAYOUT_ASSERT(TBoss4DarkFalz_intro_tower_offset, offsetof(TBoss4DarkFalz, intro_tower) == 0x394);
LAYOUT_ASSERT(TBoss4DarkFalz_fade_offset, offsetof(TBoss4DarkFalz, fade) == 0x398);
LAYOUT_ASSERT(TBoss4DarkFalz_state_timer_offset, offsetof(TBoss4DarkFalz, state_timer) == 0x380);
LAYOUT_ASSERT(TBoss4DarkFalz_size, sizeof(TBoss4DarkFalz) == 0x3AC);
LAYOUT_ASSERT(TBoss4DarkFalz_cinematic_position_offset, offsetof(TBoss4DarkFalz, cinematic_position) == 0x39C);
LAYOUT_ASSERT(TBoss4DarkFalz_cinematic_angle_offset, offsetof(TBoss4DarkFalz, cinematic_angle) == 0x3A8);

inline TBoss4Type1 *TBoss4DarkFalz::get_instance() {
    return type1_instance;
}

inline TBoss4Type2 *TBoss4DarkFalz::get_type2_instance() {
    return type2_instance;
}

inline TBoss4Type3 *TBoss4DarkFalz::get_type3_instance() {
    return type3_instance;
}

int is_boss_phase_reached();

// Counts a minion that died or sank.
inline void TBoss4DarkFalz::count_minion_lost() {
    minions_lost += 1;
}

// Counts a spawned minion (get_live_minion_count returns minions_spawned - minions_lost).
inline void TBoss4DarkFalz::count_minion_spawned() {
    minions_spawned += 1;
}

inline int TBoss4DarkFalz::get_instance_count() {
    return dark_falz_form_index;
}

inline s32 TBoss4DarkFalz::get_live_minion_count() {
    return minions_spawned - minions_lost;
}

#endif
