#ifndef PSO_ENEMY_GEE_TOBJENEME1GEE_H
#define PSO_ENEMY_GEE_TOBJENEME1GEE_H

#include "types.h"

struct NJS_OBJECT;
#include "pso/enemy/dd/TObjEneDD_ST.h"
#include "pso/enemy/TAppearAlpha.h"
#include "pso/system/NinjaTypes.h"
#include <dolphin/mtx.h>

struct BmlResource;
class TParticleCtrl;

// The kind's parameter block (kind_params, from get_battle_movement_params); the field layout is
// shared with TObjEneMe1CanadinParams.
struct TObjEneMe1GeeParams {
    f32 melee_speed;  // chase step of the melee attack
    f32 ranged_power; // power of the needle (the Canadin twin: of the discharge)
    u8 pad_8[0x10];
    s32 aim_time; // ranged attack: frames the aim tracks the target
    u8 pad_1c[0x4];
    s32 shot_interval;    // ranged attack: frames after a shot before the next aim
    s32 shots_per_attack; // ranged attack: shots before the attack ends
    s32 hurt_wait_time;   // hurt state: frames of the last stage
    s32 group_size;       // members per attack group (spawn_members, remove_member)
};

struct TObjEneMe1Gee : public TObjEneDD_ST {
    // fade_mode: what update_fade_sequence does to core_color (as TObjEneMe1Canadin::fade_mode_id).
    enum fade_mode_id {
        FADE_NONE = 0,
        FADE_OUT = 1,      // alpha down to 0
        FADE_IN = 2,       // alpha up to 1
        FADE_SEQUENCE = 3, // steps through fade_sequence's row (start_fade_sequence)
    };

    // The state numbers, named after their handlers in dispatch_action.
    enum state_id {
        STATE_SPAWN = 0,
        STATE_APPEAR = 1,
        STATE_HIGH_APPEAR = 2,
        STATE_HOVER = 3,
        STATE_ACTIVATE = 4,
        STATE_RISE = 5,
        STATE_FORMATION = 6,
        STATE_RANGED_ATTACK = 7,
        STATE_MELEE_ATTACK = 8,
        STATE_ORBIT = 9,
        STATE_REGROUP = 10,
        // No handler; the render skips the model in it, as in TObjEneMe1Canadin's STATE_SELF_DESTRUCT.
        STATE_SELF_DESTRUCT = 11,
        STATE_VANISH = 12,
        STATE_HURT = 13,
        STATE_DEAD = 14,
        STATE_RETURN_HOME = 15,
        STATE_MOTION_TEST = 17,
        STATE_MOVE_FORWARD = 18,
    };

    // The stages (stage) of the handlers that run in several stages.
    enum high_appear_stage_id {
        HIGH_APPEAR_STAGE_FADE_IN = 0,
        HIGH_APPEAR_STAGE_CLIMB = 1,
    };

    enum activate_stage_id {
        ACTIVATE_STAGE_DELAY = 0,
        ACTIVATE_STAGE_FADE_IN = 1,
        ACTIVATE_STAGE_UNUSED = 2,
        ACTIVATE_STAGE_DONE = 3,
    };

    enum formation_stage_id {
        FORMATION_STAGE_WAIT = 0,
        FORMATION_STAGE_FADE = 1,
        FORMATION_STAGE_HOVER = 2,
        FORMATION_STAGE_DONE = 3,
    };

    enum ranged_attack_stage_id {
        RANGED_ATTACK_STAGE_APPROACH = 1,
        RANGED_ATTACK_STAGE_START_AIM = 2,
        RANGED_ATTACK_STAGE_AIM = 3,
        RANGED_ATTACK_STAGE_SHOOT = 4,
        RANGED_ATTACK_STAGE_WAIT = 5, // shot_interval frames between needles
        RANGED_ATTACK_STAGE_DONE = 6,
    };

    enum melee_attack_stage_id {
        MELEE_ATTACK_STAGE_WAIT = 0,
        MELEE_ATTACK_STAGE_DASH = 1,
        MELEE_ATTACK_STAGE_APPROACH = 2,
        MELEE_ATTACK_STAGE_START_STRIKE = 3,
        MELEE_ATTACK_STAGE_STRIKE = 4,
        MELEE_ATTACK_STAGE_DONE = 5,
    };

