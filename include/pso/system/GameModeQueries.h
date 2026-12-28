#ifndef PSO_SYSTEM_GAMEMODEQUERIES_H
#define PSO_SYSTEM_GAMEMODEQUERIES_H

#include "types.h"

// get_game_play_mode: challenge while a challenge runs, battle while battle rules are on, otherwise normal.
enum game_play_mode_id { GAME_PLAY_MODE_NORMAL = 0, GAME_PLAY_MODE_CHALLENGE = 1, GAME_PLAY_MODE_BATTLE = 2 };

// Nonzero while a quest runs in battle mode.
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
// The flag behind is_ult_map, set by set_ult_map and cleared by clear_ult_map.
int get_ult_map_flag();
// Views on screen: split_screen_view_count in a split-screen game, otherwise 1.
s32 get_active_view_count();
// Same result as is_split_screen(), which returns 0 or 1.
s32 is_split_screen_active(void);

#endif
