#ifndef PSO_PLAYER_TBGMVOLOFS_H
#define PSO_PLAYER_TBGMVOLOFS_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/player/BattleRanking.h"

class TBgmVolOfs : public TObject {
public:
    TBgmVolOfs(TObject *parent, s32 gain, s32 duration);
    virtual ~TBgmVolOfs();
    virtual void run_task();
    s32 countdown;
    s32 gain_offset;
};

LAYOUT_ASSERT(TBgmVolOfs_size, sizeof(TBgmVolOfs) == 0x24);

extern "C" TBgmVolOfs *bgm_vol_ofs;

// The rankings of the running battle: the split-screen table in split screen, else the network duel table.
BattleRanking *get_battle_rankings(void);

void show_duel_result_window(s32 gain, s32 duration);

// The battle music gain task show_duel_result_window runs; its dtor and clear_duel_result_window clear it.
extern TBgmVolOfs *duel_result_window;

inline void clear_duel_result_window() {
    duel_result_window = NULL;
}

#endif
