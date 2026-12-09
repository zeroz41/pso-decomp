#ifndef PSO_WEAPON_TITEMWEAPONSRANKBLADE_H
#define PSO_WEAPON_TITEMWEAPONSRANKBLADE_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWpnOnBlade : public TItemWpnOriginalName {
public:
    TItemWpnOnBlade(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnBlade();
};

#endif
