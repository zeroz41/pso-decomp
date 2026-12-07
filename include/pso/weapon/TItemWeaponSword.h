#ifndef PSO_WEAPON_TITEMWEAPONSWORD_H
#define PSO_WEAPON_TITEMWEAPONSWORD_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Weapon class made by TItemWeaponSword::create (old ctor name
// TObjPlayer::init_from_item).
class TItemWeaponSword : public TItemWeapon {
public:
    virtual ~TItemWeaponSword();
    virtual void transform_model_node();
    virtual void update_weapon();
    TItemWeaponSword(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    // item[2] == 5 or item[1] == WEAPON_GROUP_FLOWENS_SWORD: projection-tex model pass, WEAPON_FLAG_DEFERRED_DRAW
    // (name inferred).
    s32 glows;
};

#endif
