#ifndef PSO_WEAPON_TITEMWEAPONMORNINGGLORY_H
#define PSO_WEAPON_TITEMWEAPONMORNINGGLORY_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnBarlog : public TItemWeapon {
public:
    // No destructor of its own: the compiler's comes last in the TU.
    TItemWpnBarlog(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual void draw_held_model();
    virtual void update_weapon();
};

#endif
