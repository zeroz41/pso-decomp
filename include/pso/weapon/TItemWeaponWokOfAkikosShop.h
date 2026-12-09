#ifndef PSO_WEAPON_TITEMWEAPONWOKOFAKIKOSSHOP_H
#define PSO_WEAPON_TITEMWEAPONWOKOFAKIKOSSHOP_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Weapon class: draw_held_model also
// draws the second model at joint 0x23. Made by TItemWpnChineseFlypan2::create.
class TItemWpnChineseFlypan2 : public TItemWeapon {
public:
    virtual ~TItemWpnChineseFlypan2();
    virtual void draw_held_model();
    TItemWpnChineseFlypan2(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
