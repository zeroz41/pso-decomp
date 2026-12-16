#ifndef PSO_ITEM_TITEMUPPB_H
#define PSO_ITEM_TITEMUPPB_H
#include "types.h"
#include "pso/item/TItemTimerEvent.h"

class TItemUpPB : public TItemTimerEvent {
public:
    TItemUpPB(TItemHeapObject *parent, u16 client, s32 period);
    virtual void apply_effect();
    virtual ~TItemUpPB();
};

LAYOUT_ASSERT(TItemUpPB_size, sizeof(TItemUpPB) == 0x2C);

#endif
