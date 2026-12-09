#ifndef PSO_WEAPON_TITEMWEAPONEGGBLASTER_H
#define PSO_WEAPON_TITEMWEAPONEGGBLASTER_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnEggman : public TItemWeapon {
public:
    virtual ~TItemWpnEggman();
    TItemWpnEggman(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
