#ifndef PSO_WEAPON_TITEMWEAPONDELSABERSBUSTER_H
#define PSO_WEAPON_TITEMWEAPONDELSABERSBUSTER_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnDelsabre : public TItemWeapon {
public:
    virtual ~TItemWpnDelsabre();
    virtual void update_weapon();
    TItemWpnDelsabre(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
