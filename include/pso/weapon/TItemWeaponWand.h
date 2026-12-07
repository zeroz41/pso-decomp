#ifndef PSO_WEAPON_TITEMWEAPONWAND_H
#define PSO_WEAPON_TITEMWEAPONWAND_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWeaponWand : public TItemWeapon {
public:
    virtual ~TItemWeaponWand();
    virtual void emit_marker_effects();
    TItemWeaponWand(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
