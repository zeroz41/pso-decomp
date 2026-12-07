#ifndef PSO_WEAPON_TITEMWEAPONDARKMETEOR_H
#define PSO_WEAPON_TITEMWEAPONDARKMETEOR_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Dark Meteor (WEAPON_GROUP_DARK_METEOR): five shots from its barrels, or, on a special attack
// (PLAYER_ATTACK_KIND_SPECIAL), a TItemEffOrgaFlowShot volley when its special is ready.
class TItemWeaponDarkMeteor : public TItemWeapon {
public:
    TItemWeaponDarkMeteor(TObject *parent, TItemData *item);
    virtual ~TItemWeaponDarkMeteor();
    virtual void emit_marker_effects();
    virtual void update_attack();
    virtual void update_idle();
    virtual void init_weapon_effect_descriptor(WeaponEffectDescriptor *desc);
    virtual void transform_model_node();
    // Spun by update_idle and update_attack; transform_model_node rotates the model about z by it.
    s32 rotation_z;
};

TItem *create_dark_meteor_weapon(TItemData *item);

#endif
