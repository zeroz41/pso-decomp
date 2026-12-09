#ifndef PSO_WEAPON_TITEMWPNNAGANOCLAW_H
#define PSO_WEAPON_TITEMWPNNAGANOCLAW_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Heart of Poumn.
class TItemWpnNaganoClaw : public TItemWeapon {
public:
    TItemWpnNaganoClaw(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnNaganoClaw();
    virtual void draw_held_model();
};

#endif
