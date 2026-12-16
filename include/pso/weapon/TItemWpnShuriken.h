#ifndef PSO_WEAPON_TITEMWPNSHURIKEN_H
#define PSO_WEAPON_TITEMWPNSHURIKEN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Flight Cutter.
class TItemWpnShuriken : public TItemWeapon {
public:
    virtual ~TItemWpnShuriken();
    virtual void emit_marker_effects();
    TItemWpnShuriken(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
