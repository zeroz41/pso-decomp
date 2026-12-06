#ifndef PSO_ENEMY_DELLBITER_TOBJENEDELLBITER_H
#define PSO_ENEMY_DELLBITER_TOBJENEDELLBITER_H

#include "types.h"

struct NJS_OBJECT;
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/render/MaterialShadeFade.h"
#include "pso/render/RenderFadeState.h"

class TNowLoading;
class TParticleCtrl;
class AreaAttackHistory;
class TAttackCollider;
class TAttackTraceStrip;

struct DelbiterMovementParameters {
    f32 rush_speed;
    f32 walk_speed;
    f32 animation_speed_4;
    f32 animation_speed_5;
    f32 rush_distance;
    f32 rush_start_distance;
    s32 state_duration;
    s32 powered_attack_power;
    s32 attack_power;
    s32 tp_attack_power;
    s32 attack_distance;
    s32 effect_duration;
};

// The mode numbers, named after their handlers in dispatch_action.
enum TObjEneDellBiter_state {
    DELL_BITER_STATE_INIT = 0,
    DELL_BITER_STATE_HIDDEN = 1,
    DELL_BITER_STATE_EMERGE_WALK = 2,
    DELL_BITER_STATE_EMERGE_RUN = 3,
    DELL_BITER_STATE_WAIT = 4,
    DELL_BITER_STATE_WALK = 5,
    DELL_BITER_STATE_RUSH = 6,
    DELL_BITER_STATE_ATTACK = 7,
    DELL_BITER_STATE_HOWL = 8,
    DELL_BITER_STATE_LASER = 9,
    DELL_BITER_STATE_DAMAGE = 10,
    DELL_BITER_STATE_DEATH = 11,
    DELL_BITER_STATE_CHANGE = 12,
};

// The rush, laser, wait, walk, howl, change and death handlers keep their step in state_timer (step counts frames
// there).
enum TObjEneDellBiter_rush_step {
    DELL_BITER_RUSH_STEP_WIND_UP = 0, // the starting motion to its end, turning to the target
    DELL_BITER_RUSH_STEP_RUSH = 1,    // runs until it hits something or has gone rush_distance
    DELL_BITER_RUSH_STEP_BRAKE = 2,   // slows down; the stop motion after 10 frames
    DELL_BITER_RUSH_STEP_DONE = 3,    // on to the howl, the laser or the walk state
};

enum TObjEneDellBiter_laser_step {
    DELL_BITER_LASER_STEP_PICK_TARGET = 0, // the farthest visible player
    DELL_BITER_LASER_STEP_TURN = 1,        // to the target
    DELL_BITER_LASER_STEP_SHOOT = 2,       // the TP absorb shot at frame 14; in v2 up to three shots
    DELL_BITER_LASER_STEP_DONE = 4,        // back to the walk state
};

enum TObjEneDellBiter_wait_step {
    DELL_BITER_WAIT_STEP_WAIT_FOR_TARGET = 0, // 60 frames with no target in reach
    DELL_BITER_WAIT_STEP_FADE_OUT = 1,        // until the body has faded away
    DELL_BITER_WAIT_STEP_TARGET_FOUND = 2,    // a target came into reach: back to the walk state
    DELL_BITER_WAIT_STEP_FADED_OUT = 3,       // on to the hidden state
};

enum TObjEneDellBiter_walk_step {
    DELL_BITER_WALK_STEP_WALK = 0,     // toward the target
    DELL_BITER_WALK_STEP_IN_REACH = 1, // within attack_distance and facing the target: on to the attack state
};

enum TObjEneDellBiter_howl_step {
    DELL_BITER_HOWL_STEP_HOWL = 0, // the howl motion to its end; confuses nearby players at frame 11
    DELL_BITER_HOWL_STEP_DONE = 1, // back to the walk state
};

enum TObjEneDellBiter_change_step {
    DELL_BITER_CHANGE_STEP_CHANGE = 0, // the motion to its end, then flag 0x10 for effect_duration
    DELL_BITER_CHANGE_STEP_DONE = 1,   // back to the walk state
};

