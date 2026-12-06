#ifndef PSO_ENEMY_STELTH_TOBJENEME3STELTH_H
#define PSO_ENEMY_STELTH_TOBJENEME3STELTH_H

#include "types.h"
#include <stddef.h>
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/TObjEnemyColorFade.h"

// One variant's row of the parameter table TLobby hands load_shared_resources.
struct StelthBehaviorParams {
    f32 walk_speed; // state_chase_target's move speed (walk motion)
    u8 pad_04[0x4];
    f32 sword_lunge_speed;   // state_sword moves this far a frame over frames 0..5
    f32 sword_motion_speed;  // animation descriptor 7 (sword) speed
    f32 damage_motion_speed; // animation descriptor 4 (damage) speed
    f32 support_tech_chance; // a technique roll above this casts Barta instead
    s32 support_tech_level;  // Resta, Shifta and Deband
    s32 cast_duration;       // frames state_cast_technique runs
    s32 sword_hold_frames;   // frames state_sword holds frame 25
    s32 attack_tech_level;   // Rafoie and Gifoie
};

// The mode numbers, named after their handlers in dispatch_action.
enum TObjEneMe3Stelth_mode {
    STELTH_MODE_RESET = 0,
    STELTH_MODE_FADE_IN = 1,
    STELTH_MODE_CHASE = 2,
    STELTH_MODE_AMBUSH = 3,
    STELTH_MODE_REVEAL = 4,
    STELTH_MODE_APPEAR = 5,
    STELTH_MODE_CHASE_TARGET = 6,
    STELTH_MODE_F_ATTACK = 7,
    STELTH_MODE_SWORD = 8,
    STELTH_MODE_BACKSTEP = 9,
    STELTH_MODE_VANISH = 10,
    STELTH_MODE_CAST_TECHNIQUE = 11,
    STELTH_MODE_WARP = 12,
    STELTH_MODE_WAIT = 13,
    STELTH_MODE_KNOCKBACK = 14,
    STELTH_MODE_DEATH = 15,
    STELTH_MODE_CAST_BARTA = 16,
    STELTH_MODE_STEALTH_ON = 17,
    STELTH_MODE_STEALTH_OFF = 18,
};

// The steps (state_step) of the handlers that run in several steps.
enum TObjEneMe3Stelth_appear_step {
    STELTH_APPEAR_STEP_START = 0,
    STELTH_APPEAR_STEP_FALL = 1,
    STELTH_APPEAR_STEP_LAND = 2,
    STELTH_APPEAR_STEP_DONE = 3,
};

enum TObjEneMe3Stelth_f_attack_step {
    STELTH_F_ATTACK_STEP_BLEND_IN = 0,
    STELTH_F_ATTACK_STEP_TURN = 1,
    STELTH_F_ATTACK_STEP_CHECK_PATH = 2,
    STELTH_F_ATTACK_STEP_LEAP = 3,
    STELTH_F_ATTACK_STEP_LAND = 4,
    STELTH_F_ATTACK_STEP_CANCEL = 5, // the leap is called off (blocked path, no ground there)
};

enum TObjEneMe3Stelth_sword_step {
    STELTH_SWORD_STEP_SWING = 0,
    STELTH_SWORD_STEP_HOLD = 1,
};

enum TObjEneMe3Stelth_backstep_step {
    STELTH_BACKSTEP_STEP_TURN = 0,
    STELTH_BACKSTEP_STEP_JUMP = 1,
    STELTH_BACKSTEP_STEP_LAND = 2,
    STELTH_BACKSTEP_STEP_DONE = 3,
};

enum TObjEneMe3Stelth_cast_technique_step {
    STELTH_CAST_TECHNIQUE_STEP_CAST = 0,
    STELTH_CAST_TECHNIQUE_STEP_WAIT = 1,
    STELTH_CAST_TECHNIQUE_STEP_SUPPORT = 2, // Shifta, then Deband
};

enum TObjEneMe3Stelth_vanish_step {
    STELTH_VANISH_STEP_MOTION_UNUSED = 0,
    STELTH_VANISH_STEP_FADE_OUT = 1,
    STELTH_VANISH_STEP_DONE = 2,
};

enum TObjEneMe3Stelth_death_step {
    STELTH_DEATH_STEP_FALL_DOWN = 0,
    STELTH_DEATH_STEP_DELAY = 1,
    STELTH_DEATH_STEP_DESTROY = 2,
};

enum TObjEneMe3Stelth_warp_step {
    STELTH_WARP_STEP_MOTION = 0,
    STELTH_WARP_STEP_FADE_OUT = 1,
    STELTH_WARP_STEP_DONE = 2,
};

enum TObjEneMe3Stelth_stealth_on_step {
    STELTH_STEALTH_ON_STEP_START = 0,
    STELTH_STEALTH_ON_STEP_FADE = 1,
    STELTH_STEALTH_ON_STEP_FADED = 2,
    STELTH_STEALTH_ON_STEP_DONE = 3,
};

enum TObjEneMe3Stelth_stealth_off_step {
    STELTH_STEALTH_OFF_STEP_START = 0,
    STELTH_STEALTH_OFF_STEP_FADE = 1,
    STELTH_STEALTH_OFF_STEP_FADED = 2,
    STELTH_STEALTH_OFF_STEP_DONE = 3,
};

