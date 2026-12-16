#ifndef PSO_WEAPON_TITEMWPNEGGMAN_H
#define PSO_WEAPON_TITEMWPNEGGMAN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Egg Blaster.
class TItemWpnEggman : public TItemWeapon {
public:
    virtual ~TItemWpnEggman();
    TItemWpnEggman(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
