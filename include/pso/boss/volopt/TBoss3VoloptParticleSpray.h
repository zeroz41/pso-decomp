#ifndef PSO_BOSS_VOLOPT_TBOSS3VOLOPTPARTICLESPRAY_H
#define PSO_BOSS_VOLOPT_TBOSS3VOLOPTPARTICLESPRAY_H

#include "types.h"
#include "pso/system/NinjaTypes.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx.h>

// Sprays the particle effect effect_id around pos for lifetime frames: rate
// particles per frame, each up to spread away in a random direction.
class TEdgeEff : public TObject {
public:
    s32 effect_id;
    s32 lifetime;
    f32 rate;
    f32 pending;
    Vec pos;
    Angle3 rotation;
    f32 spread;

    TEdgeEff(Vec *pos, s32 effect_id, s32 lifetime, s32 *rotation, f32 rate, f32 spread);
    virtual ~TEdgeEff();
    virtual void run_task();
};

LAYOUT_ASSERT(TEdgeEff_size, sizeof(TEdgeEff) == 0x48);

#endif
