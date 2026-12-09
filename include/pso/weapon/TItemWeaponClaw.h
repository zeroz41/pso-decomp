#ifndef PSO_WEAPON_TITEMWEAPONCLAW_H
#define PSO_WEAPON_TITEMWEAPONCLAW_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnClaw : public TItemWeapon {
public:
    virtual ~TItemWpnClaw();
    TItemWpnClaw(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual void draw_held_model();
};

#endif
