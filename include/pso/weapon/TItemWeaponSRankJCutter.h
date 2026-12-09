#ifndef PSO_WEAPON_TITEMWEAPONSRANKJCUTTER_H
#define PSO_WEAPON_TITEMWEAPONSRANKJCUTTER_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWpnOnShuriken : public TItemWpnOriginalName {
public:
    TItemWpnOnShuriken(TObject *parent, TItemData *item);
    virtual ~TItemWpnOnShuriken();
    virtual void emit_marker_effects();
};

TItem *create_s_rank_j_cutter_weapon(TItemData *item);
void enlarge_s_rank_j_cutter_blade(TObject *object);

#endif
