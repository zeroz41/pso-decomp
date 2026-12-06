#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTCTRL_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTCTRL_H

#include "types.h"
#include "pso/system/task/TObject.h"

// TBoss3VoloptCtrl::phase: the task sets up the arena when the floor is entered without the fight (init_boss3_area
// creates it either way; it destroys itself if the fight has started).
enum TBoss3VoloptCtrl_phase {
    VOLOPT_CTRL_PHASE_DESTROY = -1,
    VOLOPT_CTRL_PHASE_START = 0,
    VOLOPT_CTRL_PHASE_COUNTDOWN = 1,
    VOLOPT_CTRL_PHASE_RELEASE_PLAYERS = 2,
};

// What dispatch_state unhides of the room's set objects, named after the situation its callers pass it in:
// TBoss3Volopt::update_phase when Vol Opt is defeated, run_task when the arena is entered without the fight
// (offline, one screen). The seal is STORY_FLAG_RUINS_SEAL_OPEN.
enum TBoss3VoloptCtrl_state {
    VOLOPT_CTRL_STATE_DEFEATED_ONLINE = 0,
    VOLOPT_CTRL_STATE_DEFEATED_SEAL_CLOSED = 1,
    VOLOPT_CTRL_STATE_DEFEATED_SEAL_OPEN = 2,
    VOLOPT_CTRL_STATE_NO_FIGHT_SEAL_CLOSED = 3,
    VOLOPT_CTRL_STATE_NO_FIGHT_SEAL_OPEN = 4,
    VOLOPT_CTRL_STATE_DEFEATED_SPLIT_SCREEN = 5,
};

class TBoss3VoloptCtrl : public TObject {
public:
    TBoss3VoloptCtrl();
    virtual ~TBoss3VoloptCtrl();
    virtual void run_task();
    static void dispatch_state(TBoss3VoloptCtrl_state state);

    s32 countdown;
    TBoss3VoloptCtrl_phase phase;
};

LAYOUT_ASSERT(TBoss3VoloptCtrl_size, sizeof(TBoss3VoloptCtrl) == 0x24);

#endif
