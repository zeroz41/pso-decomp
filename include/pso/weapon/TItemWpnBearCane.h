#ifndef PSO_WEAPON_TITEMWPNBEARCANE_H
#define PSO_WEAPON_TITEMWPNBEARCANE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/WeaponOpenState.h"

// The Hildebear's Cane.
class TItemWpnBearCane : public TItemWeapon {
public:
    virtual ~TItemWpnBearCane();
    virtual void on_equipped();
    virtual void transform_model_node();
    virtual void update_idle();
    virtual void update_weapon();
    virtual void update_attack();
    virtual void emit_marker_effects();
    TItemWpnBearCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    s32 open_angle; // BAMS, 0 to 60 degrees, rotate_matrix_x in transform_model_node
    weapon_open_state open_state;
};

#endif
