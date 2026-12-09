#ifndef PSO_ITEM_TITEMDOWNTP_H
#define PSO_ITEM_TITEMDOWNTP_H
#include "types.h"
#include "pso/item/TItemTimerEvent.h"

class TItemDownTP : public TItemTimerEvent {
public:
    TItemDownTP(TItemHeapObject *parent, u16 client, s32 period);
    virtual void apply_effect();
    virtual ~TItemDownTP();
    virtual void advance_timer();
};

LAYOUT_ASSERT(TItemDownTP_size, sizeof(TItemDownTP) == 0x2C);

#endif
