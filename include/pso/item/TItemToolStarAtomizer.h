#ifndef PSO_ITEM_TITEMTOOLSTARATOMIZER_H
#define PSO_ITEM_TITEMTOOLSTARATOMIZER_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjStarAtomizer : public TItemObject {
public:
    TItemObjStarAtomizer(TObject *parent, TItemData *item);
    virtual ~TItemObjStarAtomizer();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
