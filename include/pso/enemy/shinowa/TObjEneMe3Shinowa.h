#ifndef PSO_ENEMY_SHINOWA_TOBJENEME3SHINOWA_H
#define PSO_ENEMY_SHINOWA_TOBJENEME3SHINOWA_H

#include "types.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/TObjEnemyColorFade.h"

class TParticleCtrl;
class TAttackTraceStrip;

// Laid out like TObjEneMe3SinowZoaParams (the Sinow Zoa block).
struct TObjEneMe3ShinowaParams {
    f32 walk_speed;          // state_chase_target's move speed
    f32 weakened_walk_speed; // the same while behavior_flags 0x10 is set (halve_evp)
    f32 dist;
    f32 sword_motion_speed;  // motion slot 6 (shinowa_sword_motion) speed, at least 0.1
    f32 damage_motion_speed; // motion slot 3 (shinowa_damage_motion) speed
    u8 pad_14[0x4];
    s32 support_tech_level; // Resta, Shifta and Deband
    s32 cast_duration;      // frames state_cast_support runs
    s32 sword_hold_frames;  // frames state_sword_attack holds frame 25
};

// The mode numbers, named after their handlers in dispatch_action (RESET runs action, which resets
// the Sinow like the Sinow Zoa's state_reset).
enum TObjEneMe3Shinowa_mode {
    SHINOWA_MODE_RESET = 0,
    SHINOWA_MODE_FADE_APPEAR = 1,
    SHINOWA_MODE_T_WAIT = 2,
    SHINOWA_MODE_DROP_APPEAR = 3,
    SHINOWA_MODE_CHASE_TARGET = 4,
    SHINOWA_MODE_F_ATTACK = 5,
    SHINOWA_MODE_SWORD_ATTACK = 6,
    SHINOWA_MODE_BACKSTEP = 7,
    SHINOWA_MODE_SCATTER = 8,
    SHINOWA_MODE_VANISH = 9,
    SHINOWA_MODE_CAST_SUPPORT = 10,
    SHINOWA_MODE_WAIT = 11,
    SHINOWA_MODE_DAMAGE = 12,
    SHINOWA_MODE_BREAK_APART = 13,
    SHINOWA_MODE_SPLIT_MIRAGES = 14,
    SHINOWA_MODE_FADE_OUT = 15,
    SHINOWA_MODE_TOGGLE_CLOAK = 16,
};

// The steps (state_step) of the handlers that run in several steps.
enum TObjEneMe3Shinowa_drop_appear_step {
    SHINOWA_DROP_APPEAR_STEP_START = 0,
    SHINOWA_DROP_APPEAR_STEP_FALL = 1,
    SHINOWA_DROP_APPEAR_STEP_LAND = 2,
    SHINOWA_DROP_APPEAR_STEP_DONE = 3,
};

enum TObjEneMe3Shinowa_f_attack_step {
    SHINOWA_F_ATTACK_STEP_BLEND_IN = 0,
    SHINOWA_F_ATTACK_STEP_TURN = 1,
    SHINOWA_F_ATTACK_STEP_CHECK_PATH = 2,
    SHINOWA_F_ATTACK_STEP_LEAP = 3,
    SHINOWA_F_ATTACK_STEP_LAND = 4,
    SHINOWA_F_ATTACK_STEP_CANCEL = 5, // the leap is called off (blocked path, no ground there)
};

enum TObjEneMe3Shinowa_sword_attack_step {
    SHINOWA_SWORD_ATTACK_STEP_SWING = 0,
    SHINOWA_SWORD_ATTACK_STEP_HOLD = 1,
};

enum TObjEneMe3Shinowa_backstep_step {
    SHINOWA_BACKSTEP_STEP_TURN = 0,
    SHINOWA_BACKSTEP_STEP_JUMP = 1,
    SHINOWA_BACKSTEP_STEP_LAND = 2,
    SHINOWA_BACKSTEP_STEP_DONE = 3,
};

enum TObjEneMe3Shinowa_cast_support_step {
    SHINOWA_CAST_SUPPORT_STEP_CAST = 0,
    SHINOWA_CAST_SUPPORT_STEP_WAIT = 1,
    SHINOWA_CAST_SUPPORT_STEP_SUPPORT = 2, // Shifta, then Deband
};

