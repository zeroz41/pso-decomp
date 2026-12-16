#ifndef PSO_WEAPON_TITEMWEAPONSRANKLAUNCHER_H
#define PSO_WEAPON_TITEMWEAPONSRANKLAUNCHER_H
#include "types.h"
#include "pso/weapon/TItemWpnOriginalName.h"

class TItemWeaponSRankLauncher : public TItemWpnOriginalName {
public:
    TItemWeaponSRankLauncher(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item); // weapon_factory_table entry
    virtual ~TItemWeaponSRankLauncher();
    virtual void update_idle();
    virtual void update_attack();
    virtual void emit_marker_effects();
    virtual void init_weapon_effect_descriptor(WeaponEffectDescriptor *desc);
    virtual void transform_model_node();
    f32 muzzle_offset;
};

#endif
