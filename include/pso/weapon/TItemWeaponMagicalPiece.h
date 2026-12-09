#ifndef PSO_WEAPON_TITEMWEAPONMAGICALPIECE_H
#define PSO_WEAPON_TITEMWEAPONMAGICALPIECE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Weapon class (old ctor name init_variant_34), made by
// TItemWpnMagicalPiece::create.
class TItemWpnMagicalPiece : public TItemWeapon {
public:
    virtual ~TItemWpnMagicalPiece();
    virtual void emit_marker_effects();
    TItemWpnMagicalPiece(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
