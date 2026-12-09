#ifndef PSO_WEAPON_TITEMWPNBOUQUET_H
#define PSO_WEAPON_TITEMWPNBOUQUET_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Flower Bouquet.
class TItemWpnBouquet : public TItemWeapon {
public:
    virtual ~TItemWpnBouquet();
    virtual void emit_marker_effects();
    TItemWpnBouquet(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
