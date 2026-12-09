#ifndef PSO_WEAPON_TITEMWPNBASYOSEN_H
#define PSO_WEAPON_TITEMWPNBASYOSEN_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Plantain Fan.
class TItemWpnBasyoSen : public TItemWeapon {
public:
    virtual ~TItemWpnBasyoSen();
    TItemWpnBasyoSen(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual void emit_marker_effects();
};

#endif
