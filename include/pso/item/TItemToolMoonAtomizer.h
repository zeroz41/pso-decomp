#ifndef PSO_ITEM_TITEMTOOLMOONATOMIZER_H
#define PSO_ITEM_TITEMTOOLMOONATOMIZER_H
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
