#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTLINE_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTLINE_H

#include "types.h"
#include "pso/boss/volopt/TBoss3VoloptSweepLine.h"

// A line Vol Opt draws between two points.
class TEffVoloptLaser : public TObject {
public:
    Vec *from;
    Vec *to;
    u8 pad_24[0x4];

    TEffVoloptLaser(Vec *from, Vec *to);
    virtual ~TEffVoloptLaser();
    virtual void run_task();
    virtual void render();
};

LAYOUT_ASSERT(TEffVoloptLaser_size, sizeof(TEffVoloptLaser) == 0x28);

#endif
