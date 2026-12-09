#ifndef PSO_WEAPON_TITEMWEAPONSRANKGUN_H
#define PSO_WEAPON_TITEMWEAPONSRANKGUN_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWpnOnHandGun : public TItemWpnOriginalName {
public:
    TItemWpnOnHandGun(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnHandGun();
};

#endif
