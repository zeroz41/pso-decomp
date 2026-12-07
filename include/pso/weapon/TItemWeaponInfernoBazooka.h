#ifndef PSO_WEAPON_TITEMWEAPONINFERNOBAZOOKA_H
#define PSO_WEAPON_TITEMWEAPONINFERNOBAZOOKA_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWeaponInfernoBazooka : public TItemWeapon {
public:
    virtual ~TItemWeaponInfernoBazooka();
    virtual void transform_model_node();
    virtual void update_weapon();
    virtual void emit_marker_effects();
    TItemWeaponInfernoBazooka(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    f32 barrel_offset; // approached to -2.0 then back to 0.0 by update_weapon (transform_model_node offset)
    s32 recoil_state;  // 1 after a shot, 2 while returning, 0 at rest
};

void spawn_weapon_casing(TObject *parent, TItem *item, Vec *pos, Vec *velocity, s32 *angle);
void launch_weapon_casing(TObject *parent, TItemWeapon *item, s32 joint, Vec *velocity, s32 *angle);

#endif
