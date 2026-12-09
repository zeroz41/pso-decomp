#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTSWEEPLINE_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTSWEEPLINE_H

#include "types.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx.h>

// A line Vol Opt draws from one point towards another; it sweeps sideways
// (rotation_y += sweep_speed) until its lifetime runs out.
class TEffVoloptCageLaser : public TObject {
public:
    Vec *from;
    Vec *to;
    s32 lifetime;
    s32 rotation_x;
    s32 rotation_y;
    u8 pad_30[0x8];
    s32 sweep_speed;
    u8 pad_3c[0x4];
    f32 length;

    TEffVoloptCageLaser(Vec *from, Vec *to, s32 spread, s32 lifetime);
    virtual ~TEffVoloptCageLaser();
    virtual void run_task();
    virtual void render();
};

LAYOUT_ASSERT(TEffVoloptCageLaser_size, sizeof(TEffVoloptCageLaser) == 0x44);

#endif
