#ifndef PSO_ITEM_TITEMOBJTECBOOK_H
#define PSO_ITEM_TITEMOBJTECBOOK_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjTecBook : public TItemObject {
public:
    TItemObjTecBook(TObject *parent, TItemData *item);
    virtual ~TItemObjTecBook();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
