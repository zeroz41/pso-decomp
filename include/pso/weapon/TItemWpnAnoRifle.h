#ifndef PSO_WEAPON_TITEMWPNANORIFLE_H
#define PSO_WEAPON_TITEMWPNANORIFLE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Special Gun.
class TItemWpnAnoRifle : public TItemWeapon {
public:
    virtual ~TItemWpnAnoRifle();
    TItemWpnAnoRifle(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
