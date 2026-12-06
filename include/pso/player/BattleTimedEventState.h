#ifndef PSO_PLAYER_BATTLETIMEDEVENTSTATE_H
#define PSO_PLAYER_BATTLETIMEDEVENTSTATE_H

// timed_event_state of both battle controllers (TPlayerBattleCtrl::update_battle_sync,
// TPlayerBattleCtrl4P::update_timed_events).
enum battle_timed_event_state {
    BATTLE_TIMED_EVENT_WAIT = 0,           // until a battle_event_second_table second comes up
    BATTLE_TIMED_EVENT_COLLECT_SCORES = 1, // request_timed_event; online, until every player's score report is in
    BATTLE_TIMED_EVENT_SHOW_SCORES = 2,    // the "SCORE" ranking lines, then back to waiting
};

#endif
