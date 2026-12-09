#ifndef PSO_ITEM_TITEMOBJTPRECOVER_H
#define PSO_ITEM_TITEMOBJTPRECOVER_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjTpRecover : public TItemObject {
public:
    TItemObjTpRecover(TObject *parent, TItemData *item);
    virtual ~TItemObjTpRecover();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
    // The TP the three kinds give (by item index).
    s16 get_max_tp();
    s16 calc_large_tp();
    s16 calc_small_tp();
};

#endif
