#ifndef PSO_WEAPON_TITEMWPNFLOWERCANE_H
#define PSO_WEAPON_TITEMWPNFLOWERCANE_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// Cane weapon class, made by TItemWpnFlowerCane::create.
class TItemWpnFlowerCane : public TItemWeapon {
public:
    virtual ~TItemWpnFlowerCane();
    virtual void emit_marker_effects();
    TItemWpnFlowerCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
};

#endif
