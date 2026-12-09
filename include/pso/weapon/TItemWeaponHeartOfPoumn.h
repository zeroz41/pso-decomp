#ifndef PSO_WEAPON_TITEMWEAPONHEARTOFPOUMN_H
#define PSO_WEAPON_TITEMWEAPONHEARTOFPOUMN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnNaganoClaw : public TItemWeapon {
public:
    TItemWpnNaganoClaw(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnNaganoClaw();
    virtual void draw_held_model();
};

#endif
