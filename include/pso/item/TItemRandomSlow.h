#ifndef PSO_ITEM_TITEMRANDOMSLOW_H
#define PSO_ITEM_TITEMRANDOMSLOW_H
#include "types.h"
#include "pso/item/TItemTimerEvent.h"

// The slow curse timer (its constructor was slow_curse_timer_ct): every
// period frames it applies the curse with probability chance.
class TItemRandomSlow : public TItemTimerEvent {
public:
    TItemRandomSlow(TItemHeapObject *parent, u16 client, s32 period, f32 rate);
    virtual void apply_effect();
    virtual ~TItemRandomSlow();
    f32 chance;
};

LAYOUT_ASSERT(TItemRandomSlow_size, sizeof(TItemRandomSlow) == 0x30);

#endif
