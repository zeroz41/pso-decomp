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

// Offsets the music volume by gain for duration frames, fading back over the last 15.
void start_bgm_volume_offset(s32 gain, s32 duration);

// The running music gain task (start_bgm_volume_offset makes it); its dtor and clear_bgm_volume_offset_task clear it.
extern TBgmVolOfs *bgm_volume_offset_task;

inline void clear_bgm_volume_offset_task() {
    bgm_volume_offset_task = NULL;
}

#endif
