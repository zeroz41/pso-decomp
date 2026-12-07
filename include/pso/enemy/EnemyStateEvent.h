#ifndef PSO_ENEMY_ENEMYSTATEEVENT_H
#define PSO_ENEMY_ENEMYSTATEEVENT_H

// The second argument of dispatch_action(state, event): what the state's handler is asked to do.
enum EnemyStateEvent {
    ENEMY_STATE_UPDATE = 0,
    // In place of ENEMY_STATE_AI_DECIDE while a pad drives the boss: De Rol Le and Barba Ray after the debug pad's R
    // button (their handlers then move to the DEBUG_PAD_INPUT state), the Dragon after the pad_dragon quest opcode
    // (its handlers share the ENEMY_STATE_PLAYER_DECIDE path).
    ENEMY_STATE_PAD_DECIDE = 2,
    // Sent before the update on every frame the state did not just change: the handler tests its conditions and
    // moves to the next state.
    ENEMY_STATE_DECIDE = 3,
    ENEMY_STATE_ENTER = 4,
    ENEMY_STATE_LEAVE = 5,
    // The bosses' events. A state change goes out as a packet: the sender prepares what the packet carries, the
    // receiver takes it over before it enters the state.
    ENEMY_STATE_SEND_REQUEST = 6,
    ENEMY_STATE_RECEIVE_REQUEST = 7,
    // Every frame before the update, only on the client that runs the boss's actions.
    ENEMY_STATE_OWNER_UPDATE = 8,
    // The state picks what comes next: from the action sequence, or from the pad of the player who controls the boss.
    ENEMY_STATE_AI_DECIDE = 9,
    ENEMY_STATE_PLAYER_DECIDE = 11,
};

#endif
