#ifndef PSO_WEAPON_TITEMWEAPONTWINCHAKRAM_H
#define PSO_WEAPON_TITEMWEAPONTWINCHAKRAM_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Made by TItemWpnChacram::create.
class TItemWpnChacram : public TItemWeapon {
public:
    virtual ~TItemWpnChacram();
    TItemWpnChacram(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
