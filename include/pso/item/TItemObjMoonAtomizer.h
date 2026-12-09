#ifndef PSO_ITEM_TITEMOBJMOONATOMIZER_H
#define PSO_ITEM_TITEMOBJMOONATOMIZER_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjMoonAtomizer : public TItemObject {
public:
    TItemObjMoonAtomizer(TObject *parent, TItemData *item);
    virtual ~TItemObjMoonAtomizer();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
