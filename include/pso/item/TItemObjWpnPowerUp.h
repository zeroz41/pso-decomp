#ifndef PSO_ITEM_TITEMOBJWPNPOWERUP_H
#define PSO_ITEM_TITEMOBJWPNPOWERUP_H
#include "types.h"
#include "pso/item/TItemObject.h"

class TItemObjWpnPowerUp : public TItemObject {
public:
    TItemObjWpnPowerUp(TObject *parent, TItemData *item);
    virtual ~TItemObjWpnPowerUp();
    virtual void apply_use_effect();
    static TItem *create(TItemData *item);
};

#endif
