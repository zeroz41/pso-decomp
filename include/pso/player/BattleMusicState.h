#ifndef PSO_PLAYER_BATTLEMUSICSTATE_H
#define PSO_PLAYER_BATTLEMUSICSTATE_H

#include "types.h"
#include "pso/system/data/FlagWord.h"

class TObjPlayer;

// qst_op_start_battlebgm and qst_op_end_battlebgm drive it; for the local player
// update_music runs it each frame and requests the battle music while the
// player's room has active enemies. Flag 1: battle music requested; flag 2: a
// quest holds the music (update_music leaves it alone).
struct BattleMusicState {
    FlagWord flags;
    // countdown to stop_music (see update_music); stop_music sets -1, which is
    // not ticked
    s32 timer;

    BattleMusicState();
    void reset();
    void clear_quest_held();
    void set_quest_held();
    void stop_music();
    void start_music();
    s32 tick_battle_music_timer();
    void update_music(TObjPlayer *player);
    int is_quest_held();
    void set_stop_timer(s32 v);
    void clear_battle_music_request();
    int is_battle_music_requested();
};

#endif
