#ifndef PSO_WEAPON_TITEMWPNONHANDGUN_H
#define PSO_WEAPON_TITEMWPNONHANDGUN_H
#include "types.h"
#include "pso/weapon/TItemWpnOriginalName.h"

// The S-rank gun.
class TItemWpnOnHandGun : public TItemWpnOriginalName {
public:
    TItemWpnOnHandGun(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnHandGun();
};

#endif
