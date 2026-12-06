#ifndef PSO_ENEMY_SINOWZOA_TOBJENEME3SINOWZOA_H
#define PSO_ENEMY_SINOWZOA_TOBJENEME3SINOWZOA_H

#include "types.h"
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include <stddef.h>

// Per-kind parameter block from dispatch_shared_handler_a, one for each of
// the two Sinow Zoa kinds (load_resources).
struct TObjEneMe3SinowZoaParams {
    f32 walk_speed; // state_chase_target's move speed (walk motion)
    u8 pad_04[0x4];
    f32 sword_lunge_speed;   // state_sword moves this far a frame over frames 0..5
    f32 sword_motion_speed;  // animation descriptor 7 (sword) speed
    f32 damage_motion_speed; // animation descriptor 4 (damage) speed
    f32 support_tech_chance; // a technique roll above this casts Barta instead
    s32 support_tech_level;  // level of the techniques cast_technique casts
    s32 cast_duration;       // frames state_cast_technique runs
    s32 sword_hold_frames;   // frames state_sword holds frame 25
    s32 attack_tech_level;   // level of its Gibarta
};

// The mode numbers, named after their handlers in dispatch_action.
enum TObjEneMe3SinowZoa_mode {
    SINOW_ZOA_MODE_RESET = 0,
    SINOW_ZOA_MODE_FADE_IN = 1,
    SINOW_ZOA_MODE_CHASE = 2,
    SINOW_ZOA_MODE_AMBUSH = 3,
    SINOW_ZOA_MODE_REVEAL = 4,
    SINOW_ZOA_MODE_APPEAR = 5,
    SINOW_ZOA_MODE_CHASE_TARGET = 6,
    SINOW_ZOA_MODE_F_ATTACK = 7,
    SINOW_ZOA_MODE_SWORD = 8,
    SINOW_ZOA_MODE_BACKSTEP = 9,
    SINOW_ZOA_MODE_VANISH = 10,
    SINOW_ZOA_MODE_CAST_TECHNIQUE = 11,
    SINOW_ZOA_MODE_WARP = 12,
    SINOW_ZOA_MODE_WAIT = 13,
    SINOW_ZOA_MODE_KNOCKBACK = 14,
    SINOW_ZOA_MODE_DEATH = 15,
    SINOW_ZOA_MODE_CAST_BARTA = 16,
    SINOW_ZOA_MODE_STEALTH_ON = 17,
    SINOW_ZOA_MODE_STEALTH_OFF = 18,
};

// The steps (state_step) of the handlers that run in several steps.
enum TObjEneMe3SinowZoa_appear_step {
    SINOW_ZOA_APPEAR_STEP_START = 0,
    SINOW_ZOA_APPEAR_STEP_FALL = 1,
    SINOW_ZOA_APPEAR_STEP_LAND = 2,
    SINOW_ZOA_APPEAR_STEP_DONE = 3,
};

enum TObjEneMe3SinowZoa_f_attack_step {
    SINOW_ZOA_F_ATTACK_STEP_BLEND_IN = 0,
    SINOW_ZOA_F_ATTACK_STEP_TURN = 1,
    SINOW_ZOA_F_ATTACK_STEP_CHECK_PATH = 2,
    SINOW_ZOA_F_ATTACK_STEP_UNSTEALTH = 3,
    SINOW_ZOA_F_ATTACK_STEP_LEAP = 4,
    SINOW_ZOA_F_ATTACK_STEP_RESTEALTH = 5,
    SINOW_ZOA_F_ATTACK_STEP_LAND = 6,
    SINOW_ZOA_F_ATTACK_STEP_CANCEL = 7, // the leap is called off (blocked path, no ground there)
};

enum TObjEneMe3SinowZoa_sword_step {
    SINOW_ZOA_SWORD_STEP_UNSTEALTH = 0,
    SINOW_ZOA_SWORD_STEP_SWING = 1,
    SINOW_ZOA_SWORD_STEP_HOLD = 2,
    SINOW_ZOA_SWORD_STEP_RESTEALTH = 3,
    SINOW_ZOA_SWORD_STEP_DONE = 4,
};

enum TObjEneMe3SinowZoa_backstep_step {
    SINOW_ZOA_BACKSTEP_STEP_TURN = 0,
    SINOW_ZOA_BACKSTEP_STEP_JUMP = 1,
    SINOW_ZOA_BACKSTEP_STEP_LAND = 2,
    SINOW_ZOA_BACKSTEP_STEP_DONE = 3,
};

