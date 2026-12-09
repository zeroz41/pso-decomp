#ifndef PSO_WEAPON_TITEMWEAPONSWORD_H
#define PSO_WEAPON_TITEMWEAPONSWORD_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Weapon class made by TItemWpnSword::create (old ctor name
// TObjPlayer::init_from_item).
class TItemWpnSword : public TItemWeapon {
public:
    virtual ~TItemWpnSword();
    virtual void transform_model_node();
    virtual void update_weapon();
    TItemWpnSword(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    // item[2] == 5 or item[1] == WEAPON_GROUP_FLOWENS_SWORD: projection-tex model pass, WEAPON_FLAG_DEFERRED_DRAW
    // (name inferred).
    s32 glows;
};

#endif
