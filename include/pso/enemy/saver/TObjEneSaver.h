#ifndef PSO_ENEMY_SAVER_TOBJENESAVER_H
#define PSO_ENEMY_SAVER_TOBJENESAVER_H

#include "types.h"
#include "pso/enemy/TObjEnemy.h"
#include "pso/render/TDarkAlpha.h"

struct TObjPlayer;
struct TEneParticleCtrl;
class TAttackTrace_Polygon;

struct TObjEneSaver : public TObjEnemy {
    // The modes, named after their handlers in run_task.
    enum mode_id {
        MODE_HIDDEN = 0,          // hidden at its home position
        MODE_WAIT_FOR_TARGET = 1, // hidden until the target is within 200 units
        MODE_APPEAR = 2,
        MODE_MOVE_TOWARD_TARGET = 3,
        MODE_ATTACK = 4,
        MODE_NAIL = 5,
        MODE_JUMP_ATTACK = 6,
        MODE_DEFENCE = 7,
        MODE_KNOCKBACK = 8,
        MODE_ENTRY_MOTION = 9, // update_entry_motion: the reaction to a hit from outside the front 60 degrees
        MODE_COLLAPSE = 10,
        MODE_DISAPPEAR = 11,
    };

    // The attack is_target_in_attack_range picks (attack_index): a row of the attack parameter array, and
    // the mode run_attack_action enters.
    enum attack_index_id {
        ATTACK_INDEX_SLASH = 0,       // MODE_ATTACK
        ATTACK_INDEX_JUMP_ATTACK = 1, // MODE_JUMP_ATTACK; state flag 0x10
        ATTACK_INDEX_NAIL = 2,        // MODE_NAIL; state flag 8
    };

    // The phases (phase) of the handlers that run in several phases.
    enum disappear_phase_id {
        DISAPPEAR_PHASE_WAIT = 0,
        DISAPPEAR_PHASE_FADE_OUT = 1,
        DISAPPEAR_PHASE_DONE = 2,
    };

    enum appear_phase_id {
        APPEAR_PHASE_START = 0,
        APPEAR_PHASE_FADE_IN = 1,
        APPEAR_PHASE_DONE = 2,
    };

    enum move_toward_target_phase_id {
        MOVE_TOWARD_TARGET_PHASE_PICK_DESTINATION = 0,
        MOVE_TOWARD_TARGET_PHASE_APPROACH = 1,
        MOVE_TOWARD_TARGET_PHASE_ARRIVE = 2,
    };

    enum attack_phase_id {
        ATTACK_PHASE_TURN = 0,
        ATTACK_PHASE_WIND_UP = 1,
        ATTACK_PHASE_SLASH_1 = 2,
        ATTACK_PHASE_ADVANCE_2 = 3,
        ATTACK_PHASE_SLASH_2 = 4,
        ATTACK_PHASE_ADVANCE_3 = 5,
        ATTACK_PHASE_SLASH_3 = 6,
        ATTACK_PHASE_REST = 7,
    };

    enum nail_phase_id {
        NAIL_PHASE_START = 0,
        NAIL_PHASE_STRIKE = 1,
        NAIL_PHASE_DONE = 2,
    };

    enum jump_attack_phase_id {
        JUMP_ATTACK_PHASE_START = 0,
        JUMP_ATTACK_PHASE_LEAP = 1,
        JUMP_ATTACK_PHASE_LAND = 2,
    };

    enum defence_phase_id {
        DEFENCE_PHASE_START = 0,
        DEFENCE_PHASE_GUARD = 1,
        DEFENCE_PHASE_DONE = 2,
    };

    enum knockback_phase_id {
        KNOCKBACK_PHASE_START = 0,
        KNOCKBACK_PHASE_SLIDE = 1,
        KNOCKBACK_PHASE_RECOVER = 2,
    };

    enum entry_motion_phase_id {
        ENTRY_MOTION_PHASE_START = 0,
        ENTRY_MOTION_PHASE_MOTION = 1,
        ENTRY_MOTION_PHASE_RECOVER = 2,
    };

    enum collapse_phase_id {
        COLLAPSE_PHASE_START = 0,
        COLLAPSE_PHASE_FADE_OUT = 1,
        COLLAPSE_PHASE_DESTROY = 2,
    };

    enum wait_for_target_phase_id {
        WAIT_FOR_TARGET_PHASE_START = 0,
        WAIT_FOR_TARGET_PHASE_WAIT = 1,
        WAIT_FOR_TARGET_PHASE_DONE = 2,
    };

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
    void state_hidden();
    void state_disappear();
    void state_wait_for_target();
    void update_move_toward_target();
    void update_knockback_state();
    void update_entry_motion();
    void calc_move_state();
    void update_particle_effect();
    void apply_lookup_entry_effect();
    virtual s32 update_action_hold_status();
    virtual s32 update_movement_status();
    virtual s32 is_target_in_attack_range();
    virtual int should_run_miss_reaction();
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
    s16 attack_index; // attack_index_id
    s16 step_counter;
    u32 particle_type;
    u32 particle_type_b;
    s16 guard_hp;
    s16 guard_hp_max;
    TObjPlayer *last_attacker;
    Vec particle_position;
    s32 facing_angle;
    TEneParticleCtrl *particle_ctrl;
    TDarkAlpha body_fade;
    TAttackTrace_Polygon *attack_traces[3];
};

LAYOUT_ASSERT(TObjEneSaver_size, sizeof(TObjEneSaver) == 0x3CC);
LAYOUT_ASSERT(TObjEneSaver_state_flags, offsetof(TObjEneSaver, state_flags) == 0x374);
LAYOUT_ASSERT(TObjEneSaver_body_fade, offsetof(TObjEneSaver, body_fade) == 0x3A4);
LAYOUT_ASSERT(TObjEneSaver_attack_traces, offsetof(TObjEneSaver, attack_traces) == 0x3C0);
void reset_effect_count();
void step_cutscene_frame(NJS_OBJECT *);

// Points fake_tec_texlist at the technique ring-wave textures and picks its first texture.
void init_fake_tec_texlist();

TObjEnemy *create_ene_saver(EnemyPlacement *set_data);
void initialize_saver_resources(void);

// Where render's node callback last placed the particle node (node 0x1A), in world space. 16 bytes in the
// original; only the first 12 are used, as a point.
struct SaverNodePoint {
    Vec pos;
    u8 pad_c[4];
};

#endif
