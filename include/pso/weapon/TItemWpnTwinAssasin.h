#ifndef PSO_WEAPON_TITEMWPNTWINASSASIN_H
#define PSO_WEAPON_TITEMWPNTWINASSASIN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The G-Assassin's Sabers.
class TItemWpnTwinAssasin : public TItemWeapon {
public:
    TItemWpnTwinAssasin(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnTwinAssasin();
    virtual void update_attack();
    virtual void update_idle();
    virtual void transform_model_node();
    s32 pass1_angle; // rotate_matrix_x angle for pass 1
    s32 pass2_angle; // rotate_matrix_x angle for pass 2
};

#endif
