#ifndef PSO_OBJECT_TDEADSPOTEMITTER_H
#define PSO_OBJECT_TDEADSPOTEMITTER_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include <dolphin/mtx/GeoTypes.h>

class TParticleCtrl;

class TRadPtcl : public TObject {
public:
    TRadPtcl(TObject *parent, Vec *position, TParticleCtrl *emitter, f32 radius);
    virtual ~TRadPtcl();
    virtual void run_task();
    virtual void place_emitter();
    Vec position;
    f32 radius;
    s32 timer;    // frames since the last emitter move (name inferred)
    s32 interval; // frames between moves: 2, TDeadPtcl 8 (name inferred)
    TParticleCtrl *emitter;
};

LAYOUT_ASSERT(TRadPtcl_size, sizeof(TRadPtcl) == 0x38);

#endif
