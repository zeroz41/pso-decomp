#ifndef PSO_WEAPON_TITEMWEAPONWAND_H
#define PSO_WEAPON_TITEMWEAPONWAND_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnCane : public TItemWeapon {
public:
    virtual ~TItemWpnCane();
    virtual void emit_marker_effects();
    TItemWpnCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
