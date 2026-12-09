#ifndef PSO_WEAPON_TITEMWPNMACHINEGUN_H
#define PSO_WEAPON_TITEMWPNMACHINEGUN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Mechgun.
class TItemWpnMachineGun : public TItemWeapon {
public:
    TItemWpnMachineGun(TObject *parent, TItemData *item);
    virtual ~TItemWpnMachineGun();
    static TItem *create(TItemData *item);
    virtual void transform_model_node();
    virtual void draw_held_model();
    virtual void update_weapon();
    virtual void emit_marker_effects();
    Vec muzzle[2];
    s32 effectJoint;
    s32 effectAngle;
    s32 effectScaleJoint;
    s32 effectFrame;
};

#endif
