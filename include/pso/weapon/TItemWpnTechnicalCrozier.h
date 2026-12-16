#ifndef PSO_WEAPON_TITEMWPNTECHNICALCROZIER_H
#define PSO_WEAPON_TITEMWPNTECHNICALCROZIER_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Technical Crozier.
class TItemWpnTechnicalCrozier : public TItemWeapon {
public:
    virtual ~TItemWpnTechnicalCrozier();
    virtual void emit_marker_effects();
    TItemWpnTechnicalCrozier(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
