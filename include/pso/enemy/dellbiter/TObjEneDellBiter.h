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

// The states (TObjEneDellBiter::mode), named after their handlers in dispatch_action. START is the constructor's
// state and moves on to HIDDEN at once.
enum TObjEneDellBiter_state {
    DELBITER_STATE_START = 0,
    DELBITER_STATE_HIDDEN = 1,
    DELBITER_STATE_EMERGE_WALK = 2,
    DELBITER_STATE_EMERGE_RUN = 3,
    DELBITER_STATE_WAIT = 4,
    DELBITER_STATE_WALK = 5,
    DELBITER_STATE_RUSH = 6,
    DELBITER_STATE_ATTACK = 7,
    DELBITER_STATE_HOWL = 8,
    DELBITER_STATE_LASER = 9,
    DELBITER_STATE_DAMAGE = 10,
    DELBITER_STATE_DEATH = 11,
    DELBITER_STATE_CHANGE = 12,
};

struct TObjEneDellBiter : public TObjEneDD_ST {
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
