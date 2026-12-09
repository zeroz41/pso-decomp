#ifndef PSO_WEAPON_TITEMWEAPONELYSION_H
#define PSO_WEAPON_TITEMWEAPONELYSION_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The weapon class whose emit_marker_effects launches TTecFoie at joint 1
// Made by TItemWpnMagicSaber::create.
class TItemWpnMagicSaber : public TItemWeapon {
public:
    virtual ~TItemWpnMagicSaber();
    virtual void emit_marker_effects();
    TItemWpnMagicSaber(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
