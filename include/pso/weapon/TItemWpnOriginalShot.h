#ifndef PSO_WEAPON_TITEMWPNORIGINALSHOT_H
#define PSO_WEAPON_TITEMWPNORIGINALSHOT_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/CapturedTargetList.h"

// The Heaven Punisher.
class TItemWpnOriginalShot : public TItemWeapon {
public:
    TItemWpnOriginalShot(TObject *parent, TItemData *item);
    virtual ~TItemWpnOriginalShot();
    virtual void activate_effect(s32);
    void heaven_punisher_strike_locks();
    virtual void emit_marker_effects();

    CapturedTargetList captured_targets;
    Vec captured_muzzle;
};

LAYOUT_ASSERT(HeavenPunisherMuzzleOffset, offsetof(TItemWpnOriginalShot, captured_muzzle) == 0x224);

// Copies a lock-on target list (the count and every entry) from src to dst; returns dst.
u32 *copy_attack_targets(u32 *dst, u32 *src);

struct TItem;

TItem *create_heaven_punisher(TItemData *item);

#endif
