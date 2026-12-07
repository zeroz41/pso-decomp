#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTCTRL_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTCTRL_H

#include "types.h"
#include "pso/system/task/TObject.h"

class TBoss3VoloptCtrl : public TObject {
public:
    // phase: the task sets up the arena when the floor is entered without the fight (init_boss3_area
    // creates it either way; it destroys itself if the fight has started).
    enum phase_id {
        PHASE_DESTROY = -1,
        PHASE_START = 0,
        PHASE_COUNTDOWN = 1,
        PHASE_RELEASE_PLAYERS = 2,
    };

    // What dispatch_state unhides of the room's set objects, named after the situation its callers pass it in:
    // TBoss3Volopt::handle_defeat when Vol Opt is defeated, run_task when the arena is entered without the fight
    // (offline, one screen). The seal is STORY_FLAG_RUINS_SEAL_OPEN.
    enum state_id {
        STATE_DEFEATED_ONLINE = 0,
        STATE_DEFEATED_SEAL_CLOSED = 1,
        STATE_DEFEATED_SEAL_OPEN = 2,
        STATE_NO_FIGHT_SEAL_CLOSED = 3,
        STATE_NO_FIGHT_SEAL_OPEN = 4,
        STATE_DEFEATED_SPLIT_SCREEN = 5,
    };

    TBoss3VoloptCtrl();
    virtual ~TBoss3VoloptCtrl();
    virtual void run_task();
    static void dispatch_state(state_id state);

    s32 countdown;
    phase_id phase;
};

LAYOUT_ASSERT(TBoss3VoloptCtrl_size, sizeof(TBoss3VoloptCtrl) == 0x24);

#endif
