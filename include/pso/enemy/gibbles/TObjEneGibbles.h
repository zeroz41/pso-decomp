#ifndef PSO_ENEMY_GIBBLES_TOBJENEGIBBLES_H
#define PSO_ENEMY_GIBBLES_TOBJENEGIBBLES_H
#include "types.h"

struct NJS_OBJECT;
struct TObjPlayer;
#include <stddef.h>
#include "pso/enemy/TObjEnemy.h"
#include "pso/render/RenderFadeState.h"
#include "pso/enemy/TObjEnemyColorFade.h"

// gibbles_ai_parameters, dispatch_shared_handler_a(61) (names inferred)
struct GibblesAiParams {
    f32 pad_00;
    f32 attack_recovery; // frames it rests after the three-hit attack
    f32 walk_speed;      // enemy_move_toward's speed while it chases
    f32 landing_speed;   // the landing action's play speed (at least 0.1)
    u8 pad_10[0x8];
    s32 wait_frames; // frames it crouches before the jump attack
};

struct EnemyPlacement;

// The mode numbers run_task dispatches on (HIT_REACTION: set by run_hit_reaction, run by update_action_state).
// WAIT_HIDDEN waits out of sight for a target within 200 units, DROP_IN falls onto it, LEAP_AWAY jumps off and
// fades out back to home_position.
enum TObjEneGibbles_mode {
    GIBBLES_MODE_INIT = 0,
    GIBBLES_MODE_WAIT_HIDDEN = 1,
    GIBBLES_MODE_DROP_IN = 2,
    GIBBLES_MODE_CHASE_TARGET = 3,
    GIBBLES_MODE_ATTACK = 4,
    GIBBLES_MODE_PUNCH = 5,
    GIBBLES_MODE_JUMP_ATTACK = 6,
    GIBBLES_MODE_GUARD = 7,
    GIBBLES_MODE_HIT_REACTION = 8,
    GIBBLES_MODE_DEAD = 9,
    GIBBLES_MODE_LEAP_AWAY = 10,
    GIBBLES_MODE_WANDER = 11,
};

// TObjEneGibbles::attack_kind: the row of gibbles_combat_stat_entries, named after the mode
// run_attack_action starts for it.
enum TObjEneGibbles_attack_kind {
    GIBBLES_COMBAT_ATTACK = 0,
    GIBBLES_COMBAT_JUMP_ATTACK = 1,
    GIBBLES_COMBAT_PUNCH = 2,
};

// The phases (phase) of the handlers that run in several phases.
enum TObjEneGibbles_leap_away_phase {
    GIBBLES_LEAP_AWAY_PHASE_START = 0,
    GIBBLES_LEAP_AWAY_PHASE_TAKE_OFF = 1,
    GIBBLES_LEAP_AWAY_PHASE_FADE_OUT = 2,
    GIBBLES_LEAP_AWAY_PHASE_DONE = 3,
};

enum TObjEneGibbles_wait_hidden_phase {
    GIBBLES_WAIT_HIDDEN_PHASE_START = 0,
    GIBBLES_WAIT_HIDDEN_PHASE_WAIT_FOR_TARGET = 1,
    GIBBLES_WAIT_HIDDEN_PHASE_DONE = 3,
};

enum TObjEneGibbles_drop_in_phase {
    GIBBLES_DROP_IN_PHASE_START = 0,
    GIBBLES_DROP_IN_PHASE_FALL = 1,
    GIBBLES_DROP_IN_PHASE_LAND = 3,
};

enum TObjEneGibbles_chase_target_phase {
    GIBBLES_CHASE_TARGET_PHASE_PICK_DESTINATION = 0,
    GIBBLES_CHASE_TARGET_PHASE_APPROACH = 1,
    GIBBLES_CHASE_TARGET_PHASE_ARRIVE = 3,
};

enum TObjEneGibbles_attack_phase {
    GIBBLES_ATTACK_PHASE_TURN = 0,
    GIBBLES_ATTACK_PHASE_WIND_UP = 1,
    GIBBLES_ATTACK_PHASE_SLAM_1 = 2,
    GIBBLES_ATTACK_PHASE_ADVANCE_2 = 3,
    GIBBLES_ATTACK_PHASE_SLAM_2 = 4,
    GIBBLES_ATTACK_PHASE_ADVANCE_3 = 5,
    GIBBLES_ATTACK_PHASE_SLAM_3 = 6,
    GIBBLES_ATTACK_PHASE_REST = 7,
};

enum TObjEneGibbles_punch_phase {
    GIBBLES_PUNCH_PHASE_START = 0,
    GIBBLES_PUNCH_PHASE_STRIKE = 1,
    GIBBLES_PUNCH_PHASE_FOLLOW_THROUGH = 2,
    GIBBLES_PUNCH_PHASE_DONE = 3,
};

enum TObjEneGibbles_jump_attack_phase {
    GIBBLES_JUMP_ATTACK_PHASE_START = 0,
    GIBBLES_JUMP_ATTACK_PHASE_WAIT = 4,
    GIBBLES_JUMP_ATTACK_PHASE_LEAP = 1,
    GIBBLES_JUMP_ATTACK_PHASE_LAND = 3,
};

enum TObjEneGibbles_guard_phase {
    GIBBLES_GUARD_PHASE_START = 0,
    GIBBLES_GUARD_PHASE_GUARD = 1,
    GIBBLES_GUARD_PHASE_DONE = 3,
};

