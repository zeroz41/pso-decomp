#ifndef PSO_WEAPON_TITEMWEAPONFLIGHTCUTTER_H
#define PSO_WEAPON_TITEMWEAPONFLIGHTCUTTER_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnShuriken : public TItemWeapon {
public:
    virtual ~TItemWpnShuriken();
    virtual void emit_marker_effects();
    TItemWpnShuriken(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
