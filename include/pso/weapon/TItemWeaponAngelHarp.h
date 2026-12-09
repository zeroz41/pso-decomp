#ifndef PSO_WEAPON_TITEMWEAPONANGELHARP_H
#define PSO_WEAPON_TITEMWEAPONANGELHARP_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnAngelHarp : public TItemWeapon {
public:
    TItemWpnAngelHarp(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnAngelHarp();
};

#endif
