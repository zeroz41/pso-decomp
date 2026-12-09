#ifndef PSO_WEAPON_TITEMWPNBINDMECHGUN_H
#define PSO_WEAPON_TITEMWPNBINDMECHGUN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Guld Milla.
class TItemWpnBindMechGun : public TItemWeapon {
public:
    virtual ~TItemWpnBindMechGun();
    virtual void draw_held_model();
    virtual void emit_marker_effects();
    TItemWpnBindMechGun(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    Vec gun_point;        // get_gun_point with item_model
    Vec second_gun_point; // get_gun_point with second_model
};

#endif
