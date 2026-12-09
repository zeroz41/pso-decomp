#ifndef PSO_WEAPON_TITEMWEAPONCADUCEUS_H
#define PSO_WEAPON_TITEMWEAPONCADUCEUS_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The weapon class whose emit_marker_effects launches TTecFoie.
class TItemWpnCaduseus : public TItemWeapon {
public:
    virtual ~TItemWpnCaduseus();
    TItemWpnCaduseus(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual void emit_marker_effects();
};

#endif
