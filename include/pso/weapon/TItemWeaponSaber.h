#ifndef PSO_WEAPON_TITEMWEAPONSABER_H
#define PSO_WEAPON_TITEMWEAPONSABER_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Weapon class made by TItemWpnSaber::create (old ctor name
// TObjPlayer::init_state(long, void *)).
class TItemWpnSaber : public TItemWeapon {
public:
    virtual ~TItemWpnSaber();
    virtual void update_weapon();
    TItemWpnSaber(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