enum TObjEneMe3SinowZoa_cast_technique_step {
    SINOW_ZOA_CAST_TECHNIQUE_STEP_UNSTEALTH = 0,
    SINOW_ZOA_CAST_TECHNIQUE_STEP_CAST = 1,
    SINOW_ZOA_CAST_TECHNIQUE_STEP_WAIT = 2,
    SINOW_ZOA_CAST_TECHNIQUE_STEP_SUPPORT = 3, // Shifta, then Deband
    SINOW_ZOA_CAST_TECHNIQUE_STEP_RESTEALTH = 4,
};

enum TObjEneMe3SinowZoa_vanish_step {
    SINOW_ZOA_VANISH_STEP_MOTION_UNUSED = 0,
    SINOW_ZOA_VANISH_STEP_FADE_OUT = 1,
    SINOW_ZOA_VANISH_STEP_DONE = 2,
};

enum TObjEneMe3SinowZoa_death_step {
    SINOW_ZOA_DEATH_STEP_FALL_DOWN = 0,
    SINOW_ZOA_DEATH_STEP_DELAY = 1,
    SINOW_ZOA_DEATH_STEP_DESTROY = 2,
};

enum TObjEneMe3SinowZoa_warp_step {
    SINOW_ZOA_WARP_STEP_MOTION = 0,
    SINOW_ZOA_WARP_STEP_FADE_OUT = 1,
    SINOW_ZOA_WARP_STEP_DONE = 2,
};

enum TObjEneMe3SinowZoa_cast_barta_step {
    SINOW_ZOA_CAST_BARTA_STEP_AIM = 0,
    SINOW_ZOA_CAST_BARTA_STEP_UNSTEALTH = 1,
    SINOW_ZOA_CAST_BARTA_STEP_CAST = 2,
    SINOW_ZOA_CAST_BARTA_STEP_WAIT = 3,
    SINOW_ZOA_CAST_BARTA_STEP_RESTEALTH = 4,
    SINOW_ZOA_CAST_BARTA_STEP_DONE = 5,
};

enum TObjEneMe3SinowZoa_stealth_on_step {
    SINOW_ZOA_STEALTH_ON_STEP_MOTION = 0,
    SINOW_ZOA_STEALTH_ON_STEP_FADE_OUT = 1,
};

enum TObjEneMe3SinowZoa_stealth_off_step {
    SINOW_ZOA_STEALTH_OFF_STEP_MOTION = 0,
    SINOW_ZOA_STEALTH_OFF_STEP_FADE_IN = 1,
};

