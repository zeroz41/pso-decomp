#ifndef PSO_WEAPON_TITEMWEAPONFLOWERBOUQUET_H
#define PSO_WEAPON_TITEMWEAPONFLOWERBOUQUET_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWeaponFlowerBouquet : public TItemWeapon {
public:
    virtual ~TItemWeaponFlowerBouquet();
    virtual void emit_marker_effects();
    TItemWeaponFlowerBouquet(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
