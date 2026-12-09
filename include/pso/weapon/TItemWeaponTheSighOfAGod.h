#ifndef PSO_WEAPON_TITEMWEAPONTHESIGHOFAGOD_H
#define PSO_WEAPON_TITEMWEAPONTHESIGHOFAGOD_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TargetCursorList.h"

// Weapon class (old ctor name TObjPlayer::initialize_effect_object):
// its special casts Gizonde from joint 0 at the owner's captured targets. Made by
// TItemWpnThunderCane::create.
class TItemWpnThunderCane : public TItemWeapon {
public:
    virtual ~TItemWpnThunderCane();
    virtual void on_equipped();
    virtual void emit_marker_effects();
    TItemWpnThunderCane(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    Vec cast_point;           // 0x1F8: joint 0, where Gizonde starts (inferred name)
    TargetCursorList targets; // 0x204: Gizonde's targets
};

#endif
