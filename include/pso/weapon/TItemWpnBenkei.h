#ifndef PSO_WEAPON_TITEMWPNBENKEI_H
#define PSO_WEAPON_TITEMWPNBENKEI_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Demolition Comet.
class TItemWpnBenkei : public TItemWeapon {
public:
    TItemWpnBenkei(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnBenkei();
    virtual void update_attack();
    virtual void update_idle();
    virtual void transform_model_node();
    f32 z_offset;     // translate_matrix z offset for passes 3 and 4
    f32 alpha_offset; // offset material colour alpha for pass 2
};

#endif
