#ifndef PSO_ENEMY_EPSILON_TOBJENEEPSILONBODY_H
#define PSO_ENEMY_EPSILON_TOBJENEEPSILONBODY_H
#include "types.h"
#include "pso/enemy/epsilon/TObjEneEpsilon.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/vector.h"

class TParticleCtrl;
struct NJS_OBJECT;

// Four per-slot or per-colour values, and the 20 rows of per-guard attack flags.
struct EpsilonGuardSlotValues {
    s32 v[4];
};

struct EpsilonGuardSlotValues16 {
    s16 v[4];
};

struct EpsilonGuardAttackPatterns {
    s32 v[20][4];
};

// The shared table dispatch_shared_handler_a(35) returns for the body.
struct EpsilonBodySharedParams {
    u8 pad_00[0x4];
    f32 fire_step;  // how far the fire travels per frame toward the target (the fire state)
    f32 fire_power; // power of the fire explosion's direct attack (the fire state)
    u8 pad_0C[0xC];
    s32 fire_travel_frames;    // frames the fire travels before it stops (the fire state)
    s32 fire_fuse_frames;      // frames from stop to explosion (the fire state)
    s32 attack_pattern_frames; // reloads attack_pattern_timer
    s32 rest_frames;           // frames of rest after an attack pattern (the rest state)
};

// The mode numbers, named after their handlers in dispatch_action (REST: rest_frames).
enum TObjEneEpsilonBody_state {
    EPSILON_BODY_STATE_WAIT = 0,
    EPSILON_BODY_STATE_FADE_IN = 1,
    EPSILON_BODY_STATE_FIRE = 2,
    EPSILON_BODY_STATE_GUARD_ACTION = 3,
    EPSILON_BODY_STATE_REST = 4,
    EPSILON_BODY_STATE_PRE_WARP = 5,
    EPSILON_BODY_STATE_WARP = 6,
    EPSILON_BODY_STATE_RETURN_HOME = 7,
    EPSILON_BODY_STATE_FADE = 8,
    EPSILON_BODY_STATE_DESTROY = 9,
};

// The steps (action_step) of the handlers that run in several steps.
enum TObjEneEpsilonBody_fire_step {
    EPSILON_BODY_FIRE_STEP_FIRE = 0, // sends fires at the players
    EPSILON_BODY_FIRE_STEP_DONE = 1, // flag 8 was set: on to the guard action
};

// The fire state keeps the step of the current fire in action_timer (fire_timer counts the frames).
enum TObjEneEpsilonBody_fire_shot_step {
    EPSILON_BODY_FIRE_SHOT_STEP_PICK_TARGET = 0, // the next player slot with a valid player
    EPSILON_BODY_FIRE_SHOT_STEP_TRAVEL = 1, // the fire runs along the ground toward the target for fire_travel_frames
    EPSILON_BODY_FIRE_SHOT_STEP_FUSE = 2,   // fire_fuse_frames, then the explosion
    EPSILON_BODY_FIRE_SHOT_STEP_COOL_DOWN = 3, // 30 frames before the next target
};

enum TObjEneEpsilonBody_guard_action_step {
    EPSILON_BODY_GUARD_ACTION_STEP_ASSIGN_TARGETS = 0, // up to 15 frames for assign_guard_targets
    EPSILON_BODY_GUARD_ACTION_STEP_WAIT_GUARDS = 1,    // until every guard is active (at most 60 frames)
    EPSILON_BODY_GUARD_ACTION_STEP_NO_TARGETS = 2,     // back to the fire state
    EPSILON_BODY_GUARD_ACTION_STEP_DONE = 3,           // on to the rest state
};

enum TObjEneEpsilonBody_rest_step {
    EPSILON_BODY_REST_STEP_WAIT = 0,  // until the guards are all back or the attack pattern asks for a pause
    EPSILON_BODY_REST_STEP_PAUSE = 1, // rest_frames
    EPSILON_BODY_REST_STEP_DONE = 2,  // on to the pre-warp state
};

