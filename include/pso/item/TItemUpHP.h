#ifndef PSO_ITEM_TITEMUPHP_H
#define PSO_ITEM_TITEMUPHP_H
#include "types.h"
#include "pso/item/TItemTimerEvent.h"

class TItemUpHP : public TItemTimerEvent {
public:
    TItemUpHP(TItemHeapObject *parent, u16 client, s32 period);
    virtual void apply_effect();
    virtual ~TItemUpHP();
};

LAYOUT_ASSERT(TItemUpHP_size, sizeof(TItemUpHP) == 0x2C);

#endif
