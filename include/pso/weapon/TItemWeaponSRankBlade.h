#ifndef PSO_WEAPON_TITEMWEAPONSRANKBLADE_H
#define PSO_WEAPON_TITEMWEAPONSRANKBLADE_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWeaponSRankBlade : public TItemWeaponSRank {
public:
    TItemWeaponSRankBlade(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWeaponSRankBlade();
};

#endif
