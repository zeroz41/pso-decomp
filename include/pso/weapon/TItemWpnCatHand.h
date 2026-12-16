#ifndef PSO_WEAPON_TITEMWPNCATHAND_H
#define PSO_WEAPON_TITEMWPNCATHAND_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Panther's Claw.
class TItemWpnCatHand : public TItemWeapon {
public:
    virtual ~TItemWpnCatHand();
    virtual void transform_model_node();
    virtual void update_idle();
    virtual void update_attack();
    virtual void draw_held_model();
    TItemWpnCatHand(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    Vec scale; // model scale (scale_current_matrix); x and y follow z
};

#endif