enum TObjEneEpsilonBody_pre_warp_step {
    EPSILON_BODY_PRE_WARP_STEP_CALL_GUARDS = 0, // up to 15 frames for notify_guards_if_ready
    EPSILON_BODY_PRE_WARP_STEP_WAIT_GUARDS = 1, // until every guard is ready (at most 60 frames)
    EPSILON_BODY_PRE_WARP_STEP_DELAY = 2,       // 8 frames
    EPSILON_BODY_PRE_WARP_STEP_CLOSE = 3,       // guards in: 8 more frames
    EPSILON_BODY_PRE_WARP_STEP_CANCEL = 4,      // the guards were not ready: back to the rest state
    EPSILON_BODY_PRE_WARP_STEP_DONE = 5,        // on to the warp state
};

enum TObjEneEpsilonBody_warp_step {
    EPSILON_BODY_WARP_STEP_GROW = 0,         // the effect grows to full size
    EPSILON_BODY_WARP_STEP_CHANGE_COLOR = 1, // 30 frames blending to the next body colour
    EPSILON_BODY_WARP_STEP_SHRINK = 2,       // the effect shrinks away
    EPSILON_BODY_WARP_STEP_DONE = 3,         // on to the fire state
};

enum TObjEneEpsilonBody_return_home_step {
    EPSILON_BODY_RETURN_HOME_STEP_WAIT = 0,     // flag 0x80 clear: stays; else fades out at once
    EPSILON_BODY_RETURN_HOME_STEP_FADE_OUT = 1, // until the fade has decayed, then moves to home_position
    EPSILON_BODY_RETURN_HOME_STEP_STAY = 2,     // flag 0x80 was clear: nothing more happens here
    EPSILON_BODY_RETURN_HOME_STEP_DONE = 3,     // on to the wait state
};

enum TObjEneEpsilonBody_fade_step {
    EPSILON_BODY_FADE_STEP_FLASH_UP = 0,   // flash_level rises to 255
    EPSILON_BODY_FADE_STEP_FLASH_DOWN = 1, // and falls back to 0
    EPSILON_BODY_FADE_STEP_DONE = 2,       // on to the rest state
};

enum TObjEneEpsilonBody_destroy_step {
    EPSILON_BODY_DESTROY_STEP_DELAY = 0,     // 20 frames, then the body breaks up
    EPSILON_BODY_DESTROY_STEP_BROKEN_UP = 1, // goes once the guards are gone
};

