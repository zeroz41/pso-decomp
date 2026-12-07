#ifndef PSO_WEAPON_TITEMWEAPONMUSASHI_H
#define PSO_WEAPON_TITEMWEAPONMUSASHI_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// WEAPON_GROUP_MUSASHI: Musashi, Yamato, Asuka and Sange & Yasha; the second model goes in the other hand.
class TItemWeaponMusashi : public TItemWeapon {
public:
    TItemWeaponMusashi(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item); // weapon_factory_table entry
    virtual ~TItemWeaponMusashi();
    virtual void draw_held_model();
};

#endif
