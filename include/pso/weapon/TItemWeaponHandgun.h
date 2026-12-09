#ifndef PSO_WEAPON_TITEMWEAPONHANDGUN_H
#define PSO_WEAPON_TITEMWEAPONHANDGUN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Made by TItemWpnHandGun::create.
class TItemWpnHandGun : public TItemWeapon {
public:
    virtual ~TItemWpnHandGun();
    virtual void update_weapon();
    TItemWpnHandGun(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

// Made by TItemWeaponSuppressedGun::create. No destructor of its own: the
// compiler's comes last in the TU.
class TItemWeaponSuppressedGun : public TItemWeapon {
public:
    TItemWeaponSuppressedGun(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
