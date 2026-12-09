#ifndef PSO_WEAPON_TITEMWPNLAVISBLADE_H
#define PSO_WEAPON_TITEMWPNLAVISBLADE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Lavis Blade.
class TItemWpnLavisBlade : public TItemWeapon {
public:
    TItemWpnLavisBlade(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnLavisBlade();
    virtual void emit_marker_effects();
};

#endif