    enum orbit_stage_id {
        ORBIT_STAGE_WAIT = 0,
        ORBIT_STAGE_CIRCLE = 1,
    };

    enum return_home_stage_id {
        RETURN_HOME_STAGE_WAIT = 0,
        RETURN_HOME_STAGE_RETURN = 1,
        RETURN_HOME_STAGE_DONE = 2,
    };

    // The hurt state keeps its stage in stage_timer (stage counts the frames of the last one).
    enum hurt_stage_id {
        HURT_STAGE_DROP = 0,  // hit while more than 5 above its hover height: falls
        HURT_STAGE_BRAKE = 1, // slows down and settles at the hover height
        HURT_STAGE_WAIT = 2,  // stage counts hurt_wait_time frames
        HURT_STAGE_DONE = 3,  // on to next_mode
    };

    TObjEneMe1Gee(TObject *parent, TObjEneMe1Gee *leader, Vec *pos, u16 id, s32 index);
    TObjEneMe1Gee(TObject *parent, EnemyPlacement *set_data, s32 kind);
    virtual ~TObjEneMe1Gee();
    virtual s32 acquire_target(f32);
    virtual void dispatch_action(u32 state, s32 reason);
    void init_state();
    virtual void update_body_colliders();
    virtual CsnHit *move_xz_on_ground(Vec *);
    virtual void check_collisions();
    virtual void select_next_attack_state();
    virtual void select_model();
    virtual void spawn_members();
    virtual s32 check_retreat_trigger();
    virtual int has_no_members();
    virtual void state_activate(s32);
    virtual void state_rise(s32);
    virtual void state_dead(s32);
    virtual void apply_model_color();
    virtual void run_demo_task();
    virtual void render_demo();
    virtual int can_member_attack_target(TObjAction *target);
    virtual void remove_member(TObjEneMe1Gee *member);
    virtual void refresh_target();
    virtual void run_death_reaction();
    virtual void run_hit_reaction();
    virtual void run_miss_reaction();
    void copy_pos();
    void apply_parameters();
    void approach_hover_y(f32 height);
    void hover_toward(f32 height);
    void update_hover_height();
    void update_upper_hover_height();
    void update_fade_sequence();
    void update_packed_color();
    void set_core_color(const NJS_ARGB *color);
    void start_fade_sequence(s32 sequence);
    void set_low_appear();
    void set_high_appear();
    void set_in_fighter();
    void set_out_fighter();
    void start_formation();
    void state_spawn(s32);
    void render();
    void run_task();

    // Bits of status_flags.
    enum status_flag_id {
        STATUS_ACTIVATION_ORDERED = 0x1, // order_activation
        STATUS_FORMATION_ORDERED = 0x2,  // start_formation
        STATUS_ATTACK_ORDERED = 0x4,     // order_attack
        STATUS_WAVE_RETURNED = 0x8,      // report_wave_returned, on the leader
        STATUS_RELEASE_REQUESTED =
            0x10,                     // leader: half the members are gone; update_formation_state signals the release
        STATUS_VANISH_ORDERED = 0x40, // order_vanish
        STATUS_IN_FIGHTER = 0x100,    // set_in_fighter
        STATUS_OUT_FIGHTER = 0x200,   // set_out_fighter
        STATUS_ACTIVATED = 0x8000,    // the appear fade has finished
        STATUS_ATTACKING = 0x40000,   // set by the attack states
        STATUS_AT_HOVER_HEIGHT = 0x80000, // approach_hover_y / climb_hover_y reached the height
        STATUS_ALONE = 0x100000,          // orbits alone, no regroup
        STATUS_NOT_DRAWN = 0x400000,      // render uses view detail 0: before the appear fade and once dead
        STATUS_OVER_GROUND = 0x1000000,   // move_xz_on_ground found ground below
        STATUS_LOW_APPEAR = 0x2000000,    // set_low_appear
        STATUS_HIGH_APPEAR = 0x4000000,   // set_high_appear
    };

