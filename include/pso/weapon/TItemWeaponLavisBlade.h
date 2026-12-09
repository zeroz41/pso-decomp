#ifndef PSO_WEAPON_TITEMWEAPONLAVISBLADE_H
#define PSO_WEAPON_TITEMWEAPONLAVISBLADE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnLavisBlade : public TItemWeapon {
public:
    TItemWpnLavisBlade(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnLavisBlade();
    virtual void emit_marker_effects();
};

#endif
