#ifndef PSO_ENEMY_LAPPY_TOBJENELAPPY_H
#define PSO_ENEMY_LAPPY_TOBJENELAPPY_H

#include "types.h"
#include "pso/enemy/TObjEnemy.h"

struct BmlResource;

// TObjEneLappy::lappy_flags.
enum {
    LAPPY_NODE_VISIBLE = 0x1,   // set each frame by run_task, cleared while dying; shows model node 0x12
    LAPPY_FLEEING = 0x2,        // start_fleeing
    LAPPY_FLEE_KILLED = 0x4,    // killed while fleeing: item drop requested, tumble played
    LAPPY_NO_EXPERIENCE = 0x10, // run_death_reaction awards no experience
    LAPPY_DROP_IN = 0x20,       // spawned in the air: run_idle_action lifts it 300 above the ground
    LAPPY_FALLING = 0x40,       // spawned in the air: falls until it lands
    LAPPY_NOTIFIED = 0x80,      // set_flag_and_notify sent the entity flags
    LAPPY_GIANT = 0x400,        // drawn at 2 x 1.5 x 2 scale (v2 mode, 1 in 30)
};

// TObjEneLappy::idle_mode: what update_idle_state does.
enum TObjEneLappy_idle_mode {
    LAPPY_IDLE_WANDER = 0,
    LAPPY_IDLE_STAND = 1,
    LAPPY_IDLE_RETURN_HOME = 2,
};

// lappy_variant_id: the model set load_resources picks for the online lobby event theme.
enum lappy_variant_id_value {
    LAPPY_VARIANT_NORMAL = 0,
    LAPPY_VARIANT_CHRISTMAS = 1,
    LAPPY_VARIANT_EASTER = 2,
    LAPPY_VARIANT_HALLOWEEN = 3,
};

// The mode numbers run_task dispatches on (MISS: set by run_miss_reaction, run by update_invuln_timer).
enum TObjEneLappy_mode {
    LAPPY_MODE_IDLE = 0,
    LAPPY_MODE_MOVING = 1,
    LAPPY_MODE_ATTACKING = 2,
    LAPPY_MODE_MISS = 3,
    LAPPY_MODE_HURT = 4,
    LAPPY_MODE_DYING = 5,
};

// TObjEneLappy::move_phase (update_moving).
enum TObjEneLappy_move_phase {
    LAPPY_MOVE_PHASE_CHASE = 0,
    LAPPY_MOVE_PHASE_CLOSE_CHASE = 1,
    LAPPY_MOVE_PHASE_TURN_TO_FLEE = 3, // turns to flee_heading
    LAPPY_MOVE_PHASE_FLEE = 4,
};

// The phases (phase) of update_attacking.
enum TObjEneLappy_attacking_phase {
    LAPPY_ATTACKING_PHASE_TURN = 0,
    LAPPY_ATTACKING_PHASE_STRIKE = 1,
    LAPPY_ATTACKING_PHASE_REST = 2,
    LAPPY_ATTACKING_PHASE_FINISH = 3,
};

struct TObjEneLappy : public TObjEnemy {
    // A Rappy of a later wave drops in; a non-zero variant makes it the rare one.
    TObjEneLappy(TObject *parent, EnemyPlacement *set);
    virtual ~TObjEneLappy();
    virtual void run_task();
    virtual void render();
    virtual s32 update_action_hold_status();
    virtual s32 update_movement_status();
    virtual void refresh_target();
    virtual int test_flag_256();
    virtual void run_idle_action();
    virtual void run_move_action();
    virtual void run_attack_action();
    virtual void run_miss_reaction();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    void set_flag_1();
    void clear_flag_1();
    void set_speed_params(s32);
    void update_invuln_timer();
    void update_dying();
    void start_fleeing();
    void apply_variant_speeds();
    void clear_flags_60();
    s32 advance_flee_step();
    void set_flag_and_notify();
    s16 lappy_flags; // LAPPY_* bits
    u8 pad_376[0x2];
    u8 idle_mode;      // update_idle_state's behaviour (TObjEneLappy_idle_mode)
    u8 home_idle_mode; // idle_mode from the set data (parameters[0]); restored near home
    s16 move_phase;    // TObjEneLappy_move_phase
    u8 pad_37c[0x2];
    s16 idle_timer;         // frames until the next idle cry (sound 0x3B20B) or wander
    s16 down_timer;         // frames spent with ACTOR_FLAG_DEAD set; at 900 the rappy gets up and flees (inferred)
    s16 last_attack_target; // targetId of the last attack
    s16 attack_streak;      // attacks in a row on last_attack_target; above 3 refresh_target picks another player
    u8 pad_386[0x2];
    s32 pad_388;
    f32 wander_distance; // set to 30 when a wander starts, reduced by the walk speed each frame (inferred)
    s32 flee_heading;    // random angle start_fleeing picks; LAPPY_MOVE_PHASE_TURN_TO_FLEE turns toward it
    s16 flee_turn_timer; // frames since the fleeing rappy last turned away from a player (inferred)
    s16 dust_timer;      // frames until the next dust particle (0xF3) while fleeing
    void play_walk_sound();
    void update_hurt();
    void update_attacking();
    void update_moving();
    void update_idle_state();
    void run_task_stub();
    static void *create(EnemyPlacement *set);
    static void load_resources();
    static void free_resources();
    s32 pad_398;
    f32 pad_39c;
    u8 pad_3a0[0x4];
};

LAYOUT_ASSERT(TObjEneLappy_size, sizeof(TObjEneLappy) == 0x3A4);

// The Rappy model archive load_resources picks, shared with the town NPC TObjNpcLappy.
extern BmlResource *rappy_bml_resource;

// The rare and the normal Rappy texture archives TObjEneLappy::load_resources picks from. The unit
// defines them after that function, which reaches each with its own lis/addi.
extern const char re3_b_lappy_base_niji_gvm[];
extern const char re3_b_lappy_base_ao_gvm[];
#endif
