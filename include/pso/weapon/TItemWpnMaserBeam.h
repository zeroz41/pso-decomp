#ifndef PSO_WEAPON_TITEMWPNMASERBEAM_H
#define PSO_WEAPON_TITEMWPNMASERBEAM_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Maser Beam.
class TItemWpnMaserBeam : public TItemWeapon {
public:
    TItemWpnMaserBeam(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnMaserBeam();
    virtual void emit_marker_effects();
};

#endif
