#ifndef PSO_WEAPON_TITEMWEAPONRAINBOWBATON_H
#define PSO_WEAPON_TITEMWEAPONRAINBOWBATON_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnRainbowBatton : public TItemWeapon {
public:
    TItemWpnRainbowBatton(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnRainbowBatton();
    virtual void emit_marker_effects();
};

#endif
