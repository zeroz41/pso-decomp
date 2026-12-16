#ifndef PSO_WEAPON_TITEMWPNSPREADGUNB_H
#define PSO_WEAPON_TITEMWPNSPREADGUNB_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/BazookaRecoilState.h"

// The Inferno Bazooka.
class TItemWpnSpreadGunB : public TItemWeapon {
public:
    virtual ~TItemWpnSpreadGunB();
    virtual void transform_model_node();
    virtual void update_weapon();
    virtual void emit_marker_effects();
    TItemWpnSpreadGunB(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    f32 barrel_offset; // approached to -2.0 then back to 0.0 by update_weapon (transform_model_node offset)
    bazooka_recoil_state recoil_state;
};

void spawn_weapon_casing(TObject *parent, TItem *item, Vec *pos, Vec *velocity, s32 *angle);
void launch_weapon_casing(TObject *parent, TItemWeapon *item, s32 joint, Vec *velocity, s32 *angle);

#endif
