#ifndef PSO_OBJECT_TDEADSPOTGROUNDEMITTER_H
#define PSO_OBJECT_TDEADSPOTGROUNDEMITTER_H
#include "types.h"
#include "pso/object/TDeadSpotEmitter.h"

class TDeadPtcl : public TRadPtcl {
public:
    TDeadPtcl(TObject *parent, Vec *position, TParticleCtrl *emitter, f32 radius);
    virtual ~TDeadPtcl();
    virtual void place_emitter();
};

LAYOUT_ASSERT(TDeadPtcl_size, sizeof(TDeadPtcl) == 0x38);

#endif
