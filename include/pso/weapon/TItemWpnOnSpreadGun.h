#ifndef PSO_WEAPON_TITEMWPNONSPREADGUN_H
#define PSO_WEAPON_TITEMWPNONSPREADGUN_H
#include "types.h"
#include "pso/weapon/TItemWpnOriginalName.h"

// The S-rank shot.
class TItemWpnOnSpreadGun : public TItemWpnOriginalName {
public:
    TItemWpnOnSpreadGun(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnSpreadGun();
    virtual void transform_model_node();
    virtual void update_idle();
    virtual void update_attack();
    virtual void emit_marker_effects();
    u8 pad_1fc[0x200 - 0x1FC];
    s32 barrel_angle; // rotate_matrix_z angle in transform_model_node; update_idle winds it up to 45 degrees
};

#endif
