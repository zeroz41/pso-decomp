#ifndef PSO_WEAPON_TITEMWPNRAINBOWBATTON_H
#define PSO_WEAPON_TITEMWPNRAINBOWBATTON_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Rainbow Baton.
class TItemWpnRainbowBatton : public TItemWeapon {
public:
    TItemWpnRainbowBatton(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnRainbowBatton();
    virtual void emit_marker_effects();
};

#endif
