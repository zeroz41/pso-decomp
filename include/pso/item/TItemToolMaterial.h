#ifndef PSO_ITEM_TITEMTOOLMATERIAL_H
#define PSO_ITEM_TITEMTOOLMATERIAL_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjStatusUp : public TItemObject {
public:
    TItemObjStatusUp(TObject *parent, TItemData *item);
    virtual ~TItemObjStatusUp();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
