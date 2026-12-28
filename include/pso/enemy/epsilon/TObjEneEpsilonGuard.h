#ifndef PSO_ENEMY_EPSILON_TOBJENEEPSILONGUARD_H
#define PSO_ENEMY_EPSILON_TOBJENEEPSILONGUARD_H

#include "types.h"

struct NJS_OBJECT;
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/enemy/TAppearAlpha.h"
#include "pso/system/NinjaTypes.h"
#include <dolphin/mtx/GeoTypes.h>

class TFontSmallTask;
class TParticleCtrl;
class TObjEneEpsilonBody;

// The guard's tuning values (epsilon_guard_movement_params, get_battle_movement_params(36)).
struct TObjEneEpsilonGuardParams {
    f32 orbit_radius;   // around the body (set_orbit_destination)
    f32 move_out_speed; // state_move_out walks away from the body at this speed until orbit_radius + it
    f32 orbit_speed;    // distance per frame along the orbit (state_orbit)
    f32 attack_power;   // power of update_effect_attack's direct attack
    u8 pad_10[0x8];
    s32 attack_hold_frames; // frames update_effect_attack holds the full-size effect
};

struct TObjEneEpsilonGuard : public TObjEneEpsilon {
    // The mode numbers, by what their handler in dispatch_action does.
    enum state_id {
        STATE_FOLLOW_BODY = 0, // handle_event: intangible, keeps the follows-the-body flag set
        STATE_MOVE_OUT = 1,    // state_move_out
        STATE_ORBIT = 2,       // state_orbit
        STATE_FADE_OUT = 3,    // state_fade_out
        STATE_BREAK = 4,       // handle_break_state
        STATE_DESTROY = 5,     // handle_message: queue_destruction
    };

    // The steps (state_step) of state_orbit.
    enum orbit_step_id {
        ORBIT_STEP_START = 0,  // picks the orbit direction
        ORBIT_STEP_ORBIT = 1,  // circles the body
        ORBIT_STEP_PAUSED = 2, // while the body pauses the orbit
    };

    // effect_step: update_effect_attack's steps.
    enum effect_step_id {
        EFFECT_STEP_START = 0,  // creates the emitter
        EFFECT_STEP_GROW = 1,   // the effect grows to full size
        EFFECT_STEP_HOLD = 2,   // attack_hold_frames
        EFFECT_STEP_SHRINK = 3, // the effect shrinks away
    };

    TObjEneEpsilonGuard(TObject *parent, TObjEneEpsilonBody *body, s32 entity_id, s32 set_index, const Vec *pos,
                        s32 angle);
    virtual ~TObjEneEpsilonGuard();
    s32 is_blocked_by_player();
    s32 is_following_body();
    void request_orbit();
    void state_fade_out(s32 msg);
    void state_move_out(s32 msg);
    void calc_joint_position(Vec *out, s32 joint); // world position of joint's origin
    void update_guard_state();
    void update_effect_attack();
    void handle_event(s32);
    void render_guard_effect();
    virtual void update_body_colliders();
    virtual void check_collisions();
    virtual f32 receive_physical_attack(TObjAction *, f32);
    virtual f32 receive_direct_attack(TObjBase *, DirectAttackPayload, CollisionBody *, s32, s32);
    virtual f32 receive_weapon_special_attack(TObjAction *, CollisionBody *);
    virtual void run_death_reaction();
    virtual void run_hit_reaction();
    virtual void run_miss_reaction();
    virtual void refresh_target();
    virtual void render();
    virtual void run_task();
    virtual void dispatch_action(u32 state, s32 msg);
    // sub-step of the current state (orbit_step_id in the orbit; 1 once the break is done)
    s32 state_step;
    s32 break_timer;            // frames counted in the break state
    s32 orbit_angle;            // angle around the body handed to set_orbit_destination
    s32 orbit_angle_step;       // added to orbit_angle each frame (state_orbit)
    TParticleCtrl *emitter;     // queued for destruction with the guard
    NJS_OBJECT *effect_model;   // BML model 3, drawn by render_guard_effect
    NJS_MOTION *effect_motion;  // BML motion 3
    effect_step_id effect_step; // sub-step of update_effect_attack (grow, hold, shrink)
    s32 effect_timer;           // frames the effect is held (update_effect_attack)
    f32 effect_frame;           // motion frame of effect_motion
    f32 effect_scale;           // 0..1 scale of the effect model and of model_desc[1]
    TObjColli *collider;        // the second collision body (model_desc[1]), built in init_model_and_state
    Vec effect_anchor;          // filled by the camera-ctrl callback; the effects spawn there

    // Bits of flags.
    enum flag_id {
        FLAG_MOVE_OUT_REQUESTED = 0x1, // request_move_out: STATE_FOLLOW_BODY goes on to STATE_MOVE_OUT
        FLAG_ORBIT_REQUESTED = 0x2,    // request_orbit: STATE_MOVE_OUT goes on to STATE_ORBIT
        FLAG_ORBITING = 0x4,
        FLAG_FADE_OUT_REQUESTED = 0x8, // request_fade_out: STATE_ORBIT goes on to STATE_FADE_OUT
        FLAG_FOLLOWS_BODY = 0x10,
        FLAG_EFFECT_ACTIVE = 0x20,     // the attack effect runs and is drawn
        FLAG_BROKEN = 0x40,            // STATE_BREAK
        FLAG_BLOCKED_BY_PLAYER = 0x80, // follows COLLISION_BODY_BLOCKED_BY_PLAYER
        FLAG_ORBIT_REVERSED = 0x100,   // request_move_out: orbits the other way
        FLAG_AT_ORBIT_RADIUS = 0x200,  // the move out has reached the orbit radius
    };

    s32 flags;   // flag_id bits
    u16 body_id; // entity id of the TObjEneEpsilonBody that spawned it
    u8 pad_472[0x4A];
    TAppearAlpha fade;
    static TObjEneEpsilonGuard *create(TObjEneEpsilonBody *body, s32 entity_id, s32 set_index, const Vec *pos,
                                       s32 angle);
    void init_model_and_state();
    static TFontSmallTask *create_damage_font(const Vec *pos, s32 color, s32 life, s32 damage);
    s32 is_guard_active();
    s32 is_state_flag_set();
    s32 is_guard_ready();
    void start_attack_effect();
    void request_fade_out();
    void request_move_out(const Vec *pos, s32 angle, s32 reverse);
    static void advance_camera_ctrl_step(NJS_OBJECT *);
    void handle_message(s32 msg);
    void handle_break_state(s32 msg);
    void state_orbit(s32 msg);
    void update_center_position();
    s32 calc_angle_to_target();
    void set_orbit_destination(s32 angle);
    void render_with_fade(s32 detail);
};

LAYOUT_ASSERT(TObjEneEpsilonGuard_size, sizeof(TObjEneEpsilonGuard) == 0x4D8);

// The battle-param rows TObjEneEpsilon::load_assets fetches for the guards.
extern player_stats *epsilon_guard_stats_params;
extern AttackParams *epsilon_guard_attack_params;
extern ActorParamBlock *epsilon_guard_resistance_params;
extern TObjEneEpsilonGuardParams *epsilon_guard_movement_params;

extern CollisionBody epsilon_guard_model_desc[];

#endif
