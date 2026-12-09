#ifndef PSO_WEAPON_TITEMWEAPONRABBITWAND_H
#define PSO_WEAPON_TITEMWEAPONRABBITWAND_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnRabbitCane : public TItemWeapon {
public:
    virtual ~TItemWpnRabbitCane();
    virtual void transform_model_node();
    TItemWpnRabbitCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
