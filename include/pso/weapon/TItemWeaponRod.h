#ifndef PSO_WEAPON_TITEMWEAPONROD_H
#define PSO_WEAPON_TITEMWEAPONROD_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Made by TItemWpnRod::create (weapon_factory_table+0x2C).
class TItemWpnRod : public TItemWeapon {
public:
    virtual ~TItemWpnRod();
    TItemWpnRod(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
