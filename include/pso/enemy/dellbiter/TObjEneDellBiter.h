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

struct TObjEneDellBiter : public TObjEneDD_ST {
    // The mode numbers, named after their handlers in dispatch_action. STATE_INIT is the constructor's state and
    // moves on to STATE_HIDDEN at once.
    enum state_id {
        STATE_INIT = 0,
        STATE_HIDDEN = 1,
        STATE_EMERGE_WALK = 2,
        STATE_EMERGE_RUN = 3,
        STATE_WAIT = 4,
        STATE_WALK = 5,
        STATE_RUSH = 6,
        STATE_ATTACK = 7,
        STATE_HOWL = 8,
        STATE_LASER = 9,
        STATE_DAMAGE = 10,
        STATE_DEATH = 11,
        STATE_CHANGE = 12,
    };

    // The rush, laser, wait, walk, howl, change and death handlers keep their step in state_timer (step counts frames
    // there).
    enum rush_step_id {
        RUSH_STEP_WIND_UP = 0, // the starting motion to its end, turning to the target
        RUSH_STEP_RUSH = 1,    // runs until it hits something or has gone rush_distance
        RUSH_STEP_BRAKE = 2,   // slows down; the stop motion after 10 frames
        RUSH_STEP_DONE = 3,    // on to the howl, the laser or the walk state
    };

    enum laser_step_id {
        LASER_STEP_PICK_TARGET = 0, // the farthest visible player
        LASER_STEP_TURN = 1,        // to the target
        LASER_STEP_SHOOT = 2,       // the TP absorb shot at frame 14; in v2 up to three shots
        LASER_STEP_DONE = 4,        // back to the walk state
    };

    enum wait_step_id {
        WAIT_STEP_WAIT_FOR_TARGET = 0, // 60 frames with no target in reach
        WAIT_STEP_FADE_OUT = 1,        // until the body has faded away
        WAIT_STEP_TARGET_FOUND = 2,    // a target came into reach: back to the walk state
        WAIT_STEP_FADED_OUT = 3,       // on to the hidden state
    };

    enum walk_step_id {
        WALK_STEP_WALK = 0,     // toward the target
        WALK_STEP_IN_REACH = 1, // within attack_distance and facing the target: on to the attack state
    };

    enum howl_step_id {
        HOWL_STEP_HOWL = 0, // the howl motion to its end; confuses nearby players at frame 11
        HOWL_STEP_DONE = 1, // back to the walk state
    };

    enum change_step_id {
        CHANGE_STEP_CHANGE = 0, // the motion to its end, then flag 0x10 for effect_duration
        CHANGE_STEP_DONE = 1,   // back to the walk state
    };

    enum death_step_id {
        DEATH_STEP_COLLAPSE = 0, // the death motion to its end
        DEATH_STEP_FADE_OUT = 1, // until the body has faded away
        DEATH_STEP_DONE = 2,     // destroyed
    };

    // The steps (step) of the emerge and attack handlers.
    enum emerge_walk_step_id {
        EMERGE_WALK_STEP_WALK = 0, // walks in for 20 frames while it fades in
        EMERGE_WALK_STEP_STOP = 1, // the stop motion to its end
        EMERGE_WALK_STEP_DONE = 2, // on to the walk state
    };

    enum emerge_run_step_id {
        EMERGE_RUN_STEP_RUN = 0,   // runs in for state_timer frames while it fades in
        EMERGE_RUN_STEP_BRAKE = 1, // slows down; the stop motion after 10 frames
        EMERGE_RUN_STEP_DONE = 2,  // on to the walk state
    };

    enum attack_step_id {
        ATTACK_STEP_BITE = 0,    // the attack motion to its end
        ATTACK_STEP_RECOVER = 1, // state_duration frames
        ATTACK_STEP_DONE = 2,    // on to the laser or the walk state
    };

    TObjEneDellBiter(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneDellBiter();
    static TObjEnemy *create(EnemyPlacement *set_data);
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
    void update_death_state(s32 reason);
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
    void update_init_state(s32 reason);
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
