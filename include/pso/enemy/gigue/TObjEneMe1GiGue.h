#ifndef PSO_ENEMY_GIGUE_TOBJENEME1GIGUE_H
#define PSO_ENEMY_GIGUE_TOBJENEME1GIGUE_H

#include "types.h"
#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/render/RenderFadeState.h"
#include "pso/system/BmlResource.h"

// The Gi Gue's modes (TObjEnemyCustom::mode, next_action and resume_action); the comments name the dispatch_state
// handler each runs.
enum TObjEneMe1GiGue_mode {
    GIGUE_MODE_IDLE = 0,         // update_idle_state
    GIGUE_MODE_CIRCLE = 1,       // update_circling_state
    GIGUE_MODE_ATTACK = 2,       // update_attack
    GIGUE_MODE_MISS = 3,         // TObjEnemyCustom::update_state_machine (never requested)
    GIGUE_MODE_HIT = 4,          // update_hit_reaction
    GIGUE_MODE_BREAK_APART = 5,  // break_apart
    GIGUE_MODE_APPEAR = 7,       // init
    GIGUE_MODE_MULTI_SHOT = 9,   // update_multi_shot_state
    GIGUE_MODE_MISSILE = 10,     // update_missile_state
    GIGUE_MODE_TECHNIQUE = 11,   // update_technique_state
    GIGUE_MODE_BARRIER = 12,     // action: creates the TObjEneMe1GiGueBarrier (picked on barrierChance)
    GIGUE_MODE_RUSH_ATTACK = 13, // update_rush_attack
    GIGUE_MODE_LANDING = 14,     // update_landing_state
};

// The tuning block dispatch_shared_handler_a hands out for the Gi Gue
// (read by get_gigue_float_parameter and get_gigue_int_parameter).
struct GiGueParameters {
    f32 floats[6];
    s32 ints[5];
};

class TObjChara;

// The steps (state) of the handlers that run in several steps.
enum TObjEneMe1GiGue_idle_step {
    GIGUE_IDLE_STEP_WANDER = 1, // 150 frames around home_position
    GIGUE_IDLE_STEP_REST = 2,   // 90 frames standing, then from the start
};

enum TObjEneMe1GiGue_circling_step {
    GIGUE_CIRCLING_STEP_CIRCLE = 1, // walks a full circle, attacks when the target comes in front
    GIGUE_CIRCLING_STEP_WANDER = 2, // 100 units toward home, then circles again or idles
};

enum TObjEneMe1GiGue_missile_step {
    GIGUE_MISSILE_STEP_WIND_UP = 1, // to frame 5
    GIGUE_MISSILE_STEP_CHARGE = 2,  // to frame 20: the missile
    GIGUE_MISSILE_STEP_HOLD = 3,    // until state_timer runs out
    GIGUE_MISSILE_STEP_DONE = 4,    // picks the next mode
};

enum TObjEneMe1GiGue_multi_shot_step {
    GIGUE_MULTI_SHOT_STEP_WIND_UP = 1, // to frame 5
    GIGUE_MULTI_SHOT_STEP_CHARGE = 2,  // to frame 10: a shot at one of the targets
    GIGUE_MULTI_SHOT_STEP_HOLD = 3,    // until state_timer runs out, then the next volley
    GIGUE_MULTI_SHOT_STEP_WANDER = 4,  // 45 frames toward home after the third volley
};

enum TObjEneMe1GiGue_technique_step {
    GIGUE_TECHNIQUE_STEP_WIND_UP = 1, // to frame 5: the cast particle
    GIGUE_TECHNIQUE_STEP_CHARGE = 2,  // to frame 10: casts Zalure and Jellen
    GIGUE_TECHNIQUE_STEP_HOLD = 3,    // until the motion ends
};

enum TObjEneMe1GiGue_create_barrier_step {
    GIGUE_CREATE_BARRIER_STEP_CREATE = 1, // creates the TObjEneMe1GiGueBarrier
    GIGUE_CREATE_BARRIER_STEP_WANDER = 2, // 45 frames toward home
};

