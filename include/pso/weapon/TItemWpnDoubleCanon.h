#ifndef PSO_WEAPON_TITEMWPNDOUBLECANON_H
#define PSO_WEAPON_TITEMWPNDOUBLECANON_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Double Cannon.
class TItemWpnDoubleCanon : public TItemWeapon {
public:
    TItemWpnDoubleCanon(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnDoubleCanon();
    virtual void transform_model_node();
    void fire_special_shots();
    virtual void update_weapon();
    virtual void emit_marker_effects();
    s32 rotation_z; // rotate_matrix_z angle, advanced by update_weapon
};

#endif
