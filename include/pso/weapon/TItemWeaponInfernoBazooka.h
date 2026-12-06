#ifndef PSO_WEAPON_TITEMWEAPONINFERNOBAZOOKA_H
#define PSO_WEAPON_TITEMWEAPONINFERNOBAZOOKA_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/BazookaRecoilState.h"

class TItemWeaponInfernoBazooka : public TItemWeapon {
public:
    virtual ~TItemWeaponInfernoBazooka();
    virtual void transform_model_node();
    virtual void update_weapon();
    virtual void emit_marker_effects();
    TItemWeaponInfernoBazooka(TObject *parent, u8 *item);
    static TItem *create(u8 *item);
    f32 barrel_offset; // approached to -2.0 then back to 0.0 by update_weapon (transform_model_node offset)
    bazooka_recoil_state recoil_state;
};

void spawn_weapon_casing(TObject *parent, TItem *item, Vec *pos, Vec *velocity, s32 *angle);
void launch_weapon_casing(TObject *parent, TItemWeapon *item, s32 joint, Vec *velocity, s32 *angle);

#endif
