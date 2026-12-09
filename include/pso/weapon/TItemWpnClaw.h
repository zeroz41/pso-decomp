#ifndef PSO_WEAPON_TITEMWPNCLAW_H
#define PSO_WEAPON_TITEMWPNCLAW_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Claw.
class TItemWpnClaw : public TItemWeapon {
public:
    virtual ~TItemWpnClaw();
    TItemWpnClaw(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual void draw_held_model();
};

#endif
