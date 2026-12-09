#ifndef PSO_WEAPON_TITEMWEAPONSRANKCLAW_H
#define PSO_WEAPON_TITEMWEAPONSRANKCLAW_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWpnOnClaw : public TItemWpnOriginalName {
public:
    TItemWpnOnClaw(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnClaw();
    virtual void draw_held_model();
};

#endif
