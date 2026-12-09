#ifndef PSO_WEAPON_TITEMWEAPONGUARDIANNA_H
#define PSO_WEAPON_TITEMWEAPONGUARDIANNA_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The guardianna weapon class, made by create_guardianna.
class TItemWpnGuardian : public TItemWeapon {
public:
    TItemWpnGuardian(TObject *parent, TItemData *item);
    virtual ~TItemWpnGuardian();
    virtual void emit_marker_effects();
    virtual void init_weapon_effect_descriptor(WeaponEffectDescriptor *desc);
};

TItem *create_guardianna(TItemData *item);

#endif
