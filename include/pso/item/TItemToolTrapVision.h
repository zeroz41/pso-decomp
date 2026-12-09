#ifndef PSO_ITEM_TITEMTOOLTRAPVISION_H
#define PSO_ITEM_TITEMTOOLTRAPVISION_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjTrapVision : public TItemObject {
public:
    TItemObjTrapVision(TObject *parent, TItemData *item);
    virtual ~TItemObjTrapVision();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
