#ifndef PSO_UI_WINDOW_TWINDOWSETLEVELUP_H
#define PSO_UI_WINDOW_TWINDOWSETLEVELUP_H

#include "pso/player/PlayerRequirementStats.h"
#include "pso/system/task/TObject.h"
#include "types.h"

// Prints a player's level-up messages one per 0x16 ticks: the new level, then each gain
// ("HP +n", "TP +n", "<stat> +n") that is above zero.
class TWindowSetLevelUp : public TObject {
public:
    // The states of update_stat_messages: the next message to print.
    enum state_id {
        STATE_INIT = 0,
        STATE_LEVEL = 1,
        STATE_HP = 2,
        STATE_TP = 3,
        STATE_ATP = 4,
        STATE_DFP = 5,
        STATE_MST = 6,
        STATE_ATA = 7,
        STATE_EVP = 8,
        STATE_DONE = 9,
    };

    TWindowSetLevelUp(TObject *parent, const PlayerLevelStats *stats, s32 client);
    virtual ~TWindowSetLevelUp();
    void update_stat_messages();
    virtual void run_task();
    virtual void render();

public:
    static const char *class_name;

    s8 state;
    u8 pad_1d;
    s16 timer;
    s32 client;
    PlayerLevelStats stat_gains;
    u8 pad_3e[0x2];
};

LAYOUT_ASSERT(TWindowSetLevelUp_size, sizeof(TWindowSetLevelUp) == 0x40);

#endif
