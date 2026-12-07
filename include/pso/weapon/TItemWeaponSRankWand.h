#ifndef PSO_WEAPON_TITEMWEAPONSRANKWAND_H
#define PSO_WEAPON_TITEMWEAPONSRANKWAND_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWeaponSRankWand : public TItemWeaponSRank {
public:
    TItemWeaponSRankWand(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWeaponSRankWand();
    virtual void start_attack_effect();
};

#endif
