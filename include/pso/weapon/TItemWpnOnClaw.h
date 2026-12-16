#ifndef PSO_WEAPON_TITEMWPNONCLAW_H
#define PSO_WEAPON_TITEMWPNONCLAW_H
#include "types.h"
#include "pso/weapon/TItemWpnOriginalName.h"

// The S-rank claw.
class TItemWpnOnClaw : public TItemWpnOriginalName {
public:
    TItemWpnOnClaw(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnClaw();
    virtual void draw_held_model();
};

#endif
