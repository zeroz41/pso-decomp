#ifndef PSO_ENEMY_NANODRAGO_TOBJENENANODRAGO_H
#define PSO_ENEMY_NANODRAGO_TOBJENENANODRAGO_H

#include "pso/enemy/TObjEnemyCustom.h"
#include "pso/enemy/TObjEnemyColorFade.h"
#include "pso/render/RenderFadeState.h"

struct BmlResource;

// The record dispatch_shared_handler_a(26) returns (nano_drago_behavior_params).
struct NanoDragoBehaviorParams {
    f32 float_params[6]; // get_float_parameter: 0 flight speed, 1 nano_drago_single_beam_speed, 2-4 the homing beam's
    s32 int_params[2];   // get_int_parameter: 0 nano_drago_single_beam_power, 1 nano_drago_beam_power
};

// The mode numbers, named after their handlers in dispatch_action_state.
enum TObjEneNanoDrago_mode {
    NANO_DRAGO_MODE_IDLE = 0,
    NANO_DRAGO_MODE_CIRCLING = 1,
    NANO_DRAGO_MODE_ATTACK_UNUSED = 2,
    NANO_DRAGO_MODE_MISS = 3, // TObjEnemyCustom::update_state_machine (never requested)
    NANO_DRAGO_MODE_KNOCKBACK = 4,
    NANO_DRAGO_MODE_DYING = 5,
    NANO_DRAGO_MODE_FADE_IN = 7,
    NANO_DRAGO_MODE_MULTI_BEAM = 9,
    NANO_DRAGO_MODE_SINGLE_BEAM = 10,
    NANO_DRAGO_MODE_FLIGHT = 11,
    NANO_DRAGO_MODE_GROWTH = 12,
};

// The steps (state) of the handlers that run in several steps.
enum TObjEneNanoDrago_idle_step {
    NANO_DRAGO_IDLE_STEP_WANDER = 1, // 150 frames around home_position
    NANO_DRAGO_IDLE_STEP_REST = 2,   // 90 frames standing, then from the start
};

enum TObjEneNanoDrago_circling_step {
    NANO_DRAGO_CIRCLING_STEP_CIRCLE = 1, // walks a full circle, attacks when the target comes in front
    NANO_DRAGO_CIRCLING_STEP_WANDER = 2, // 100 units toward home, then circles again or idles
};

enum TObjEneNanoDrago_single_beam_step {
    NANO_DRAGO_SINGLE_BEAM_STEP_WIND_UP = 1, // to frame 5: the charge particle
    NANO_DRAGO_SINGLE_BEAM_STEP_CHARGE = 2,  // to frame 20: the beam
    NANO_DRAGO_SINGLE_BEAM_STEP_HOLD = 3,    // until state_timer runs out
    NANO_DRAGO_SINGLE_BEAM_STEP_DONE = 4,    // picks the next mode
};

enum TObjEneNanoDrago_multi_beam_step {
    NANO_DRAGO_MULTI_BEAM_STEP_WIND_UP = 1, // to frame 5: the charge particles
    NANO_DRAGO_MULTI_BEAM_STEP_CHARGE = 2,  // to frame 20: one beam per target
    NANO_DRAGO_MULTI_BEAM_STEP_HOLD = 3,    // until state_timer runs out
    NANO_DRAGO_MULTI_BEAM_STEP_WANDER = 4,  // 45 frames toward home; takes off if a player comes near
};

enum TObjEneNanoDrago_flight_step {
    NANO_DRAGO_FLIGHT_STEP_FLY = 1,  // takes off and flies to the destination
    NANO_DRAGO_FLIGHT_STEP_LAND = 2, // comes down
};

enum TObjEneNanoDrago_dying_step {
    NANO_DRAGO_DYING_STEP_FALL_DOWN = 1,        // on the ground: death motion to frame 30
    NANO_DRAGO_DYING_STEP_FALL_FROM_FLIGHT = 2, // in the air: comes down during the motion
    NANO_DRAGO_DYING_STEP_DELAY = 3,            // 30 frames, then the dead spot
    NANO_DRAGO_DYING_STEP_SINK = 4,             // sinks into the ground and is destroyed
};

struct TObjEneNanoDrago : public TObjEnemyCustom {
    TObjEneNanoDrago(TObject *parent, EnemyPlacement *setData);
    virtual ~TObjEneNanoDrago();
    virtual void run_task();
    virtual void render();
    virtual s32 update_action_hold_status();
    virtual void run_miss_reaction();
    virtual void run_move_action();
    virtual void run_attack_action();
    virtual void run_idle_action();
    virtual void run_hit_reaction();
    virtual void run_death_reaction();
    void capture_beam_origins();
    void add_target_in_front_arc(TObjChara *candidate);
    void update_fade_in_state();
    void trigger_hit_camera_shake(TObjChara *victim);
    void request_growth();
    void spawn_beam_particle(s32 index);
    void find_open_direction(Vec *direction);
    void update_attack_parameters();
    s32 collect_beam_targets();
    void spawn_targeted_beam(s32 targetIndex);
    void update_dying_state();
    void update_knockback_state();
    void update_flight_state();
    void update_multi_beam_state();
    void update_single_beam_state();
    void run_demo_task();
    void wander_around(Vec *center, f32 radius);
    void dispatch_action_state();
    void update_idle_state();
    void update_proximity_state();
    void begin_hidden_flight();
    void load_entry_params_nanodrago(s32);
    s32 get_int_parameter(s32 index);
    f32 get_float_parameter(s32 index);
    void update_attack(); // empty
    void clear_state7_flag();
    void update_growth_state();
    void update_circling_state();
    static void load_resources();
    static void free_resources();
    static void *create(EnemyPlacement *setData);

    s16 growth_count;
    Vec moveDestination;
    Vec beamOrigins[2];
    s32 beamTargetCount;
    u16 beamTargetIds[12];
    s32 circlingAngle;
    f32 wanderDistance;
    f32 speed;
    s32 cameraShakeCooldown;
    s32 alternateBeam;
    f32 sinkingOffset;
    TObjEnemyColorFade appearFade;
    f32 flightHeight;
    f32 descentSpeed;
    RenderFadeState cameraFades[4];
};

LAYOUT_ASSERT(TObjEneNanoDrago_size, sizeof(TObjEneNanoDrago) == 0x47C);
extern BmlResource *nano_drago_entry_params_resource;
extern NanoDragoBehaviorParams *nano_drago_behavior_params;
// The straight beam's (TObjNanoDragoSingleBeam) parameters update_attack_parameters reads.
extern f32 nano_drago_single_beam_speed; // the beam's speed, also its hit radius
extern s32 nano_drago_single_beam_power; // the direct attack's power
// The homing beam parameters update_attack_parameters reads from the attack table.
extern f32 nano_drago_beam_speed;       // the beam's speed, also its hit radius
extern f32 nano_drago_beam_homing;      // the beam's starting steering pull
extern f32 nano_drago_beam_homing_gain; // added to the pull every frame in flight
extern s32 nano_drago_beam_power;       // the direct attack's power

#endif
