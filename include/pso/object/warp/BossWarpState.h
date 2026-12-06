#ifndef PSO_OBJECT_WARP_BOSSWARPSTATE_H
#define PSO_OBJECT_WARP_BOSSWARPSTATE_H

// The states of TObjWarpBoss and TObjCityMainWarpChallenge (state/next_state, and G_SetBossWarpState_6x6A::state):
// CONFIRM asks "Are you ready?" (TEXT_MENU_TRANSPORTER_CONFIRM_PLAYERS), ACTIVATED shows "The transporter was
// activated." (TEXT_MENU_TRANSPORTER_ACTIVATED) and counts down, AREA_TRANSFER sends the local player on,
// BATTLE_IN_NEXT_AREA shows "Battle going on in the next area." (TEXT_MENU_TRANSPORTER_BATTLE_IN_NEXT_AREA) while a
// player is on the destination floor, WAIT_FLOOR_SWITCH waits for the key_id floor switch.
enum boss_warp_state {
    BOSS_WARP_STATE_CONFIRM = 0,
    BOSS_WARP_STATE_ACTIVATED = 1,
    BOSS_WARP_STATE_AREA_TRANSFER = 2,
    BOSS_WARP_STATE_BATTLE_IN_NEXT_AREA = 3,
    BOSS_WARP_STATE_WAIT_FLOOR_SWITCH = 4,
};

// The state_step values every state handler shares: run_task runs the handler once with LEAVE before it switches
// state, then from ENTER; RUN is the running step of handlers that have only one, the other handlers' steps are
// their own (the boss_warp_*_step enums below).
enum boss_warp_step {
    BOSS_WARP_STEP_LEAVE = -1,
    BOSS_WARP_STEP_ENTER = 0,
    BOSS_WARP_STEP_RUN = 1,
};

// The steps of the CONFIRM state handler (update_challenge_state, update_warp_confirmation) after ENTER.
enum boss_warp_confirm_step {
    BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER = 1,       // until the local player stands in warp_range
    BOSS_WARP_CONFIRM_STEP_ASK = 2,               // the "Are you ready?" yes/no window
    BOSS_WARP_CONFIRM_STEP_RELEASE = 3,           // releases the player's hold after a no or a cancel
    BOSS_WARP_CONFIRM_STEP_WAIT_PLAYER_LEAVE = 4, // until the player leaves warp_range
    BOSS_WARP_CONFIRM_STEP_SENT = 5,              // the next state went out in a 6x6A: waits for it
};

// The steps of the ACTIVATED state handler (update_warp_sequence, update_warp_state) after ENTER.
enum boss_warp_activated_step {
    BOSS_WARP_ACTIVATED_STEP_COUNTDOWN = 1, // counts warp_countdown down until everyone is in range or it ends
    BOSS_WARP_ACTIVATED_STEP_SENT = 2,      // AREA_TRANSFER went out in a 6x6A: waits for it
};

// The steps of the AREA_TRANSFER state handler (update_area_transfer, update_state) after ENTER.
enum boss_warp_transfer_step {
    BOSS_WARP_TRANSFER_STEP_WAIT = 1,   // sends the local player on, or waits for state_timer to run out
    BOSS_WARP_TRANSFER_STEP_FINISH = 2, // switches to BATTLE_IN_NEXT_AREA
};

// state_flags bits (TObjWarpBoss, TObjCityMainWarpChallenge).
enum boss_warp_flag {
    BOSS_WARP_FLAG_HOLD_STATE = 0x1, // run_task does not switch state to next_state while it is set (AREA_TRANSFER)
};

#endif
