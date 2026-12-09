#ifndef PSO_WEAPON_TITEMWEAPONSRANKKNUCKLE_H
#define PSO_WEAPON_TITEMWEAPONSRANKKNUCKLE_H
#include "types.h"
#include "pso/weapon/TItemWpnOriginalName.h"

class TItemWeaponSRankKnuckle : public TItemWpnOriginalName {
public:
    TItemWeaponSRankKnuckle(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWeaponSRankKnuckle();
    virtual void on_equipped(); // equip hook: sets the owner's EVP
    virtual void on_unequipped();
    virtual void start_attack_effect(); // marker effect at the owner's knuckle joint
};

#endif
