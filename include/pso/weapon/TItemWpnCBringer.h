#ifndef PSO_WEAPON_TITEMWPNCBRINGER_H
#define PSO_WEAPON_TITEMWPNCBRINGER_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Bringer's Rifle.
class TItemWpnCBringer : public TItemWeapon {
public:
    // No destructor of its own: the compiler's comes last in the TU.
    virtual void update_weapon();
    TItemWpnCBringer(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    s16 uv_scroll; // scroll_item_model_uvs du
    u8 pad_1fa[0x1FC - 0x1FA];
};

#endif
