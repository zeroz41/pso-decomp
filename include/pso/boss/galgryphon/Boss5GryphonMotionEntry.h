#ifndef PSO_BOSS_GALGRYPHON_BOSS5GRYPHONMOTIONENTRY_H
#define PSO_BOSS_GALGRYPHON_BOSS5GRYPHONMOTIONENTRY_H

#include "types.h"

// The gryphon's modes (TBoss5Gryphon::mode, Boss5GryphonMotionEntry::state, Boss5GryphonActionStep::command),
// named after their handlers in TBoss5Gryphon::dispatch_action.
enum TBoss5Gryphon_mode {
    GAL_GRYPHON_MODE_NONE = 0, // state_action_noop
    GAL_GRYPHON_MODE_IDLE = 1,
    GAL_GRYPHON_MODE_GROUND_PURSUIT = 2,
    GAL_GRYPHON_MODE_WAIT_FOR_PLAYERS = 3,
    GAL_GRYPHON_MODE_DEMO = 4,
    GAL_GRYPHON_MODE_DEATH = 5,
    GAL_GRYPHON_MODE_GROUND_TAKEOFF = 6,
    GAL_GRYPHON_MODE_SHOCKWAVE_ATTACK = 7,
    GAL_GRYPHON_MODE_TURNING_FLIGHT = 8,
    GAL_GRYPHON_MODE_CIRCLE_ARENA = 9,
    GAL_GRYPHON_MODE_MOVE_TO_DESTINATION = 10,
    GAL_GRYPHON_MODE_LANDING_ATTACK = 11,
    GAL_GRYPHON_MODE_GLIDE_IN = 12,
    GAL_GRYPHON_MODE_LOW_FLIGHT_STRAIGHT = 13,
    GAL_GRYPHON_MODE_LOW_FLIGHT_CIRCLE = 14,
    GAL_GRYPHON_MODE_BEZIER_DESCENT = 15,
    GAL_GRYPHON_MODE_DIVE = 16,
    GAL_GRYPHON_MODE_SPIRAL_IN = 17,
    GAL_GRYPHON_MODE_DESCEND = 18,
    GAL_GRYPHON_MODE_TAKEOFF = 19,
    GAL_GRYPHON_MODE_RUN_IN = 20,
    GAL_GRYPHON_MODE_MOVE = 21,
    GAL_GRYPHON_MODE_RUN_OUT = 22,
    GAL_GRYPHON_MODE_CROUCH_IN = 23,
    GAL_GRYPHON_MODE_CROUCH = 24,
    GAL_GRYPHON_MODE_CROUCH_OUT = 25,
    GAL_GRYPHON_MODE_HORN_IN = 26,
    GAL_GRYPHON_MODE_GROUND_LIGHTNING_ATTACK = 27,
    GAL_GRYPHON_MODE_HORN_OUT = 28,
    GAL_GRYPHON_MODE_OFFSCREEN_CLIMB = 29,
    GAL_GRYPHON_MODE_OFFSCREEN_DIVE = 30,
    GAL_GRYPHON_MODE_ROAR = 31,
    GAL_GRYPHON_MODE_HOWL = 32,
    GAL_GRYPHON_MODE_CHOOSE_ACTION = 33, // update_mode_idle; ends a script: choose_next_action picks the next one
    GAL_GRYPHON_MODE_DESTROY = 34,       // handle_message: queues the destruction
    GAL_GRYPHON_MODE_COUNT = 35,
};

// The views of Boss5GryphonMotionArgs.
struct Boss5GryphonFlightArgs { // update_turning_flight, update_low_flight_circle
    s32 turn;                   // added to turn_velocity; its sign picks the circling side
    f32 speed;
    f32 radius_sq; // update_low_flight_circle widens its turn beyond it
    f32 pad_C;
};

struct Boss5GryphonCircleArgs { // circle_arena
    s32 turn_rate;
    s32 direction; // > 0 circles one way, else the other
    f32 speed;
    f32 radius;
};

struct Boss5GryphonMoveArgs { // move_to_motion_destination
    f32 x;
    f32 z;
    f32 speed;
    s32 turn_rate;
};

// The arguments an action script step leaves for its state; each state reads its own view.
union Boss5GryphonMotionArgs {
    s32 seed; // the rng seed of update_ground_lightning_attack and update_offscreen_dive
    Boss5GryphonFlightArgs flight;
    Boss5GryphonCircleArgs circle;
    Boss5GryphonMoveArgs move;
    u32 words[4]; // as init, copy and bswap treat them
};

// One step of the gryphon's motion: the action state it runs, its frame count and that state's arguments.
// The 6xA0 subcommand carries one to the other clients.
struct Boss5GryphonMotionEntry {
    s16 state;
    s16 timer;
    Boss5GryphonMotionArgs args;
    void init(); // state GAL_GRYPHON_MODE_CHOOSE_ACTION, no timer, no arguments
    void copy(Boss5GryphonMotionEntry *src);
    void bswap();
};

#endif