enum TObjEneDellBiter_death_step {
    DELL_BITER_DEATH_STEP_COLLAPSE = 0, // the death motion to its end
    DELL_BITER_DEATH_STEP_FADE_OUT = 1, // until the body has faded away
    DELL_BITER_DEATH_STEP_DONE = 2,     // destroyed
};

// The steps (step) of the emerge and attack handlers.
enum TObjEneDellBiter_emerge_walk_step {
    DELL_BITER_EMERGE_WALK_STEP_WALK = 0, // walks in for 20 frames while it fades in
    DELL_BITER_EMERGE_WALK_STEP_STOP = 1, // the stop motion to its end
    DELL_BITER_EMERGE_WALK_STEP_DONE = 2, // on to the walk state
};

enum TObjEneDellBiter_emerge_run_step {
    DELL_BITER_EMERGE_RUN_STEP_RUN = 0,   // runs in for state_timer frames while it fades in
    DELL_BITER_EMERGE_RUN_STEP_BRAKE = 1, // slows down; the stop motion after 10 frames
    DELL_BITER_EMERGE_RUN_STEP_DONE = 2,  // on to the walk state
};

enum TObjEneDellBiter_attack_step {
    DELL_BITER_ATTACK_STEP_BITE = 0,    // the attack motion to its end
    DELL_BITER_ATTACK_STEP_RECOVER = 1, // state_duration frames
    DELL_BITER_ATTACK_STEP_DONE = 2,    // on to the laser or the walk state
};

struct TObjEneDellBiter : public TObjEneDD_ST {
    TObjEneDellBiter(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneDellBiter();
    static void *create(EnemyPlacement *set_data);
    void retarget_attacker();
    s32 render_model_if_visible();
    virtual void update_body_colliders();
    virtual s32 acquire_target(f32);
    virtual void run_demo_task();
    virtual void dispatch_action(u32, s32);
    virtual void render_demo();
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    void refresh_target();
    void render();
    void run_task();
    u32 flags;
    u32 ground_flags; // collision flags of the ground below it; with 0x4000 it draws a reflection instead of a shadow
    Vec reflection_position;
    MaterialShadeFade fade;
    RenderFadeState camera_fades[4];
    Vec part_positions[3];
    s32 part_rotation_x;
    s32 combo_count;
    s32 rush_count;
    s32 effect_timer;
    TAttackCollider *attack_bodies[2];
    TObjCollidable *rush_body;
    AreaAttackHistory *attack_history;
    TAttackTraceStrip *saver;
    f32 howl_chance;
    f32 confuse_chance;
    f32 confuse_distance;
    f32 laser_chance;
    f32 change_chance;
    s32 run_type;
    TParticleCtrl *effect;
    TParticleCtrl *status_effects[2];
    s32 state_timer;
    s32 step;
    s32 drained_tp;
    s32 target_angle;
    f32 current_speed;
    f32 rush_traveled;
    s32 try_howl();
    s32 try_laser();
    void state_death(s32 reason);
    void update_attack_state(s32 reason);
    void update_emerge_walk_state(s32 reason);
    void update_hidden_state(s32 reason);
    void update_damage_state(s32 reason);
    void update_laser_state(s32 reason);
    void update_change_state(s32 reason);
    void update_howl_state(s32 reason);
    void update_rush_state(s32 reason);
    void update_walk_state(s32 reason);
    void update_wait_state(s32 reason);
    void update_emerge_run_state(s32 reason);
    s32 check_rush_collisions();
    void update_contact_attacks();
    s32 select_farthest_visible_player();
    s32 validate_or_update_target();
    void update_front_particle();
    void play_step_effect();
    void walk_state_stub();
    void confuse_nearby_players();
    static void step_demo_script(NJS_OBJECT *);
    void update_state(s32 reason);
    s32 check_low_hp_transition();
    s32 spawn_ground_splash(const Vec *origin);
    void spawn_front_particle();
    void update_attack_effect();
    void init_target_offsets();
    void update_particle_emitters();
    void set_effect_pos_above_self();
    void init_params();
    static void set_min_clamped_entry_value(s32 index, f32 speed);
    static void destroy_static_instance();
    static void load_resources();
    static EnemyMoveParams param_table;
};

LAYOUT_ASSERT(TObjEneDellBiter_size, sizeof(TObjEneDellBiter) == 0x4E4);

#endif
