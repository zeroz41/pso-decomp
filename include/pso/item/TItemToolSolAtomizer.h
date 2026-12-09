#ifndef PSO_ITEM_TITEMTOOLSOLATOMIZER_H
#define PSO_ITEM_TITEMTOOLSOLATOMIZER_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjSolAtomizer : public TItemObject {
public:
    TItemObjSolAtomizer(TObject *parent, TItemData *item);
    virtual ~TItemObjSolAtomizer();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