enum TObjEneGibbles_hit_reaction_phase { // update_action_state
    GIBBLES_HIT_REACTION_PHASE_START = 0,
    GIBBLES_HIT_REACTION_PHASE_MOTION = 1,
    GIBBLES_HIT_REACTION_PHASE_RECOVER = 3,
};

enum TObjEneGibbles_dead_phase {
    GIBBLES_DEAD_PHASE_START = 0,
    GIBBLES_DEAD_PHASE_FALL_DOWN = 1,
    GIBBLES_DEAD_PHASE_SINK = 4,
    GIBBLES_DEAD_PHASE_DESTROY = 3,
};

struct TObjEneGibbles : public TObjEnemy {
    TObjEneGibbles(TObject *parent, EnemyPlacement *setData);
    virtual void run_death_reaction();
    virtual ~TObjEneGibbles();
    // the run_task mode handlers are named after the motions they request
    // through gibbles_action_table (names inferred)
    void state_guard();
    virtual void render();
    virtual void run_hit_reaction();
    virtual void run_task();
    void select_model_record(s32 i);
    void update_wander();
    void state_appear();
    void state_chase_target();
    void state_jump_attack();
    void state_dead();
    virtual s32 update_action_hold_status();
    virtual s32 update_movement_status();
    virtual void run_idle_action();
    virtual void run_move_action();
    virtual s32 is_target_in_attack_range();
    virtual void run_attack_action();
    virtual int test_flag_256();
    virtual void run_miss_reaction();
    virtual void refresh_target();
    Vec *get_center();
    u32 resolve_sound_id(u32 sound_id);
    // (names inferred from their uses below)
    // state bits: 1 risen, 2 near the target, 4 on the ground, 8 armor broken
    // (slam attack), 0x10 jump attack chosen, 0x20 guarding, 0x40 hidden,
    // 0x80 jump queued after a hit, 0x100 attacking (hits do not stagger it)
    s32 status_flags;
    u32 target_class_mask;    // the player classes it prefers (1 << preferred_class), tested in refresh_target
    s16 attack_kind;          // TObjEneGibbles_attack_kind: row of gibbles_combat_stat_entries
    s16 combo_count;          // (name inferred) finished GIBBLES_MODE_PUNCH attacks; two clear the 0x108 flags
    s32 armor_state;          // 0x101 full, 0x102 above half, 0x103 cracked, 0 broken; 0x107/0x10E on a guard/hit
    s32 reported_armor_state; // armor_state as last copied by sync_state while on the ground
    s16 armor;                // 100 + parameters[0]; guarding wears it down, hits with the punch refill it
    s16 armor_max;
    f32 jump_height;        // added to the drawn and body_center y in the DROP_IN, JUMP_ATTACK and LEAP_AWAY modes
    f32 jump_speed;         // per-frame change of jump_height
    f32 jump_attack_chance; // parameters[2]: random_ratio odds of the 0x10 jump attack
    f32 hit_jump_chance;    // parameters[3]: random_ratio odds of jumping away after a hit
    s32 preferred_class;    // parameters[1] clamped to 0..8
    f32 state_timer;        // chase re-roll timer; the sink counter while dying
    s32 wait_timer;         // frames waited before the jump
    s32 wait_frames;        // ai parameters' wait_frames
    u8 pad_3ac[0x4];
    TObjPlayer *guarded_player; // the attacker test_flag_256 turned to guard against
    // One-body collidables built from gibbles_collision_bodies[1] and [2]; the
    // attack states move [0] to a joint and hit with it.
    TObjCollidable *attack_colliders[2];
    s32 head_angle; // x turn of node 0x18, eased toward clamp_angle's target
    TObjEnemyColorFade fade;
    RenderFadeState fades[4];
    // sets gibbles_action_table[action].speed, at least 0.1 (this is unused)
    void set_min_clamped_entry_value(s32 action, f32 speed);
    s32 spawn_ground_impact_effects(const Vec *pos, f32 scale);
    s32 spawn_ground_contact_effect();
    void play_ground_contact_sound();
    void play_distance_sound();
    void update_shadow_height();
    void update_position();
    void sync_state();
    void update_move_state();
    void update_action_state();
    void update_death_sequence();
    void update_spawn_state();
    void init_state();
    void clamp_angle(s32 angle);
    void init_params();
    static void *create(EnemyPlacement *setData);
    static void free_static();
    static void load_resources();
    void turn_toward_target();
    void slam_damage_players(s32 node);
    // shakes the camera when the local player is in Gibbles' room (landing)
    void shake_camera_in_room();
    void run_task_stub();
    void attack_stub();
    void render_and_get_joint_pos(Vec *out, s32 node);
    // hit the players touching attack_colliders[0] (moved to joint 0x1F / 0x35);
    // arg 1 grows armor by the damage dealt
    bool attack_from_joint_31(s32 trigger_hit_reaction, f32 power);
    bool attack_from_joint_53(s32 trigger_hit_reaction, f32 power);
    void state_punch();
    void state_attack();
    s32 landing_damage_players();
};

LAYOUT_ASSERT(TObjEneGibbles_size, sizeof(TObjEneGibbles) == 0x44C);

void gibbles_render_node_callback(NJS_OBJECT *);

#endif
