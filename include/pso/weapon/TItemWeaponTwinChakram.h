#ifndef PSO_WEAPON_TITEMWEAPONTWINCHAKRAM_H
#define PSO_WEAPON_TITEMWEAPONTWINCHAKRAM_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Made by TItemWeaponTwinChakram::create.
class TItemWeaponTwinChakram : public TItemWeapon {
public:
    virtual ~TItemWeaponTwinChakram();
    TItemWeaponTwinChakram(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
