#ifndef PSO_WEAPON_TITEMWEAPONELYSION_H
#define PSO_WEAPON_TITEMWEAPONELYSION_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The weapon class whose emit_marker_effects launches TTecFoie at joint 1
// Made by TItemWeaponElysion::create.
class TItemWeaponElysion : public TItemWeapon {
public:
    virtual ~TItemWeaponElysion();
    virtual void emit_marker_effects();
    TItemWeaponElysion(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
