#ifndef PSO_WEAPON_TITEMWEAPONSRANKSCYTHE_H
#define PSO_WEAPON_TITEMWEAPONSRANKSCYTHE_H
#include "types.h"
#include "pso/weapon/TItemWeaponSRank.h"

class TItemWpnOnScythe : public TItemWpnOriginalName {
public:
    TItemWpnOnScythe(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnScythe();
    virtual void transform_model_node();
    virtual void update_idle();
    virtual void update_attack();
    s32 rotation; // rotate_matrix_z angle in transform_model_node, swung by update_attack
};

#endif
