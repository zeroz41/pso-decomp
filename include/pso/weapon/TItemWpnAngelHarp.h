#ifndef PSO_WEAPON_TITEMWPNANGELHARP_H
#define PSO_WEAPON_TITEMWPNANGELHARP_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Angel Harp.
class TItemWpnAngelHarp : public TItemWeapon {
public:
    TItemWpnAngelHarp(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnAngelHarp();
};

#endif
