#ifndef PSO_WEAPON_TITEMWPNBEAMNAGINATA_H
#define PSO_WEAPON_TITEMWPNBEAMNAGINATA_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Partisan of Lightning.
class TItemWpnBeamNaginata : public TItemWeapon {
public:
    TItemWpnBeamNaginata(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnBeamNaginata();
    virtual void update_attack();
    virtual void update_idle();
    virtual void transform_model_node();
    f32 effect_thickness; // scale_matrix y/z of the effect passes: shrinks to 0 idle, grows to 1 attacking
};

#endif
