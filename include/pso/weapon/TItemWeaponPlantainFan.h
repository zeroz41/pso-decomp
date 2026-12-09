#ifndef PSO_WEAPON_TITEMWEAPONPLANTAINFAN_H
#define PSO_WEAPON_TITEMWEAPONPLANTAINFAN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnBasyoSen : public TItemWeapon {
public:
    virtual ~TItemWpnBasyoSen();
    TItemWpnBasyoSen(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual void emit_marker_effects();
};

#endif