class TObjEneEpsilonBody : public TObjEneEpsilon {
public:
    TObjEneEpsilonBody(TObject *parent, EnemyPlacement *set_data);
    virtual ~TObjEneEpsilonBody();
    virtual f32 receive_weapon_special_attack(TObjChara *, CollisionBody *);
    void init_params();
    void update_guard_flag();
    void handle_wait_state(s32);
    void update_guard_anchor(s32);
    void render_body_effect();
    void set_guard_state();
    void set_guard_part_colors(NJS_ARGB *color);
    s16 get_table_value_by_index();
    s16 get_immune_special_kind(); // per colour; a weapon special of this kind does no damage
    virtual void run_task();
    virtual void render();
    virtual f32 receive_physical_attack(TObjChara *, f32);
    virtual void refresh_target();
    virtual void run_death_reaction();
    virtual void run_hit_reaction();
    virtual void run_miss_reaction();
    virtual void dispatch_action(u32 state, s32 reason);
    virtual void update_body_colliders();
    virtual void check_collisions();
    virtual void run_demo_task();
    virtual void render_demo();
    virtual f32 receive_direct_attack(TObjBase *, DirectAttackPayload, CollisionBody *, s32, s32);
    void update_position();
    void tick_stun_timer();
    void tick_timer_set_flag();
    void update_fade(s32 reason);
    void action_destroy(s32 reason);
    // dispatch_action's handlers, one per state.
    void handle_fade_in_state(s32 reason);
    void handle_fire_state(s32 reason);
    void handle_guard_action_state(s32 reason);
    void action(s32 reason);
    void handle_pre_warp_state(s32 reason);
    void handle_warp_state(s32 reason);
    void handle_return_home_state(s32 reason);
    void draw_with_fade(s32 detail);
    void draw_debug_line();
    static void record_camera_angle_samples(NJS_OBJECT *);
    void update_attack_pattern();
    u32 select_slot_target(s32 slot);
    s32 all_guards_ready();
    s32 all_children_gone();
    s32 all_guard_state_flags_set();
    s32 all_guards_active();
    void update_flag_20();
    s32 notify_guards_if_ready();
    void set_guards_flag_2();
    s32 assign_guard_targets();
    static s32 is_orbit_paused(); // always 0; the guards stop orbiting while it returns 1
    s32 test_flag_20();
    s32 is_being_destroyed();
    void clear_guard_state_flag(s32 slot);
    TParticleCtrl *warp_emitter; // particle emitter 0x220, created and moved by handle_warp_state
    TParticleCtrl *emitter;      // particle emitter 0x225 (TParticleCtrl enable/set_position)
    s32 flags;             // state bits; set_guard_state picks the model from flags & 0x2, update_guard_flag sets 0x80
    s16 guarded;           // 1 while flags & 0x2 shows the guarded model (set_guard_state)
    s16 color_index;       // index of the body colour epsilon_body_colors and of get_table_value_by_index
    s32 fire_phase_timer;  // counts down in the fire state; tick_timer_set_flag sets flags & 0x8 at 0
    s32 guard_phase_timer; // counts down in the rest state; tick_stun_timer sets flags & 0x4 at 0
    s32 attack_pattern_timer; // counts down to the next update_attack_pattern row
    u32 flash_level;          // 0..0xFF ramp of update_fade, the red of the fade state's model colour
    s32 fire_phase_frames;    // init_params, reloads fire_phase_timer
    s32 guard_phase_frames;   // init_params, reloads guard_phase_timer
    f32 move_speed;           // speed handed to enemy_turn_and_move_on_ground
    s32 turn_step;            // max turn step handed to turn_toward_target_direction
    // per guard: anchor angle, taken from the body's joint each frame (update_guard_anchor) and handed to set_target
    s32 guard_rotation_y[4];
    // per guard: anchor point, taken from the body's joint each frame (update_guard_anchor) and handed to set_target
    Vec guard_position[4];
    NJS_ARGB color;      // copied from epsilon_body_colors[color_index], written into the guard parts
    NJS_ARGB color_step; // per-frame step from color toward epsilon_body_colors[color_index] (handle_warp_state)
    TObjEnemyColorFade fade;
    u16 guard_ids[4]; // entity ids of the four TObjEneEpsilonGuard it spawns
    s32 action_step;  // sub-step of the current action
    // frame counter in most actions; a TObjEneEpsilonBody_fire_shot_step in the fire state (fire_timer counts there)
    s32 action_timer;
    // frames left in the current fire phase of the fire state (fire_travel_frames, fire_fuse_frames, 30)
    s32 fire_timer;
    s32 target_player;   // player index from get_player_data, NO_ENTITY_ID for none
    s32 target_slot;     // guard slot counter handed to select_slot_target, +1 per pick (the fire state)
    f32 effect_scale;    // 0..1 x/z scale of the warp effect model (handle_warp_state, render_body_effect); the fire
                         // state keeps the facing cosine toward its destination here
    Vec fire_position;   // where the fire state's fire travels to and explodes (a TFireExplosion fire explosion)
    Vec target_position; // copied from the target player's position
};

LAYOUT_ASSERT(TObjEneEpsilonBody_size, sizeof(TObjEneEpsilonBody) == 0x514);

// Stat handles and shared parameters the resource loader registers with TLobby for the body.
extern player_stats *epsilon_body_boss_stat_handle;
extern AttackParams *epsilon_body_shared_handler_b;
extern ActorParamBlock *epsilon_body_registered_object_handle;
extern EpsilonBodySharedParams *epsilon_body_shared_params;

void *create_TObjEneEpsilonBody(EnemyPlacement *set_data);

#endif
