#ifndef PSO_WEAPON_SHOOT_TITEMSHOOTROCKETPUNCHON_H
#define PSO_WEAPON_SHOOT_TITEMSHOOTROCKETPUNCHON_H
#include "types.h"
#include "pso/weapon/shoot/TItemShootModel.h"

// The S-rank punch.
class TItemWpnOnRocketPunch;

// The shot model TObjPlayer::spawn_shot_effect news for TItemWpnOnRocketPunch.
class TItemShootRocketPunchON : public TItemShootModel {
public:
    TItemShootRocketPunchON(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life);
    // Declared first: it is the key function, which puts the vtable in .data as in the original.
    virtual void render();
    virtual ~TItemShootRocketPunchON();
    virtual void hook();
};

// Picks the model the owning weapon draws its shots with (0x188 while flag 4 is set, else 0x184).
NJS_OBJECT *get_punch_shot_model(TItemWpnOnRocketPunch *punch);

LAYOUT_ASSERT(TItemShootRocketPunchON_size, sizeof(TItemShootRocketPunchON) == 0x6C);

#endif