enum TObjEneMe3Stelth_cast_barta_step {
    STELTH_CAST_BARTA_STEP_AIM = 0,
    STELTH_CAST_BARTA_STEP_CAST = 1,
    STELTH_CAST_BARTA_STEP_WAIT = 2,
    STELTH_CAST_BARTA_STEP_DONE = 3,
};

struct TObjEneMe3Stelth : public TObjEneDD_ST {
    TObjEneMe3Stelth(TObject *parent);
    virtual ~TObjEneMe3Stelth();
    virtual s32 acquire_target(f32);
    virtual f32 receive_direct_attack(TObjBase *source, DirectAttackPayload payload, CollisionBody *collider,
                                      s32 technique, s32 flags);
    virtual void dispatch_action(u32 state, s32 reason);
    virtual void update_body_colliders();
    virtual void set_intangible();
    virtual void clear_intangible();
    virtual void check_collisions();
    virtual void attack_and_unequip();
    virtual s32 check_target_in_range();
    virtual void select_next_attack_state();
    virtual void update_player_state_default();
    virtual s32 apply_fade_if_flag_4();
    virtual s32 clear_fade_if_flag_4();
    virtual void on_target_lost();
    virtual void apply_effect_pair();
    // STELTH_MODE_RESET (the ctor enters it, state_vanish ends in it): back at home_position, intangible,
    // then fade_in or ambush after 5 steps (fade_in_start).
    virtual void state_reset(s32);
    virtual void setup_move();
    virtual void draw_with_debug_info();
    void copy_pos_with_height_offset();
    void setup_move_bounds();
    f32 get_node_world_y();
    s32 test_body_collision(s32, f32);
    // starts_stealthed: parameters[0] < 2. is_alternate_variant: texture_variant >= 1 (alternate
    // texture list, knocks the weapon off, casts Barta); init_variant applies it.
    s32 starts_stealthed();
    s32 is_angle_in_range();
    s32 is_alternate_variant();
    void init_variant();
    void state_fade_in(s32);
    void run_death_reaction();
    void run_hit_reaction();
    void run_miss_reaction();
    void refresh_target();
    void render();
    void run_task();
    // TObjEneDD fields its header does not declare yet (TObjEneBm5Wolf declares the same ones).
    s32 stealthed;
    s32 fade_in_start; // parameters[0] 0 or 2: RESET leads to FADE_IN (wait motion), else to ambush (t_wait)
    s32 variant_index;
    s32 behavior_flags;
    f32 body_y;
    f32 body_offset_y;
    f32 technique_chance;
    f32 stealth_on_chance;
    f32 stealth_off_chance;
    f32 warp_chance;
    s32 material_color;
    s32 attack_count;    // attacks since the last wait or backstep; at 2 select_next_attack_state backsteps
    s32 texture_variant; // the set data variant; 1 and up use the alternate texture list
    s16 saved_evp;       // evp at construction
    u8 pad_3f6[0x2];
    Vec hand_position; // the target player's hand joint when its weapon is knocked off; the particle spot
    TObjEnemyColorFade fade;
    s32 projection_scroll; // render adds 0x222 a frame; stelth_projection_texture_handle
    s32 state_step;
    s32 state_timer;
    s32 backstep_angle; // state_backstep faces this (towards the target) while it backs away
    f32 move_speed;     // the current state's move (or fall) speed
    // Per-state scratch values; only [0] is used: the facing cosine towards the target
    // (state_chase, state_chase_target, then is_in_sword_range), the last node height
    // (state_appear) and the lunge speed (state_sword).
    f32 state_values[4];
    TObject *owned_objects[2]; // never set here; the dtor queues them for destruction
    s32 try_spawn_ground_effect(const Vec *origin);
    void play_hit_effect();
    void spawn_ground_effect_on_frame_23();
    static void add_instance(NJS_OBJECT *node);
    void update_distance_state();
    static void set_slot_min_clamped_value(s32 index, f32 speed);
    static void free_shared_resources();
    static void *create_real(EnemyPlacement *set_data);
    static void load_shared_resources();
    // dispatch_action's state handlers; same slots and names as the TObjEneMe3SinowZoa
    // twin (see its header for the motion and transition evidence).
    void state_death(s32 reason);
    void state_cast_technique(s32 reason);
    void state_chase_target(s32 mode);
    void state_appear(s32 reason);
    void state_reveal(s32 reason);
    void state_chase(s32 mode);
    void create_resta_effect();
    void state_backstep(s32 reason);
    void state_stealth_on(s32 mode);
    void state_wait(s32 mode);
    // Ground effects on motion frames 12 and 28 (state_chase_target, state_sword).
    void spawn_footstep_effects();
    s32 check_move_collision(Vec *pos);
    void state_cast_barta(s32 reason);
    void state_stealth_off(s32 reason);
    void state_warp(s32 reason);
    void state_knockback(s32 reason);
    void state_sword(s32 reason);
    void state_f_attack(s32 reason);
    void state_ambush(s32 reason);
    // The target is within 20 in height, 25 away and in front: state_chase_target goes to state_sword.
    s32 is_in_sword_range(f32);
    void state_vanish(s32 reason);
    void draw_model();
};

LAYOUT_ASSERT(TObjEneMe3StelthFadeOffset, offsetof(TObjEneMe3Stelth, fade) == 0x404);
LAYOUT_ASSERT(TObjEneMe3Stelth_size, sizeof(TObjEneMe3Stelth) == 0x44C);

#endif
