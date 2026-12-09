#ifndef PSO_WEAPON_TITEMWEAPONFLOWERBOUQUET_H
#define PSO_WEAPON_TITEMWEAPONFLOWERBOUQUET_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnBouquet : public TItemWeapon {
public:
    virtual ~TItemWpnBouquet();
    virtual void emit_marker_effects();
    TItemWpnBouquet(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
