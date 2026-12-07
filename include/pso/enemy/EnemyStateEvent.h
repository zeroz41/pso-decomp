#ifndef PSO_ENEMY_ENEMYSTATEEVENT_H
#define PSO_ENEMY_ENEMYSTATEEVENT_H

// The second argument of dispatch_action(state, event): what the state's handler is asked to do.
enum EnemyStateEvent {
    ENEMY_STATE_UPDATE = 0,
    // The bosses' decide in the debug run mode (and, for the dragons, after the quest opcode pad_dragon), sent
    // instead of AI_DECIDE: the state picks what comes next from a spare controller port (De Rol Le and Barba Ray:
    // the second, the dragons: the third).
    ENEMY_STATE_DEBUG_DECIDE = 2,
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
