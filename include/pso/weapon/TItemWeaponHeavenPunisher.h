#ifndef PSO_WEAPON_TITEMWEAPONHEAVENPUNISHER_H
#define PSO_WEAPON_TITEMWEAPONHEAVENPUNISHER_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/CapturedTargetList.h"

class TItemWeaponHeavenPunisher : public TItemWeapon {
public:
    TItemWeaponHeavenPunisher(TObject *parent, TItemData *item);
    virtual ~TItemWeaponHeavenPunisher();
    virtual void activate_effect(s32);
    void heaven_punisher_strike_locks();
    virtual void emit_marker_effects();

    CapturedTargetList captured_targets;
    Vec captured_muzzle;
};

LAYOUT_ASSERT(HeavenPunisherMuzzleOffset, offsetof(TItemWeaponHeavenPunisher, captured_muzzle) == 0x224);

// Copies a lock-on target list (the count and every entry) from src to dst; returns dst.
u32 *copy_attack_targets(u32 *dst, u32 *src);

struct TItem;

TItem *create_heaven_punisher(TItemData *item);

#endif
