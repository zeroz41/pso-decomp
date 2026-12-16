#ifndef PSO_WEAPON_TITEMWPNONCANE_H
#define PSO_WEAPON_TITEMWPNONCANE_H
#include "types.h"
#include "pso/weapon/TItemWpnOriginalName.h"

// The S-rank wand.
class TItemWpnOnCane : public TItemWpnOriginalName {
public:
    TItemWpnOnCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnCane();
    virtual void start_attack_effect();
};

#endif
