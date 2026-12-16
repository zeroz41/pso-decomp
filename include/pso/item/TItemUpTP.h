#ifndef PSO_ITEM_TITEMUPTP_H
#define PSO_ITEM_TITEMUPTP_H
#include "types.h"
#include "pso/item/TItemTimerEvent.h"

class TItemUpTP : public TItemTimerEvent {
public:
    TItemUpTP(TItemHeapObject *parent, u16 client, s32 period);
    virtual void apply_effect();
    virtual ~TItemUpTP();
};

LAYOUT_ASSERT(TItemUpTP_size, sizeof(TItemUpTP) == 0x2C);

#endif
