#ifndef PSO_ITEM_TITEMTOOLTELEPIPE_H
#define PSO_ITEM_TITEMTOOLTELEPIPE_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjTeleport : public TItemObject {
public:
    TItemObjTeleport(TObject *parent, TItemData *item);
    virtual ~TItemObjTeleport();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
