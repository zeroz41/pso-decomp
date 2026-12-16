#ifndef PSO_ITEM_TITEMRANDOMFREEZE_H
#define PSO_ITEM_TITEMRANDOMFREEZE_H
#include "types.h"
#include "pso/item/TItemTimerEvent.h"

// The freeze curse timer (its constructor was freeze_curse_timer_ct): every
// period frames it applies the curse with probability chance.
class TItemRandomFreeze : public TItemTimerEvent {
public:
    TItemRandomFreeze(TItemHeapObject *parent, u16 client, s32 period, f32 rate);
    virtual void apply_effect();
    virtual ~TItemRandomFreeze();
    f32 chance;
};

LAYOUT_ASSERT(TItemRandomFreeze_size, sizeof(TItemRandomFreeze) == 0x30);

#endif
