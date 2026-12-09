#ifndef PSO_WEAPON_TITEMWEAPONDRAGONSCLAW_H
#define PSO_WEAPON_TITEMWEAPONDRAGONSCLAW_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

class TItemWpnDragonClaw : public TItemWeapon {
public:
    TItemWpnDragonClaw(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual ~TItemWpnDragonClaw();
    virtual void on_equipped();
    virtual void draw_held_model();
    virtual void emit_marker_effects();
};

#endif
