#ifndef PSO_WEAPON_TITEMWEAPONRAINBOWBATON_H
#define PSO_WEAPON_TITEMWEAPONRAINBOWBATON_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWeaponRainbowBaton : public TItemWeapon {
public:
    TItemWeaponRainbowBaton(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWeaponRainbowBaton();
    virtual void emit_marker_effects();
};

#endif
