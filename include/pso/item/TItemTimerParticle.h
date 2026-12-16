#ifndef PSO_ITEM_TITEMTIMERPARTICLE_H
#define PSO_ITEM_TITEMTIMERPARTICLE_H
#include "types.h"
#include "pso/item/TItemTimerEvent.h"

class TItemTimerParticle : public TItemTimerEvent {
public:
    // The armor particle timer (TItemProArmorParticle::on_equip): plays
    // particle on the client's player every duration frames.
    TItemTimerParticle(TItemHeapObject *parent, u16 client, s32 duration, s32 particle);
    virtual void apply_effect();
    virtual ~TItemTimerParticle();
    s32 particle_id;
};

LAYOUT_ASSERT(TItemTimerParticle_size, sizeof(TItemTimerParticle) == 0x30);

#endif
