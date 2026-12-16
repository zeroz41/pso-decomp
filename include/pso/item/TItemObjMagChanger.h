#ifndef PSO_ITEM_TITEMOBJMAGCHANGER_H
#define PSO_ITEM_TITEMOBJMAGCHANGER_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjMagChanger : public TItemObject {
public:
    TItemObjMagChanger(TObject *parent, TItemData *item);
    virtual ~TItemObjMagChanger();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