    TObjEneMe1Gee *leader;
    s32 kind;
    s32 status_flags;
    TAppearAlpha fade;
    f32 upper_hover_height;
    f32 hover_height;
    f32 random_hover_height;
    f32 hover_offset;
    f32 hover_y;
    f32 needle_speed; // 6 + parameters[3] ("NEEDLE SPEED(+6.f ...)" in render_demo)
    f32 appear_speed; // 1 + parameters[2] ("APPEAR SPEED(+1.f ...)"), the climb step
    s32 attack_delay;
    s32 attack_count;
    s32 pad_40c;
    s32 alt_model_color;
    Vec node_points[2];
    TObjEneMe1GeeParams *kind_params;
    s32 attack_pattern;
    s32 stage;
    s32 stage_timer;
    s32 stage_counter;
    s32 pad_440;
    s32 orbit_angle_step;
    // Scratch of the attack states, shared with the TObjEneMe1Canadin twin at the same place.
    f32 work_speed;        // melee: approach step; orbit: climb step; hurt: fall speed; move forward: x step
    f32 orbit_radius;      // orbit: radius; melee: climb step; hurt: fall acceleration; move forward: z step
    f32 orbit_radius_step; // orbit: radius step towards 70
    Vec work_point;        // ranged attack: aim point; orbit: direction from the target
    TObject *eff_line;
    TParticleCtrl *particle_emitter;
    NJS_ARGB core_color;
    s32 core_color_packed;
    fade_mode_id fade_mode;
    s32 fade_sequence;
    s32 fade_step_timer;
    s32 fade_cursor;
    u16 leader_id;
    u8 pad_48e[0x2];
    static void load_resources();
    static void advance_camera_ctrl_step(NJS_OBJECT *);
    void state_move_forward(s32 msg);
    void state_motion_test(s32 msg);
    void state_return_home(s32 mode);
    void state_formation(s32 msg);
    void state_hover(s32 mode);
    void state_appear(s32 msg);
    void order_vanish();
    void report_wave_returned();
    void wake_leader();
    s32 handle_message(s32 id);
    s32 check_death_trigger();
    s32 check_can_attack();
    void update_angle();
    void climb_to_hover_height();
    void approach_upper_hover_height();
    static void free_globals();
    static TObjEneMe1Gee *create(TObjEneMe1Gee *leader, Vec *pos, u16 id, s32 index);
    static TObjEnemy *create(EnemyPlacement *set_data);
    void order_attack();
    void order_activation(TObjAction *target, s32 delay);
    void update();
    void state_vanish(s32 mode);
    // Entered by run_hit_reaction; back to next_mode once the damage motion ends.
    void hurt_state(s32 mode);
    void state_regroup(s32 mode);
    void state_orbit(s32 mode);
    void state_melee_attack(s32 mode);
    void state_ranged_attack(s32 mode);
    void state_high_appear(s32 mode);
    // STATUS_ALONE | STATUS_ATTACK_ORDERED; the leader sends it to every member when
    // its formation_state reaches TObjEneMe1GeeLeader::FORMATION_STATE_RELEASED (name inferred)
    void release_from_formation();
    void order_activation_now();
    // current_target while STATUS_ATTACKING is on, else NULL; the leader counts members on its target (name inferred)
    TObjAction *get_attacking_target();
    s32 has_status_flag(s32 mask);
    int is_activated();
    void play_high_appear_sound(); // persistent sound 0x3BC16 each frame of the high appear climb (name inferred)
    s32 is_hover_low();            // hover_offset < 20; gates the melee contact checks (name inferred)
    s32 find_attack_target(f32 *out, f32 range);
    // bodies->flags COLLISION_BODY_IGNORE_PLAYER | COLLISION_BODY_IGNORE_ENEMY, set for the 4-frame dash of
    // state_melee_attack and cleared after it (names inferred)
    void clear_melee_body_flags();
    void set_melee_body_flags();
    void climb_toward(f32 height);
    void climb_hover_y(f32 height);
    void calc_position(Vec *out);
    static BmlResource *get_resource_bundle(); // returns me1_gee_resource_bundle
};

// Battle-param row ids of the three kinds (GeeData), read by load_resources through get_battle_*_params.
extern const u32 gee_stats_param_ids[3];
extern const u32 gee_attack_param_ids[3];
extern const u32 gee_resistance_param_ids[3];
extern const u32 gee_movement_param_ids[3];

LAYOUT_ASSERT(TObjEneMe1Gee_size, sizeof(TObjEneMe1Gee) == 0x490);
#endif
