#ifndef PSO_ITEM_TITEMTOOLSTATUSCURE_H
#define PSO_ITEM_TITEMTOOLSTATUSCURE_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemToolStatusCure : public TItemObject {
public:
    TItemToolStatusCure(TObject *parent, TItemData *item);
    virtual ~TItemToolStatusCure();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
