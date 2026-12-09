#ifndef PSO_ITEM_TITEMTOOLMATE_H
#define PSO_ITEM_TITEMTOOLMATE_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjHpRecover : public TItemObject {
public:
    TItemObjHpRecover(TObject *parent, TItemData *item);
    virtual ~TItemObjHpRecover();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
