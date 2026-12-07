#ifndef PSO_WEAPON_TITEMWEAPONRUBYBULLET_H
#define PSO_WEAPON_TITEMWEAPONRUBYBULLET_H

#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Ruby Bullet weapon, made by weapon factory table entry 0xA3.
class TItemWeaponRubyBullet : public TItemWeapon {
public:
    TItemWeaponRubyBullet(TObject *parent, TItemData *item);
    virtual ~TItemWeaponRubyBullet();
    static TItem *create(TItemData *item);
    virtual void init_weapon_effect_descriptor(WeaponEffectDescriptor *desc);
};

#endif
