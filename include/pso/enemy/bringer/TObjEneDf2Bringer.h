#ifndef PSO_ENEMY_BRINGER_TOBJENEDF2BRINGER_H
#define PSO_ENEMY_BRINGER_TOBJENEDF2BRINGER_H

#include "types.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/render/RenderFadeState.h"
#include "pso/render/MaterialShadeFade.h"

class AreaAttackHistory;
struct BmlResource;
class TAttackCollider;
class TObjEneDf2Bringer_Eff_TpAbsorb1;
class TAttackTraceStrip;
class TParticleCtrl;

// The Bringer's tuning row (dispatch_shared_handler_a(13)).
struct BringerParameters {
    f32 rush_speed;    // the charge's speed, decaying from here once it stops
    f32 walk_speed;    // the approach
    f32 action4_speed; // play speeds load_resources gives actions 4 and 5
    f32 action5_speed;
    f32 pad_10;
    f32 slash_recover_frames; // frames update_slash_state waits after the slash
    f32 pad_18;
    s32 stagger_frames;  // a charge that hits something staggers this long
    s32 rush_power;      // the charge's direct-attack power
    s32 shot_speed;      // the shot's speed, raised with the TP drained
    s32 attack_distance; // closer than this it slashes instead of walking
    s32 rush_distance;   // farther than this it charges
};

// The mode numbers, named after their handlers in dispatch_action.
enum TObjEneDf2Bringer_state {
    BRINGER_STATE_INIT = 0,
    BRINGER_STATE_HIDDEN = 1,
    BRINGER_STATE_EMERGE = 2,
    BRINGER_STATE_FADE_OUT = 3,
    BRINGER_STATE_WALK = 4,
    BRINGER_STATE_RUSH = 5,
    BRINGER_STATE_SLASH = 6,
    BRINGER_STATE_STAGGER = 7,
    BRINGER_STATE_SHOT = 8,
    BRINGER_STATE_DAMAGE = 9,
    BRINGER_STATE_DEATH = 10,
};

// The steps (step) of the handlers that run in several steps.
enum TObjEneDf2Bringer_rush_step {
    BRINGER_RUSH_STEP_WIND_UP = 0, // the starting motion to its end, turning to the target
    BRINGER_RUSH_STEP_RUSH = 1,    // runs until it hits something or passes the target
    BRINGER_RUSH_STEP_BRAKE = 2,   // slows down; the stop motion after 10 frames
    BRINGER_RUSH_STEP_DONE = 3,    // on to the next stage or the stagger state
};

enum TObjEneDf2Bringer_shot_step {
    BRINGER_SHOT_STEP_DRAIN = 0, // the ring at frame 8, drains the visible players' TP at frame 12
    BRINGER_SHOT_STEP_TURN = 1,  // to the farthest visible player
    BRINGER_SHOT_STEP_SHOOT = 2, // the shot at frame 14; in v2 up to three shots
    BRINGER_SHOT_STEP_REST = 3,  // 60 frames
    BRINGER_SHOT_STEP_DONE = 4,  // back to the walk state
};

enum TObjEneDf2Bringer_fade_out_step {
    BRINGER_FADE_OUT_STEP_WAIT_FOR_TARGET = 0, // 60 frames with no target in reach
    BRINGER_FADE_OUT_STEP_FADE_OUT = 1,        // until the body has faded away
    BRINGER_FADE_OUT_STEP_TARGET_FOUND = 2,    // a target came into reach: back to the walk state
    BRINGER_FADE_OUT_STEP_FADED_OUT = 3,       // on to the hidden state
};

enum TObjEneDf2Bringer_walk_step {
    BRINGER_WALK_STEP_WALK = 0,     // toward the target
    BRINGER_WALK_STEP_IN_REACH = 1, // within attack_distance and facing the target: on to the slash state
};

// The emerge and slash handlers keep their step in counter (step counts frames there).
enum TObjEneDf2Bringer_emerge_step {
    BRINGER_EMERGE_STEP_WALK = 0, // walks in for 20 frames while it fades in
    BRINGER_EMERGE_STEP_STOP = 1, // the stop motion to its end
    BRINGER_EMERGE_STEP_DONE = 2, // on to the walk state
};

enum TObjEneDf2Bringer_slash_step {
    BRINGER_SLASH_STEP_SLASH = 0,   // the slash motion to its end
    BRINGER_SLASH_STEP_RECOVER = 1, // slash_recover_frames
    BRINGER_SLASH_STEP_DONE = 2,    // on to the next stage or the walk state
};

struct TObjEneDf2Bringer : public TObjEneDD_ST {
    TObjEneDf2Bringer(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneDf2Bringer();
    virtual s32 acquire_target(f32);
    virtual void update_body_colliders();
    virtual void run_demo_task();
    virtual void render_demo();
    virtual void dispatch_action(u32 state, s32 reason);
    void set_effect_pos_above_self();
    void retarget_attacker();
    void apply_parameters();
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    void refresh_target();
    void render();
    void run_task();
    void update_emerge_state(s32 reason);
    void handle_state(s32 reason);
    s32 check_stage_advance();
    void update_death_state(s32 reason);
    void update_damage_state(s32 reason);
    void update_shot_state(s32 reason);
    void update_stagger_state(s32 reason);
    void update_slash_state(s32 reason);
    void update_rush_state(s32 reason);
    void update_walk_state(s32 reason);
    void update_fade_out_state(s32 reason);
    void update_hidden_state(s32 reason);
    void play_move_sound();
    s32 attack_visible_players();
    s32 target_farthest_visible_player();
    s32 update_held_target();
    s32 check_rush_hits();
    void update_attack_child();
    void init_enemy();
    static void set_entry_value_clamped(s32 index, f32 speed);
    static void free_resources();
    static void *create(EnemyPlacement *set_data);
    static void load_resources();
    static BmlResource *resource_bundle;
    void spawn_offset_particle();
    void spawn_particle_if_in_band();
    void update_if_in_band();
    s32 status_flags; // bit 0 hidden (init_enemy), 1 body fade, 2 no flinch, 3 hit since the emerge
    MaterialShadeFade body_fade;
    RenderFadeState renderFadeStates[4];
    Vec node_points[4];        // filled by bringer_render_node_callback: sparks [0]/[1], shot [2], TP drain [3]
    s32 twist_angle;           // turns toward the target within +-45 degrees; render rotates a node by it
    s32 stagger_timer;         // stagger_frames after a charge hit, counted down
    s32 face_texture;          // texture copied into slot 1: 1, 5 or 6 by hit_count
    s32 combo_count;           // slashes in a row
    s32 rush_count;            // charges since the last slash; the walk charges only below 2
    s32 hit_count;             // hits taken; 5 starts the shot (check_stage_advance)
    TAttackCollider *collider; // built over the Bringer's collision bodies
    AreaAttackHistory *attack_history;
    TObjEneDf2Bringer_Eff_TpAbsorb1 *shot_launcher;
    TAttackTraceStrip *attack_trail;
    s32 texture_scroll;
    s32 step;
    s32 counter;
    s32 drained_tp; // attack_visible_players
    s32 target_angle;
    f32 speed; // the charge speed, from rush_speed decaying by 0.95
    f32 pad_4C0;
    TParticleCtrl *emitter;
};

LAYOUT_ASSERT(TObjEneDf2Bringer_size, sizeof(TObjEneDf2Bringer) == 0x4C8);
#endif
