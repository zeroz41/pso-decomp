#ifndef PSO_UI_WINDOW_TWINDOWITEMTEAMSTATUS_H
#define PSO_UI_WINDOW_TWINDOWITEMTEAMSTATUS_H

#include "types.h"
#include "pso/ui/window/TWindowItemCursor.h"
struct TypeLayoutRecord;

// One game of the game list: the lock icon, the game name, its episode, mode and difficulty
// columns and the player count (LAYOUT_RECORD_GAME_LIST_ROW in init_window_layout_entries).
class TWindowItemTeamStatus : public TWindowItemCursor {
public:
    s32 index;
    s8 icon;
    s8 episode;
    s8 mode;
    s8 difficulty;
    s8 player_count;
    s8 max_players;
    char *text;

    TWindowItemTeamStatus(TypeLayoutRecord *rec, s32 client);
    virtual ~TWindowItemTeamStatus();
    virtual void update();
    virtual void render(WindowDrawContext *context);
    void fill(s32 locked, const char *name, s8 player_count, s8 max_players, s8 difficulty, s8 mode, s8 episode,
              s32 index);
    const char *get_difficulty_name(s8 difficulty);
    const char *get_game_mode_name(s8 mode);
    const char *get_episode_name(s8 episode);
    int get_flag_4_bit();
};

LAYOUT_ASSERT(TWindowItemTeamStatus_size, sizeof(TWindowItemTeamStatus) == 0x28);

#endif
