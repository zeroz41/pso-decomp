#ifndef PSO_WEAPON_TITEMWPNONBLADE_H
#define PSO_WEAPON_TITEMWPNONBLADE_H
#include "types.h"
#include "pso/weapon/TItemWpnOriginalName.h"

// The S-rank blade.
class TItemWpnOnBlade : public TItemWpnOriginalName {
public:
    TItemWpnOnBlade(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnOnBlade();
};

#endif
