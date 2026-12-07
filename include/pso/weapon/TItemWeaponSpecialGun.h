#ifndef PSO_WEAPON_TITEMWEAPONSPECIALGUN_H
#define PSO_WEAPON_TITEMWEAPONSPECIALGUN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWeaponSpecialGun : public TItemWeapon {
public:
    virtual ~TItemWeaponSpecialGun();
    TItemWeaponSpecialGun(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
