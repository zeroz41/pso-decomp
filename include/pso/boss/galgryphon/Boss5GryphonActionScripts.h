#ifndef PSO_BOSS_GALGRYPHON_BOSS5GRYPHONACTIONSCRIPTS_H
#define PSO_BOSS_GALGRYPHON_BOSS5GRYPHONACTIONSCRIPTS_H
#include "types.h"

// What TBoss5Gryphon::choose_next_action picks the next script from: ints[0].min of the
// GAL_GRYPHON_MODE_CHOOSE_ACTION step that ends a script. Named after the scripts each one picks from.
enum TBoss5Gryphon_action_choice {
    GAL_GRYPHON_ACTION_CHOICE_SHOCKWAVE = 0,      // scripts 2-4: circles the arena between shock waves
    GAL_GRYPHON_ACTION_CHOICE_FLIGHT_ATTACK = 1,  // scripts 5-8: a low flight pass, or 9: the offscreen dive
    GAL_GRYPHON_ACTION_CHOICE_LANDING = 2,        // script 9: the offscreen dive, or 10: the landing attack
    GAL_GRYPHON_ACTION_CHOICE_GROUND_ATTACK = 3,  // scripts 11-15: crouches, roars, runs and ground lightning
    GAL_GRYPHON_ACTION_CHOICE_GROUND_CHASE = 4,   // scripts 16-21: the ground pursuit and runs, by action level
    GAL_GRYPHON_ACTION_CHOICE_GROUND_TAKEOFF = 5, // script 22
    GAL_GRYPHON_ACTION_CHOICE_SHOCKWAVE_AFTER_TAKEOFF = 6, // script 4
};

// How TBoss5Gryphon::calc_move_params reads a GAL_GRYPHON_MODE_MOVE_TO_DESTINATION step's destination: the step's
// ints[0] range picks one.
enum TBoss5Gryphon_move_target {
    GAL_GRYPHON_MOVE_TARGET_RADIAL = 0,       // floats[1] from the arena origin, on the gryphon's bearing from it
    GAL_GRYPHON_MOVE_TARGET_POINT_UNUSED = 1, // x from floats[1], z from floats[2]
};

// One step of a TBoss5Gryphon action script. TBoss5Gryphon::action_scripts points at the
// script list and script_entry walks a script one step at a time; command indexes the
// action table in TBoss5Gryphon::run_action_script_step (GAL_GRYPHON_MODE_CHOOSE_ACTION picks the next script).
struct Boss5GryphonIntRange {
    s32 min;
    s32 range;
};

struct Boss5GryphonFloatRange {
    f32 min;
    f32 range;
};

struct Boss5GryphonActionStep {
    // The state the step runs (GAL_GRYPHON_MODE_CHOOSE_ACTION picks the next script); indexes the step actions.
    u32 command;
    s16 base; // rand_scaled_offset(base, spread)
    s16 spread;
    Boss5GryphonIntRange ints[4];     // random_in_table_range(step, i)
    Boss5GryphonFloatRange floats[4]; // random_float_in_table_range(step, i)
};

LAYOUT_ASSERT(Boss5GryphonActionStep_size, sizeof(Boss5GryphonActionStep) == 0x48);

extern "C" Boss5GryphonActionStep *boss5_gryphon_action_scripts[30];

#endif
