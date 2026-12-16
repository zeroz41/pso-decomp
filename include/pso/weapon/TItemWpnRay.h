#ifndef PSO_WEAPON_TITEMWPNRAY_H
#define PSO_WEAPON_TITEMWPNRAY_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Holy Ray.
class TItemWpnRay : public TItemWeapon {
public:
    virtual ~TItemWpnRay();
    virtual void transform_model_node();
    virtual void update_idle();
    virtual void update_attack();
    TItemWpnRay(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    s32 rotation_x; // rotate_matrix_x in transform_model_node
    s32 rotation_z; // rotate_matrix_z in transform_model_node
};

#endif
