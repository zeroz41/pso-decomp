#ifndef PSO_WEAPON_TITEMWEAPONMASERBEAM_H
#define PSO_WEAPON_TITEMWEAPONMASERBEAM_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWeaponMaserBeam : public TItemWeapon {
public:
    TItemWeaponMaserBeam(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWeaponMaserBeam();
    virtual void emit_marker_effects();
};

#endif