struct TObjEneMe3SinowZoa : public TObjEneDD_ST {
    TObjEneMe3SinowZoa(TObject *parent);
    virtual ~TObjEneMe3SinowZoa();
    virtual f32 receive_direct_attack(TObjBase *source, DirectAttackPayload payload, CollisionBody *collider, s32, s32);
    virtual s32 acquire_target(f32);
    virtual void dispatch_action(u32 state, s32 reason);
    // run_task: material fade toward visible while it is shocked or frozen, else toward the stealth state
    void update_stealth_fade();
    void state_fade_in(s32);
    virtual void run_task();
    virtual void render();
    s32 check_body_collision_at(s32 angle, f32 distance);
    // starts_stealthed: parameters[0] < 2. is_alternate_variant: texture_variant >= 1 (alternate
    // texture list, knocks the weapon off, casts Barta); init_variant applies it.
    s32 starts_stealthed();
    s32 is_outside_visible_range();
    s32 is_alternate_variant();
    void init_variant();
    s32 render_model_if_visible();
    virtual void update_body_colliders();
    virtual void set_intangible();
    virtual void clear_intangible();
    virtual void check_collisions();
    virtual void attack_and_unequip();
    virtual s32 is_target_in_range();
    virtual void select_next_attack_state();
    virtual void update_player_state_default();
    virtual s32 try_run_effect_m6();
    virtual s32 try_run_effect_m7();
    virtual void on_target_lost();
    virtual void apply_effect_pair();
    // SINOW_ZOA_MODE_RESET (the ctor enters it, state_vanish ends in it): back at home_position, intangible,
    // then fade_in or ambush after 5 steps (fade_in_start).
    virtual void state_reset(s32 mode);
    virtual void setup_move();
    virtual void render_demo();
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    void refresh_target();
    s32 stealthed;
    s32 fade_in_start; // parameters[0] 0 or 2: RESET leads to FADE_IN (wait motion), else to ambush (t_wait)
    s32 kind_index;
    s32 behavior_flags;
    s32 floor_flags; // check_floor_contact: the floor's contact flags (0x4000 reflective)
    Vec floor_point; // the reflective floor's contact point (else position): push_reflection_matrix
    f32 body_y;
    f32 body_offset_y;
    // The debug overlay labels these "TECNIQ ATTACK % (+0.4f)", "STELTH ON % (+0.3f)",
    // "STELTH OFF % (+0.1f)" and "WARP % (+0.5f)": setup_move_bounds adds those bases.
    f32 technique_chance;
    f32 stealth_on_chance;
    f32 stealth_off_chance;
    f32 warp_chance;
    u32 material_color;
    s32 attack_count;    // attacks since the last wait or backstep; at 2 select_next_attack_state backsteps
    s32 texture_variant; // the set data variant; 1 and up use the alternate texture list
    s16 saved_evp;       // evp at construction
    u8 pad_406[0x2];
    Vec hand_position; // the target player's hand joint when its weapon is knocked off; the particle spot
    TObjEnemyColorFade fade;
    u8 pad_430[0x4];
    s32 state_step;
    s32 state_timer;
    s32 backstep_angle; // state_backstep faces this (towards the target) while it backs away
    f32 move_speed;     // the current state's move (or fall) speed
    // Per-state scratch values; only [0] is used: the facing cosine towards the target
    // (state_chase, state_chase_target, then is_in_sword_range), the last node height
    // (state_appear) and the lunge speed (state_sword).
    f32 state_values[4];
    TObject *owned_objects[2]; // never set here; the dtor queues them for destruction
    // dispatch_action's state handlers (TObjEneMe3SinowZoa_mode), named after the motion each requests (the
    // motion names of bm_ene_me3_shinowa_zoa_motion_names): ambush plays t_wait, then REVEAL; reveal ramps the
    // material alpha up once a target is near, then APPEAR; vanish fades out, back to RESET at home; warp moves
    // next to the target.
    // TObjEneMe3Stelth uses the same names for the same slots.
    void state_knockback(s32 mode);
    void state_wait(s32 mode);
    void state_chase_target(s32 mode);
    void state_reveal(s32 mode);
    void state_chase(s32 mode);
    void update_distance_state();
    f32 get_node_height();
    void setup_move_bounds();
    void copy_pos_with_height_offset();
    s32 check_floor_contact(const Vec *origin);
    void check_and_notify();
    static void set_entry_value_clamped(s32 index, f32 speed);
    // load_resources (inferred): the floor resource loader paired with free_resources
    // in floor_resource_callbacks.
    static void load_resources();
    static void free_resources();
    // The enemy factory entry: builds the real Sinow Zoa for a set entry.
    static void *create_real(EnemyPlacement *set_data);
    // Ground effects on motion frames 12 and 28 (state_chase_target, state_sword).
    void spawn_footstep_effects();
    void spawn_ground_effect_on_frame_23();
    // Turns toward destination from the raised body center; returns the turn step.
    s32 approach_destination();
    // Moves toward a reachable destination, else turns toward it (diff gets the direction).
    s32 seek_destination(Vec *diff);
    void state_cast_barta(s32 mode);
    void state_stealth_off(s32 mode);
    void state_stealth_on(s32 mode);
    void state_warp(s32 mode);
    void state_death(s32 mode);
    void state_vanish(s32 mode);
    void state_cast_technique(s32 mode);
    void state_backstep(s32 mode);
    void state_sword(s32 mode);
    void state_f_attack(s32 mode);
    void state_appear(s32 mode);
    void state_ambush(s32 mode);
    // The target is within 20 in height, 25 away and in front: state_chase_target goes to state_sword.
    s32 is_in_sword_range(f32);
    s32 check_move_collision(const Vec *pos);
    void cast_technique();
};

LAYOUT_ASSERT(TObjEneMe3SinowZoa_m_3c0_offset, offsetof(TObjEneMe3SinowZoa, stealthed) == 0x3C0);
LAYOUT_ASSERT(TObjEneMe3SinowZoa_fade_offset, offsetof(TObjEneMe3SinowZoa, fade) == 0x414);
LAYOUT_ASSERT(TObjEneMe3SinowZoa_size, sizeof(TObjEneMe3SinowZoa) == 0x45C);

#endif
