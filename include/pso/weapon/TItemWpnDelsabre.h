#ifndef PSO_WEAPON_TITEMWPNDELSABRE_H
#define PSO_WEAPON_TITEMWPNDELSABRE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Delsaber's Buster.
class TItemWpnDelsabre : public TItemWeapon {
public:
    virtual ~TItemWpnDelsabre();
    virtual void update_weapon();
    TItemWpnDelsabre(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
