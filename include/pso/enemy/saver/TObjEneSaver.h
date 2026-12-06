#ifndef PSO_ENEMY_SAVER_TOBJENESAVER_H
#define PSO_ENEMY_SAVER_TOBJENESAVER_H

#include "types.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/render/MaterialShadeFade.h"

struct TObjPlayer;
struct TEneParticleCtrl;
class TAttackTraceStrip;

// The modes, named after their handlers in run_task.
enum TObjEneSaver_mode {
    SAVER_MODE_HIDDEN = 0,          // init_render_flags: hidden at its home position
    SAVER_MODE_WAIT_FOR_TARGET = 1, // advance_motion_state: hidden until the target is within 200 units
    SAVER_MODE_APPEAR = 2,
    SAVER_MODE_MOVE_TOWARD_TARGET = 3,
    SAVER_MODE_ATTACK = 4,
    SAVER_MODE_NAIL = 5,
    SAVER_MODE_JUMP_ATTACK = 6,
    SAVER_MODE_DEFENCE = 7,
    SAVER_MODE_KNOCKBACK = 8,
    SAVER_MODE_ENTRY_MOTION = 9, // update_entry_motion: the reaction to a hit from outside the front 60 degrees
    SAVER_MODE_COLLAPSE = 10,
    SAVER_MODE_DISAPPEAR = 11,
};

// The attack is_target_in_attack_range picks (attack_index): a row of the attack parameter array, and
// the mode run_attack_action enters.
enum TObjEneSaver_attack_index {
    SAVER_ATTACK_INDEX_SLASH = 0,       // SAVER_MODE_ATTACK
    SAVER_ATTACK_INDEX_JUMP_ATTACK = 1, // SAVER_MODE_JUMP_ATTACK; state flag 0x10
    SAVER_ATTACK_INDEX_NAIL = 2,        // SAVER_MODE_NAIL; state flag 8
};

// The phases (phase) of the handlers that run in several phases.
enum TObjEneSaver_disappear_phase {
    SAVER_DISAPPEAR_PHASE_WAIT = 0,
    SAVER_DISAPPEAR_PHASE_FADE_OUT = 1,
    SAVER_DISAPPEAR_PHASE_DONE = 2,
};

enum TObjEneSaver_advance_motion_state_phase {
    SAVER_ADVANCE_MOTION_STATE_PHASE_START = 0,
    SAVER_ADVANCE_MOTION_STATE_PHASE_WAIT_FOR_TARGET = 1,
    SAVER_ADVANCE_MOTION_STATE_PHASE_DONE = 2,
};

enum TObjEneSaver_appear_phase {
    SAVER_APPEAR_PHASE_START = 0,
    SAVER_APPEAR_PHASE_FADE_IN = 1,
    SAVER_APPEAR_PHASE_DONE = 2,
};

enum TObjEneSaver_move_toward_target_phase {
    SAVER_MOVE_TOWARD_TARGET_PHASE_PICK_DESTINATION = 0,
    SAVER_MOVE_TOWARD_TARGET_PHASE_APPROACH = 1,
    SAVER_MOVE_TOWARD_TARGET_PHASE_ARRIVE = 2,
};

enum TObjEneSaver_attack_phase {
    SAVER_ATTACK_PHASE_TURN = 0,
    SAVER_ATTACK_PHASE_WIND_UP = 1,
    SAVER_ATTACK_PHASE_SLASH_1 = 2,
    SAVER_ATTACK_PHASE_ADVANCE_2 = 3,
    SAVER_ATTACK_PHASE_SLASH_2 = 4,
    SAVER_ATTACK_PHASE_ADVANCE_3 = 5,
    SAVER_ATTACK_PHASE_SLASH_3 = 6,
    SAVER_ATTACK_PHASE_REST = 7,
};

enum TObjEneSaver_nail_phase {
    SAVER_NAIL_PHASE_START = 0,
    SAVER_NAIL_PHASE_STRIKE = 1,
    SAVER_NAIL_PHASE_DONE = 2,
};

enum TObjEneSaver_jump_attack_phase {
    SAVER_JUMP_ATTACK_PHASE_START = 0,
    SAVER_JUMP_ATTACK_PHASE_LEAP = 1,
    SAVER_JUMP_ATTACK_PHASE_LAND = 2,
};

enum TObjEneSaver_defence_phase {
    SAVER_DEFENCE_PHASE_START = 0,
    SAVER_DEFENCE_PHASE_GUARD = 1,
    SAVER_DEFENCE_PHASE_DONE = 2,
};

enum TObjEneSaver_knockback_phase {
    SAVER_KNOCKBACK_PHASE_START = 0,
    SAVER_KNOCKBACK_PHASE_SLIDE = 1,
    SAVER_KNOCKBACK_PHASE_RECOVER = 2,
};

enum TObjEneSaver_entry_motion_phase {
    SAVER_ENTRY_MOTION_PHASE_START = 0,
    SAVER_ENTRY_MOTION_PHASE_MOTION = 1,
    SAVER_ENTRY_MOTION_PHASE_RECOVER = 2,
};

enum TObjEneSaver_collapse_phase {
    SAVER_COLLAPSE_PHASE_START = 0,
    SAVER_COLLAPSE_PHASE_FADE_OUT = 1,
    SAVER_COLLAPSE_PHASE_DESTROY = 2,
};

struct TObjEneSaver : public TObjEnemy {
    virtual ~TObjEneSaver();
    static void free_resources();
    void turn_toward_target();
    void step_angle_clamped(s32 angle);
    void state_appear();
    void state_jump_attack();
    void run_demo_task();
    void state_defence();
    void state_nail();
    void state_attack();
    void damage_targets_in_reach();
    void update_collapse_and_destroy();
    virtual void run_task();
    virtual void render();
    void select_model_record(s32 i);
    void init_render_flags();
    void state_disappear();
    void advance_motion_state();
    void update_move_toward_target();
    void update_knockback_state();
    void update_entry_motion();
    void calc_move_state();
    void update_particle_effect();
    void apply_lookup_entry_effect();
    virtual s32 update_action_hold_status();
    virtual s32 update_movement_status();
    virtual s32 is_target_in_attack_range();
    virtual int test_flag_256();
    virtual void run_miss_reaction();
    virtual void run_death_reaction();
    virtual Vec *get_center();
    virtual void run_idle_action();
    virtual void run_move_action();
    virtual void run_attack_action();
    virtual void run_hit_reaction();
    TObjEneSaver(TObject *parent, EnemyPlacement *set_data);
    virtual void refresh_target();
    u32 state_flags;
    s32 parameter_mask;
    s16 attack_index; // TObjEneSaver_attack_index
    s16 step_counter;
    u32 particle_type;
    u32 particle_type_b;
    s16 guard_hp;
    s16 guard_hp_max;
    TObjPlayer *last_attacker;
    Vec particle_position;
    s32 facing_angle;
    TEneParticleCtrl *particle_ctrl;
    MaterialShadeFade body_fade;
    TAttackTraceStrip *attack_traces[3];
};

LAYOUT_ASSERT(TObjEneSaver_size, sizeof(TObjEneSaver) == 0x3CC);
LAYOUT_ASSERT(TObjEneSaver_state_flags, offsetof(TObjEneSaver, state_flags) == 0x374);
LAYOUT_ASSERT(TObjEneSaver_body_fade, offsetof(TObjEneSaver, body_fade) == 0x3A4);
LAYOUT_ASSERT(TObjEneSaver_attack_traces, offsetof(TObjEneSaver, attack_traces) == 0x3C0);
void reset_effect_count();
void step_cutscene_frame(NJS_OBJECT *);

#endif
