#ifndef PSO_WEAPON_TITEMWPNBAG_H
#define PSO_WEAPON_TITEMWPNBAG_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Marina's Bag.
class TItemWpnBag : public TItemWeapon {
public:
    virtual ~TItemWpnBag();
    virtual void emit_marker_effects();
    virtual void on_equipped();
    TItemWpnBag(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
