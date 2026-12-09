#ifndef PSO_PLAYER_PLAYERACTIONSTATE_H
#define PSO_PLAYER_PLAYERACTIONSTATE_H

// A player's action state (TObjAction::mode): set_action_state enters one and
// run_action_state_phase dispatches its phases to the state's handler. States 3
// and 11 have handlers with no known meaning; 0 and 17 have none.
enum player_action_state {
    PLAYER_ACTION_IDLE = 1,
    PLAYER_ACTION_WALK = 2,
    PLAYER_ACTION_RUN = 4,
    PLAYER_ACTION_ATTACK1 = 5,
    PLAYER_ACTION_ATTACK2 = 6,
    PLAYER_ACTION_ATTACK3 = 7,
    PLAYER_ACTION_TECHNIQUE = 8,
    PLAYER_ACTION_PHOTON_BLAST = 9,
    PLAYER_ACTION_GUARD = 10,
    PLAYER_ACTION_SWITCH_INTERACTION = 12,
    PLAYER_ACTION_HURT = 13,
    PLAYER_ACTION_KNOCKED_DOWN = 14,
    PLAYER_ACTION_DEATH = 15,
    PLAYER_ACTION_SERVICE_HOLD = 16,
    PLAYER_ACTION_REVIVAL = 18,
    PLAYER_ACTION_FREEZE = 19,
    PLAYER_ACTION_WARP = 20,         // 6x55 intra-map warp
    PLAYER_ACTION_SET_POSITION = 21, // 6x56 set position and angle
    PLAYER_ACTION_OFF_FLOOR = 22,
    PLAYER_ACTION_LOBBY_ANIMATION = 23,
    PLAYER_ACTION_LOBBY_CHAIR = 24,
};

// Bits of TObjAction::mode_mask (1 << the action state), as test_action_mask
// takes them.
enum player_action_mask {
    PLAYER_ACTION_MASK_IDLE = 0x2,
    PLAYER_ACTION_MASK_WALK = 0x4,
    PLAYER_ACTION_MASK_RUN = 0x10,
    PLAYER_ACTION_MASK_ATTACK1 = 0x20,
    PLAYER_ACTION_MASK_ATTACK2 = 0x40,
    PLAYER_ACTION_MASK_ATTACK3 = 0x80,
    PLAYER_ACTION_MASK_ATTACK = 0xE0, // any of the three attack stages
    PLAYER_ACTION_MASK_TECHNIQUE = 0x100,
    PLAYER_ACTION_MASK_PHOTON_BLAST = 0x200,
    PLAYER_ACTION_MASK_GUARD = 0x400,
    PLAYER_ACTION_MASK_SWITCH_INTERACTION = 0x1000,
    PLAYER_ACTION_MASK_HURT = 0x2000,
    PLAYER_ACTION_MASK_KNOCKED_DOWN = 0x4000,
    PLAYER_ACTION_MASK_DEATH = 0x8000,
    PLAYER_ACTION_MASK_SERVICE_HOLD = 0x10000,
    PLAYER_ACTION_MASK_REVIVAL = 0x40000,
    PLAYER_ACTION_MASK_FREEZE = 0x80000,
    PLAYER_ACTION_MASK_WARP = 0x100000,
    PLAYER_ACTION_MASK_SET_POSITION = 0x200000,
    PLAYER_ACTION_MASK_OFF_FLOOR = 0x400000,
    PLAYER_ACTION_MASK_LOBBY_ANIMATION = 0x800000,
    PLAYER_ACTION_MASK_LOBBY_CHAIR = 0x1000000,
};

// The phase run_action_state_phase runs on an action state, named after the
// handlers each state has for it. LOCAL and REMOTE are named for who runs them
// (run_control_state_phases): their handlers have no common meaning.
enum player_action_phase {
    PLAYER_ACTION_PHASE_ENTER = 0,
    PLAYER_ACTION_PHASE_UPDATE = 1, // every frame, from run_task
    PLAYER_ACTION_PHASE_INPUT = 2,
    // run last on a player this machine controls: after STATUS_ACTION and INPUT
    // while control_state is LOCAL, after STATUS_ACTION while it is LOCAL_NPC or SCRIPT
    PLAYER_ACTION_PHASE_LOCAL = 3,
    PLAYER_ACTION_PHASE_REQUEST = 5, // sends the packet that enters the state
    PLAYER_ACTION_PHASE_EXIT = 6,
    PLAYER_ACTION_PHASE_STATUS_ACTION = 7,
    PLAYER_ACTION_PHASE_REMOTE = 8, // run instead of the others while control_state is REMOTE
};

#endif
