#ifndef PSO_ITEM_TITEMDOWNHP_H
#define PSO_ITEM_TITEMDOWNHP_H
#include "types.h"
#include "pso/item/TItemTimerEvent.h"

class TItemDownHP : public TItemTimerEvent {
public:
    TItemDownHP(TItemHeapObject *parent, u16 client, s32 period);
    virtual void apply_effect();
    virtual ~TItemDownHP();
    virtual void advance_timer();
};

LAYOUT_ASSERT(TItemDownHP_size, sizeof(TItemDownHP) == 0x2C);

#endif
