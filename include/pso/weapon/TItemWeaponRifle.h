#ifndef PSO_WEAPON_TITEMWEAPONRIFLE_H
#define PSO_WEAPON_TITEMWEAPONRIFLE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Made by TItemWpnRifle::create.
class TItemWpnRifle : public TItemWeapon {
public:
    TItemWpnRifle(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnRifle();
    virtual void transform_model_node();
    virtual void update_idle();
    virtual void update_attack();
    f32 barrel_scale;
};

#endif
