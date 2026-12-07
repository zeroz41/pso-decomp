#ifndef PSO_BOSS_DEROLLE_TBOSS2FLOORMINE_H
#define PSO_BOSS_DEROLLE_TBOSS2FLOORMINE_H
#include "types.h"
#include "pso/boss/derolle/TBoss2Mine.h"

class TBoss2FloorMine : public TBoss2Mine {
public:
    // state_armed's steps (TBoss2Mine::step).
    enum armed_step_id {
        ARMED_STEP_OPEN_SPIKES = 0, // until the spikes are fully open
        ARMED_STEP_COUNTDOWN = 1,   // runs `timer` down, flashing faster as it runs out
        ARMED_STEP_DONE = 2,        // the mine explodes
    };

    TBoss2FloorMine(TObject *parent, u16 entity_id, s32 set_index);
    virtual ~TBoss2FloorMine();
    virtual void state_launch(s32 reason);
    virtual void state_armed(s32 reason);
    virtual void update_body_colliders();
};

LAYOUT_ASSERT(TBoss2FloorMine_size, sizeof(TBoss2FloorMine) == 0x3F0);

#endif
