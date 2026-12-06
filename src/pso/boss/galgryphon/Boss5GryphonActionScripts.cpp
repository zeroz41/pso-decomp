#include "pso/boss/galgryphon/Boss5GryphonActionScripts.h"
#include "pso/boss/galgryphon/Boss5GryphonMotionEntry.h"

// gryphon_action_script_<n> is boss5_gryphon_action_scripts[n]. A { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, choice }
// step ends a script: choose_next_action picks the next one by the TBoss5Gryphon_action_choice (none given =
// GAL_GRYPHON_ACTION_CHOICE_SHOCKWAVE).
static Boss5GryphonActionStep gryphon_action_script_0[6] = {
    { GAL_GRYPHON_MODE_NONE, 2 },
    { GAL_GRYPHON_MODE_GLIDE_IN, -1 },
    { GAL_GRYPHON_MODE_LOW_FLIGHT_STRAIGHT, 30 },
    { GAL_GRYPHON_MODE_LOW_FLIGHT_CIRCLE, 60, 120, { { -1, 0 }, { 112 } }, { { 3.5f }, { 275.0f } } },
    { GAL_GRYPHON_MODE_DIVE, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION },
};
static Boss5GryphonActionStep gryphon_action_script_1[22] = {
    { GAL_GRYPHON_MODE_CIRCLE_ARENA, 30, 0, { { 0, 0 }, { 56 } }, { { 1.8f }, { 300.0f } } },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 8 } }, { { 0.8f }, { 700.0f } } },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 57 } }, { { 0.7f }, { 400.0f } } },
    { GAL_GRYPHON_MODE_OFFSCREEN_CLIMB, -1 },
    { GAL_GRYPHON_MODE_OFFSCREEN_DIVE, 120, 60 },
    { GAL_GRYPHON_MODE_GROUND_LIGHTNING_ATTACK, 18000, 120 },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 8 } }, { { 0.8f }, { 700.0f } } },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 57 } }, { { 0.7f }, { 400.0f } } },
    { GAL_GRYPHON_MODE_OFFSCREEN_CLIMB, -1 },
    { GAL_GRYPHON_MODE_OFFSCREEN_DIVE, 120, 60 },
    { GAL_GRYPHON_MODE_HOWL, -1 },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 8 } }, { { 0.8f }, { 700.0f } } },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 57 } }, { { 0.7f }, { 400.0f } } },
    { GAL_GRYPHON_MODE_OFFSCREEN_CLIMB, -1 },
    { GAL_GRYPHON_MODE_OFFSCREEN_DIVE, 120, 60 },
    { GAL_GRYPHON_MODE_HOWL, -1 },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 8 } }, { { 0.8f }, { 700.0f } } },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 57 } }, { { 0.7f }, { 400.0f } } },
    { GAL_GRYPHON_MODE_OFFSCREEN_CLIMB, -1 },
    { GAL_GRYPHON_MODE_OFFSCREEN_DIVE, 120, 60 },
    { GAL_GRYPHON_MODE_HOWL, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION },
};
static Boss5GryphonActionStep gryphon_action_script_2[7] = {
    { GAL_GRYPHON_MODE_CIRCLE_ARENA, 90, 60, { { 0, 0 }, { 96 } }, { { 0.75f }, { 320.0f } } },
    { GAL_GRYPHON_MODE_SHOCKWAVE_ATTACK, -1 },
    { GAL_GRYPHON_MODE_CIRCLE_ARENA, 60, 30, { { 0, 0 }, { 96 } }, { { 0.75f }, { 310.0f } } },
    { GAL_GRYPHON_MODE_SHOCKWAVE_ATTACK, -1 },
    { GAL_GRYPHON_MODE_CIRCLE_ARENA, 60, 30, { { 0, 0 }, { 96 } }, { { 0.75f }, { 300.0f } } },
    { GAL_GRYPHON_MODE_SHOCKWAVE_ATTACK, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_FLIGHT_ATTACK },
};
static Boss5GryphonActionStep gryphon_action_script_3[7] = {
    { GAL_GRYPHON_MODE_CIRCLE_ARENA, 90, 60, { { 1, 0 }, { 96 } }, { { 0.75f }, { 275.0f } } },
    { GAL_GRYPHON_MODE_SHOCKWAVE_ATTACK, -1 },
    { GAL_GRYPHON_MODE_CIRCLE_ARENA, 60, 30, { { 1, 0 }, { 96 } }, { { 0.75f }, { 300.0f } } },
    { GAL_GRYPHON_MODE_SHOCKWAVE_ATTACK, -1 },
    { GAL_GRYPHON_MODE_CIRCLE_ARENA, 60, 30, { { 1, 0 }, { 96 } }, { { 0.75f }, { 330.0f } } },
    { GAL_GRYPHON_MODE_SHOCKWAVE_ATTACK, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_FLIGHT_ATTACK },
};
static Boss5GryphonActionStep gryphon_action_script_4[5] = {
    { GAL_GRYPHON_MODE_CIRCLE_ARENA, 120, 60, { { -1, 0 }, { 96 } }, { { 0.75f }, { 275.0f } } },
    { GAL_GRYPHON_MODE_SHOCKWAVE_ATTACK, -1 },
    { GAL_GRYPHON_MODE_CIRCLE_ARENA, 90, 60, { { -1, 0 }, { 96 } }, { { 0.75f }, { 300.0f } } },
    { GAL_GRYPHON_MODE_SHOCKWAVE_ATTACK, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_FLIGHT_ATTACK },
};
static Boss5GryphonActionStep gryphon_action_script_5[6] = {
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 8 } }, { { 0.8f }, { 700.0f } } },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 57 } }, { { 0.7f }, { 400.0f } } },
    { GAL_GRYPHON_MODE_GLIDE_IN, -1 },
    { GAL_GRYPHON_MODE_LOW_FLIGHT_STRAIGHT, 30, 30 },
    { GAL_GRYPHON_MODE_DIVE, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_LANDING },
};
static Boss5GryphonActionStep gryphon_action_script_6[5] = {
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 8 } }, { { 0.8f }, { 700.0f } } },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 57 } }, { { 0.7f }, { 400.0f } } },
    { GAL_GRYPHON_MODE_GLIDE_IN, -1 },
    { GAL_GRYPHON_MODE_BEZIER_DESCENT, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_ATTACK },
};
static Boss5GryphonActionStep gryphon_action_script_7[6] = {
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 8 } }, { { 0.8f }, { 700.0f } } },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 57 } }, { { 0.7f }, { 400.0f } } },
    { GAL_GRYPHON_MODE_SPIRAL_IN, -1 },
    { GAL_GRYPHON_MODE_LOW_FLIGHT_STRAIGHT, 60 },
    { GAL_GRYPHON_MODE_TAKEOFF, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_LANDING },
};
static Boss5GryphonActionStep gryphon_action_script_8[5] = {
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 8 } }, { { 0.8f }, { 700.0f } } },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 57 } }, { { 0.7f }, { 400.0f } } },
    { GAL_GRYPHON_MODE_SPIRAL_IN, -1 },
    { GAL_GRYPHON_MODE_DESCEND, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_ATTACK },
};
static Boss5GryphonActionStep gryphon_action_script_9[4] = {
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 56 } }, { { 0.8f }, { 250.0f } } },
    { GAL_GRYPHON_MODE_OFFSCREEN_CLIMB, -1 },
    { GAL_GRYPHON_MODE_OFFSCREEN_DIVE, 120, 60 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_ATTACK },
};
static Boss5GryphonActionStep gryphon_action_script_10[4] = {
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 96 } }, { { 0.8f }, { 400.0f } } },
    { GAL_GRYPHON_MODE_MOVE_TO_DESTINATION, -1, 0, { { 0, 0 }, { 96 } }, { { 0.5f }, { 350.0f } } },
    { GAL_GRYPHON_MODE_LANDING_ATTACK, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_ATTACK },
};
static Boss5GryphonActionStep gryphon_action_script_11[9] = {
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 180, 90 },
    { GAL_GRYPHON_MODE_ROAR, -1 },
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 90, 60 },
    { GAL_GRYPHON_MODE_RUN_IN, -1 },
    { GAL_GRYPHON_MODE_MOVE, 90, 60 },
    { GAL_GRYPHON_MODE_RUN_OUT, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_CHASE },
};
static Boss5GryphonActionStep gryphon_action_script_12[9] = {
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 180, 90 },
    { GAL_GRYPHON_MODE_ROAR, -1 },
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 60, 30 },
    { GAL_GRYPHON_MODE_HORN_IN, -1 },
    { GAL_GRYPHON_MODE_GROUND_LIGHTNING_ATTACK, 150, 120 },
    { GAL_GRYPHON_MODE_HORN_OUT, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_CHASE },
};
static Boss5GryphonActionStep gryphon_action_script_13[9] = {
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 150, 60 },
    { GAL_GRYPHON_MODE_RUN_IN, -1 },
    { GAL_GRYPHON_MODE_MOVE, 90, 60 },
    { GAL_GRYPHON_MODE_RUN_OUT, -1 },
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 120, 90 },
    { GAL_GRYPHON_MODE_ROAR, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_CHASE },
};
static Boss5GryphonActionStep gryphon_action_script_14[8] = {
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_HORN_IN, -1 },
    { GAL_GRYPHON_MODE_GROUND_LIGHTNING_ATTACK, 120, 90 },
    { GAL_GRYPHON_MODE_HORN_OUT, -1 },
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 30, 90 },
    { GAL_GRYPHON_MODE_ROAR, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_CHASE },
};
static Boss5GryphonActionStep gryphon_action_script_15[8] = {
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_HORN_IN, -1 },
    { GAL_GRYPHON_MODE_GROUND_LIGHTNING_ATTACK, 150, 90 },
    { GAL_GRYPHON_MODE_HORN_OUT, -1 },
    { GAL_GRYPHON_MODE_RUN_IN, -1 },
    { GAL_GRYPHON_MODE_MOVE, 90, 60 },
    { GAL_GRYPHON_MODE_RUN_OUT, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_CHASE },
};
static Boss5GryphonActionStep gryphon_action_script_16[2] = {
    { GAL_GRYPHON_MODE_GROUND_PURSUIT, 270, 150 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_TAKEOFF },
};
static Boss5GryphonActionStep gryphon_action_script_17[5] = {
    { GAL_GRYPHON_MODE_GROUND_PURSUIT, 240, 60 },
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 150, 90 },
    { GAL_GRYPHON_MODE_ROAR, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_TAKEOFF },
};
static Boss5GryphonActionStep gryphon_action_script_18[8] = {
    { GAL_GRYPHON_MODE_GROUND_PURSUIT, 180, 60 },
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 150, 60 },
    { GAL_GRYPHON_MODE_RUN_IN, -1 },
    { GAL_GRYPHON_MODE_MOVE, 90, 60 },
    { GAL_GRYPHON_MODE_RUN_OUT, -1 },
    { GAL_GRYPHON_MODE_GROUND_PURSUIT, 120, 60 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_TAKEOFF },
};
static Boss5GryphonActionStep gryphon_action_script_19[6] = {
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 150, 30 },
    { GAL_GRYPHON_MODE_RUN_IN, -1 },
    { GAL_GRYPHON_MODE_MOVE, 300, 120 },
    { GAL_GRYPHON_MODE_RUN_OUT, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_TAKEOFF },
};
static Boss5GryphonActionStep gryphon_action_script_20[14] = {
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 90, 30 },
    { GAL_GRYPHON_MODE_RUN_IN, -1 },
    { GAL_GRYPHON_MODE_MOVE, 90, 30 },
    { GAL_GRYPHON_MODE_RUN_OUT, -1 },
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 30, 90 },
    { GAL_GRYPHON_MODE_ROAR, -1 },
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 30, 30 },
    { GAL_GRYPHON_MODE_RUN_IN, -1 },
    { GAL_GRYPHON_MODE_MOVE, 90, 30 },
    { GAL_GRYPHON_MODE_RUN_OUT, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_TAKEOFF },
};
static Boss5GryphonActionStep gryphon_action_script_21[15] = {
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 30 },
    { GAL_GRYPHON_MODE_RUN_IN, -1 },
    { GAL_GRYPHON_MODE_MOVE, 90, 30 },
    { GAL_GRYPHON_MODE_RUN_OUT, -1 },
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_HORN_IN, -1 },
    { GAL_GRYPHON_MODE_GROUND_LIGHTNING_ATTACK, 90, 120 },
    { GAL_GRYPHON_MODE_HORN_OUT, -1 },
    { GAL_GRYPHON_MODE_CROUCH_IN, -1 },
    { GAL_GRYPHON_MODE_CROUCH, 60, 30 },
    { GAL_GRYPHON_MODE_RUN_IN, -1 },
    { GAL_GRYPHON_MODE_MOVE, 90, 30 },
    { GAL_GRYPHON_MODE_RUN_OUT, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_GROUND_TAKEOFF },
};
static Boss5GryphonActionStep gryphon_action_script_22[2] = {
    { GAL_GRYPHON_MODE_GROUND_TAKEOFF, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, 0, 0, GAL_GRYPHON_ACTION_CHOICE_SHOCKWAVE_AFTER_TAKEOFF },
};
static Boss5GryphonActionStep gryphon_action_script_23[2] = {
    { GAL_GRYPHON_MODE_DIVE, -1 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, -1 },
};
static Boss5GryphonActionStep gryphon_action_script_24[2] = {
    { GAL_GRYPHON_MODE_OFFSCREEN_DIVE, 120, 60 },
    { GAL_GRYPHON_MODE_CHOOSE_ACTION, -1 },
};
static Boss5GryphonActionStep gryphon_action_script_25[3] = {
    { GAL_GRYPHON_MODE_GROUND_TAKEOFF, -1 },
    { GAL_GRYPHON_MODE_DEATH, -1 },
    { GAL_GRYPHON_MODE_DESTROY, -1 },
};
static Boss5GryphonActionStep gryphon_action_script_26[2] = {
    { GAL_GRYPHON_MODE_DEATH, -1 },
    { GAL_GRYPHON_MODE_DESTROY, -1 },
};
static Boss5GryphonActionStep gryphon_action_script_27[4] = {
    { GAL_GRYPHON_MODE_OFFSCREEN_DIVE, 120, 60 },
    { GAL_GRYPHON_MODE_GROUND_TAKEOFF, -1 },
    { GAL_GRYPHON_MODE_DEATH, -1 },
    { GAL_GRYPHON_MODE_DESTROY, -1 },
};
static Boss5GryphonActionStep gryphon_action_script_28[3] = {
    { GAL_GRYPHON_MODE_DIVE, -1 },
    { GAL_GRYPHON_MODE_DEATH, -1 },
    { GAL_GRYPHON_MODE_DESTROY, -1 },
};

Boss5GryphonActionStep *boss5_gryphon_action_scripts[30] = {
    gryphon_action_script_0,  gryphon_action_script_1,  gryphon_action_script_2,
    gryphon_action_script_3,  gryphon_action_script_4,  gryphon_action_script_5,
    gryphon_action_script_6,  gryphon_action_script_7,  gryphon_action_script_8,
    gryphon_action_script_9,  gryphon_action_script_10, gryphon_action_script_11,
    gryphon_action_script_12, gryphon_action_script_13, gryphon_action_script_14,
    gryphon_action_script_15, gryphon_action_script_16, gryphon_action_script_17,
    gryphon_action_script_18, gryphon_action_script_19, gryphon_action_script_20,
    gryphon_action_script_21, gryphon_action_script_22, gryphon_action_script_23,
    gryphon_action_script_24, gryphon_action_script_25, gryphon_action_script_26,
    gryphon_action_script_27, gryphon_action_script_28, NULL,
};
