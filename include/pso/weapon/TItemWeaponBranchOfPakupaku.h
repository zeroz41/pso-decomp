#ifndef PSO_WEAPON_TITEMWEAPONBRANCHOFPAKUPAKU_H
#define PSO_WEAPON_TITEMWEAPONBRANCHOFPAKUPAKU_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnChaoBranch : public TItemWeapon {
public:
    virtual ~TItemWpnChaoBranch();
    virtual void emit_marker_effects();
    TItemWpnChaoBranch(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
