#ifndef PSO_WEAPON_TITEMWEAPONSPECIALGUN_H
#define PSO_WEAPON_TITEMWEAPONSPECIALGUN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnAnoRifle : public TItemWeapon {
public:
    virtual ~TItemWpnAnoRifle();
    TItemWpnAnoRifle(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
