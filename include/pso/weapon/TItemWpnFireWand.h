#ifndef PSO_WEAPON_TITEMWPNFIREWAND_H
#define PSO_WEAPON_TITEMWPNFIREWAND_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Twin Blaze.
class TItemWpnFireWand : public TItemWeapon {
public:
    TItemWpnFireWand(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnFireWand();
    virtual void on_equipped();
    virtual void on_unequipped();
    virtual void update_weapon();
    virtual void emit_marker_effects();
    s32 floor_area; // floor area update_weapon last spawned its follow effects in
};

#endif