enum TObjEneMe3Shinowa_vanish_step {
    SHINOWA_VANISH_STEP_MOTION_UNUSED = 0,
    SHINOWA_VANISH_STEP_FADE_OUT = 1,
    SHINOWA_VANISH_STEP_DONE = 2,
};

enum TObjEneMe3Shinowa_break_apart_step {
    SHINOWA_BREAK_APART_STEP_FALL_DOWN = 0,
    SHINOWA_BREAK_APART_STEP_DELAY = 1,
    SHINOWA_BREAK_APART_STEP_DESTROY = 2,
};

struct TObjEneMe3Shinowa : public TObjEneDD_ST {
    TObjEneMe3Shinowa(TObject *parent);
    virtual ~TObjEneMe3Shinowa();
    virtual s32 acquire_target(f32);
    virtual void run_task();
    virtual void render();
    virtual void dispatch_action(u32 state, s32 reason);
    virtual void update_body_colliders();
    virtual void check_collisions();
    virtual void apply_sword_hits(); // inferred: hits at frames 9 and 19 of the sword motion; empty on mirages
    virtual s32 can_hit_same_target();
    virtual void select_next_attack_state();
    virtual void update_player_state_default();
    virtual s32 update_effect();
    virtual void dispatch_if_active();
    virtual void on_target_lost();
    virtual void apply_effect_pair();
    virtual void action(s32);
    // SHINOWA_MODE_SPLIT_MIRAGES plays the transform motion and sends the mirages out (Real), SHINOWA_MODE_FADE_OUT
    // fades a mirage out and parks it (Mirage), SHINOWA_MODE_TOGGLE_CLOAK plays the transform motion and toggles the
    // cloak (behavior_flags 0x80000, Real).
    virtual void state_split_mirages(s32);
    virtual void state_fade_out(s32);
    virtual void state_toggle_cloak(s32);
    virtual void update_mirage();
    virtual void render_demo();
    void init_enemy();
    f32 get_node_world_y();
    s32 check_body_collision_at(s32 angle, f32 length);
    s32 is_mirage_enabled();
    s32 is_gold_enabled();
    void select_gold_or_normal_variant();
    void state_fade_appear(s32);
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    void refresh_target();
    s32 kind_index;
    u32 behavior_flags;
    f32 body_y;
    f32 body_offset_y;
    u32 material_color;
    s32 mirage_index; // formation slot 0..4; the real one picks one, the mirages take the rest
    s32 attack_count; // attacks since the mirages left; the second spawns them again
    s16 normal_evp;
    TAttackTraceStrip *attack_traces[2]; // fed from the two motion sample tables in apply_effect_pair
    TObjEnemyColorFade fade;
    s32 state_step;
    s32 state_timer;
    s32 target_angle;
    f32 move_speed;
    // Per-state scratch value: the last node height (state_drop_appear), the facing cosine towards the
    // target (state_chase_target, check_in_range) and the lunge speed (state_sword_attack).
    f32 state_value;
    Vec start_position;                  // position on entering state_scatter
    TParticleCtrl *particle_emitters[2]; // particles 0x115 / 0x116 of state_scatter
    void copy_position_vector();
    void demo_stub();
    s32 check_in_range(f32);
    void state_break_apart(s32 reason);
    void state_cast_support(s32 reason);
    void state_chase_target(s32 mode);
    void update_by_distance();
    // inferred: state handlers named after the motion they request (action table -> bm_ene_me3_shinowa_motion_names):
    // fade_appear/drop_appear apper, t_wait t_wait, f_attack f_attack, sword_attack sword, backstep backstep,
    // wait wait, damage damage; scatter spreads each body by its mirage_index from start_position.
    void state_damage(s32 reason);
    void state_vanish(s32 reason);
    void state_wait(s32 reason);
    void state_scatter(s32 reason);
    void state_sword_attack(s32 reason);
    void state_f_attack(s32 reason);
    void state_drop_appear(s32 reason);
    void state_t_wait(s32 reason);
    void cast_resta();
    void state_backstep(s32 reason);
    void halve_evp();
};

LAYOUT_ASSERT(TObjEneMe3Shinowa_m_3e8, offsetof(TObjEneMe3Shinowa, fade) == 0x3E8);
LAYOUT_ASSERT(TObjEneMe3Shinowa_size, sizeof(TObjEneMe3Shinowa) == 0x42C);

void load_shinowa_mirage_resources(void);

#endif
