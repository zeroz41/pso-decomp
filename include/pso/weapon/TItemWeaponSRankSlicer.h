#ifndef PSO_WEAPON_TITEMWEAPONSRANKSLICER_H
#define PSO_WEAPON_TITEMWEAPONSRANKSLICER_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWpnOnSlicer : public TItemWpnOriginalName {
public:
    TItemWpnOnSlicer(TObject *parent, TItemData *item);
    virtual ~TItemWpnOnSlicer();
    virtual void emit_marker_effects();
};

TItem *create_s_rank_slicer_weapon(TItemData *item);

#endif