enum TObjEneMe1GiGue_rush_attack_step {
    GIGUE_RUSH_ATTACK_STEP_WAIT = 1,     // rushDelay frames on the ground (set together with motion 1)
    GIGUE_RUSH_ATTACK_STEP_TAKE_OFF = 2, // rises to the flight height
    GIGUE_RUSH_ATTACK_STEP_FLY = 3,      // to the destination or a wall
    GIGUE_RUSH_ATTACK_STEP_LAND = 4,     // comes down
};

struct TObjEneMe1GiGue : public TObjEnemyCustom {
    TObjEneMe1GiGue(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneMe1GiGue();
    void move_around_center(const Vec *center, f32 radius);
    void clear_state7_flag(); // update_action_hold_status's hook, as TObjEneNanoDrago's
    virtual void run_task();
    virtual void render();
    void update_idle_state();
    void update_proximity_state();
    void init_move();
    void update_direction();
    void load_params();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    virtual s32 update_action_hold_status();
    virtual f32 receive_physical_attack(TObjChara *, f32);
    virtual f32 receive_direct_attack(TObjBase *, DirectAttackPayload, CollisionBody *, s32, s32);
    virtual f32 receive_weapon_special_attack(TObjChara *, CollisionBody *);
    virtual void run_miss_reaction();
    virtual void run_move_action();
    virtual void run_attack_action();
    virtual void run_idle_action();
    u16 pad_38c;
    Vec moveDestination;
    Vec missileOrigin;
    Vec shotOrigin;
    Vec rootPosition;
    s32 targetCount;
    u16 targetIds[12];
    s32 circlingAngle;
    f32 wanderDistance;
    f32 moveSpeed;
    f32 sinkingOffset;
    f32 flightHeight;
    u8 pad_3f0[0x4];
    s32 cameraShakeCooldown;
    s32 approachCount;
    TObjEnemyColorFade appearFade;
    RenderFadeState cameraFade;
    s32 attackAngle;
    f32 attackRange;
    f32 entryHeight;
    f32 barrierChance;
    f32 techniqueChance;
    s32 volleyCount;
    s32 barrierDuration;
    s32 attackDuration;
    s32 rushDelay;
    void dispatch_state();
    void clear_barrier_active();
    void set_barrier_active();
    s32 is_active_state();
    s32 get_barrier_duration();
    s32 get_rotation_y();
    Vec *update_and_get_pos();
    static void *create(EnemyPlacement *set_data);
    static void delete_barrier();
    static void load_resources();
    void load_params_from_table(s32 i);
    static BmlResource *get_resource();
    void apply_hit_shake(TObjChara *player);
    s32 check_vector_bit(Vec *pos);
    s32 remap_sound_id(s32 id);
    void break_apart();
    void update_hit_reaction();
    void update_rush_attack();
    void add_target_in_cone(TObjChara *target);
    void find_open_direction(Vec *dir);
    void capture_shot_origins();
    s32 collect_shot_targets();
    void init();
    void update_landing_state();
    void spawn_targeted_shot(s32 index);
    void action();
    void update_technique_state();
    void update_multi_shot_state();
    void update_missile_state();
    void update_circling_state();
    void run_demo_task();
    s32 get_gigue_int_parameter(s32 i);   // entry i of the boss parameter ints
    f32 get_gigue_float_parameter(s32 i); // entry i of the boss parameter floats
    // GIGUE_MODE_ATTACK (run_attack_action's): empty, the attacks are GIGUE_MODE_MULTI_SHOT..GIGUE_MODE_TECHNIQUE.
    void update_attack();
};

LAYOUT_ASSERT(TObjEneMe1GiGue_size, sizeof(TObjEneMe1GiGue) == 0x458);

// Shot parameters load_params copies from the GiGue parameter table for TObjEneMe1GiGueHomingShot.
extern f32 gigue_shot_speed;
extern f32 gigue_shot_homing;
extern f32 gigue_shot_homing_step;
extern s32 gigue_shot_power;

#endif
