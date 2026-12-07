#ifndef PSO_WEAPON_TITEMWEAPONDELSABERSBUSTER_H
#define PSO_WEAPON_TITEMWEAPONDELSABERSBUSTER_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWeaponDelsabersBuster : public TItemWeapon {
public:
    virtual ~TItemWeaponDelsabersBuster();
    virtual void update_weapon();
    TItemWeaponDelsabersBuster(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
