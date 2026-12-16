#ifndef PSO_WEAPON_TITEMWPNBLUECANE_H
#define PSO_WEAPON_TITEMWPNBLUECANE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/WeaponOpenState.h"

// The Hildeblue's Cane.
class TItemWpnBlueCane : public TItemWeapon {
public:
    virtual ~TItemWpnBlueCane();
    virtual void on_equipped();
    virtual void transform_model_node();
    virtual void update_idle();
    virtual void update_weapon();
    virtual void update_attack();
    virtual void emit_marker_effects();
    TItemWpnBlueCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    s32 open_angle; // BAMS, 0 to 60 degrees, rotate_matrix_x in transform_model_node
    weapon_open_state open_state;
};

// Factory

#endif
