#ifndef PSO_ITEM_TITEMTOOLADDSLOT_H
#define PSO_ITEM_TITEMTOOLADDSLOT_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjAddSlot : public TItemObject {
public:
    TItemObjAddSlot(TObject *parent, TItemData *item);
    virtual ~TItemObjAddSlot();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
