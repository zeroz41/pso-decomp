#ifndef PSO_WEAPON_TITEMWEAPONDARKFLOW_H
#define PSO_WEAPON_TITEMWEAPONDARKFLOW_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWeaponDarkFlow : public TItemWeapon {
public:
    TItemWeaponDarkFlow(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWeaponDarkFlow();
    virtual void emit_marker_effects();
    virtual void update_weapon();
    virtual void init_weapon_effect_descriptor(WeaponEffectDescriptor *desc);
};

#endif
