#ifndef PSO_WEAPON_TITEMWPNDARKFLOW_H
#define PSO_WEAPON_TITEMWPNDARKFLOW_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Dark Flow.
class TItemWpnDarkFlow : public TItemWeapon {
public:
    TItemWpnDarkFlow(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnDarkFlow();
    virtual void emit_marker_effects();
    virtual void update_weapon();
    virtual void init_weapon_effect_descriptor(WeaponEffectDescriptor *desc);
};

#endif
