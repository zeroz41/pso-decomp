#ifndef PSO_SYSTEM_GAMEMODEQUERIES_H
#define PSO_SYSTEM_GAMEMODEQUERIES_H

#include "types.h"

// Nonzero while a quest runs outside challenge mode (play mode 2).
s32 is_game_quest_active();
s32 is_challenge_quest_active(void);
s32 get_game_play_mode(void);
// Nonzero when areas use their Ultimate maps: Ultimate difficulty in episode 1, or after a quest's set_ult_map.
s32 is_ult_map();
// TObjPlayer::is_online and TObjCityDoor_Lobby::is_offline_game are separate members with the same names.
// Nonzero while online (lobby or game).
s32 is_online();
// Nonzero during an offline game.
s32 is_offline_game();
// Views on screen: split_screen_view_count in a split-screen game, otherwise 1.
s32 get_active_view_count();

#endif
