#ifndef PSO_WEAPON_TITEMWPNGYARANZO_H
#define PSO_WEAPON_TITEMWPNGYARANZO_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Baranz Launcher.
class TItemWpnGyaranzo : public TItemWeapon {
public:
    TItemWpnGyaranzo(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnGyaranzo();
    virtual void update_weapon();
    virtual void emit_marker_effects();
    virtual void transform_model_node();
    s32 rotation_y; // rotate_matrix_y angle of the barrel, wound back by update_weapon
    s32 spin_speed; // barrel spin added per shot, decays in update_weapon
};

#endif
