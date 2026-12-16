#ifndef PSO_WEAPON_TITEMWPNBERLACANON_H
#define PSO_WEAPON_TITEMWPNBERLACANON_H
#include "types.h"
#include "pso/weapon/TItemWeapon.h"

// The Belra Cannon.
class TItemWpnBerlaCanon : public TItemWeapon {
public:
    virtual ~TItemWpnBerlaCanon();
    TItemWpnBerlaCanon(TObject *parent, TItemData *item);
    static TItem *create(TItemData *item);
    virtual void update_weapon();
    virtual void emit_marker_effects();
    // 0 after a shot until belra_cannon_return_timer fires (30 frames); update_weapon
    // hides model node child bit 8 while 0.
    s32 shot_ready;
};

// Timer callback: lets the cannon shoot again.
void belra_cannon_return_timer(TObject *weapon);
TItemShoot *belra_cannon_create_extra_shot(TItemWeapon *player, const Vec *pos, const Vec *dir, f32 life);
TItemShoot *belra_cannon_create_shot(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life);

#endif
