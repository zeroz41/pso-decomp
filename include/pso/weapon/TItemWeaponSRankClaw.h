#ifndef PSO_WEAPON_TITEMWEAPONSRANKCLAW_H
#define PSO_WEAPON_TITEMWEAPONSRANKCLAW_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWeaponSRankClaw : public TItemWeaponSRank {
public:
    TItemWeaponSRankClaw(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWeaponSRankClaw();
    virtual void draw_held_model();
};

#endif
