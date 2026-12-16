#ifndef PSO_WEAPON_TITEMWPNRABBITCANE_H
#define PSO_WEAPON_TITEMWPNRABBITCANE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Rabbit Wand.
class TItemWpnRabbitCane : public TItemWeapon {
public:
    virtual ~TItemWpnRabbitCane();
    virtual void transform_model_node();
    TItemWpnRabbitCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
