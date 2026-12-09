#ifndef PSO_WEAPON_TITEMWPNPICKEL_H
#define PSO_WEAPON_TITEMWPNPICKEL_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Imperial Pick.
class TItemWpnPickel : public TItemWeapon {
public:
    virtual ~TItemWpnPickel();
    virtual void transform_model_node();
    virtual void update_idle();
    virtual void update_attack();
    TItemWpnPickel(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    s32 rotation_z; // rotate_matrix_z in transform_model_node
};

#endif
