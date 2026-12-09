#ifndef PSO_WEAPON_TITEMWEAPONSRANKWAND_H
#define PSO_WEAPON_TITEMWEAPONSRANKWAND_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWpnOnCane : public TItemWpnOriginalName {
public:
    TItemWpnOnCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnCane();
    virtual void start_attack_effect();
};

#endif
