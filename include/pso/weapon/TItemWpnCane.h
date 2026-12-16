#ifndef PSO_WEAPON_TITEMWPNCANE_H
#define PSO_WEAPON_TITEMWPNCANE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The wands (WEAPON_GROUP_WAND). The Trial Edition calls this class TItemWpnCane and the canes TItemWpnWand.
class TItemWpnCane : public TItemWeapon {
public:
    virtual ~TItemWpnCane();
    virtual void emit_marker_effects();
    TItemWpnCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
