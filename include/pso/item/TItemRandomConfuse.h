#ifndef PSO_ITEM_TITEMRANDOMCONFUSE_H
#define PSO_ITEM_TITEMRANDOMCONFUSE_H
#include "types.h"
#include "pso/item/TItemTimerEvent.h"

// The confusion curse timer (its constructor was confusion_curse_timer_ct): every
// period frames it applies the curse with probability chance.
class TItemRandomConfuse : public TItemTimerEvent {
public:
    TItemRandomConfuse(TItemHeapObject *parent, u16 client, s32 period, f32 rate);
    virtual void apply_effect();
    virtual ~TItemRandomConfuse();
    f32 chance;
};

LAYOUT_ASSERT(TItemRandomConfuse_size, sizeof(TItemRandomConfuse) == 0x30);

#endif
