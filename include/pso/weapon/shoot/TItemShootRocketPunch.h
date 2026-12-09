#ifndef PSO_WEAPON_SHOOT_TITEMSHOOTROCKETPUNCH_H
#define PSO_WEAPON_SHOOT_TITEMSHOOTROCKETPUNCH_H
#include "types.h"
#include "pso/weapon/shoot/TItemShootModel.h"

// The Rocket Punch.
class TItemWpnRocketPunch;

// The rocket punch's shot (rocket_punch_create_shot).
class TItemShootRocketPunch : public TItemShootModel {
public:
    TItemShootRocketPunch(TItemWpnRocketPunch *owner, const Vec *pos, const Vec *dir, f32 life);
    // Declared first: it is the key function, which puts the vtable in .data as in the original.
    virtual void render();
    virtual ~TItemShootRocketPunch();
    virtual void hook();
};

LAYOUT_ASSERT(TItemShootRocketPunch_size, sizeof(TItemShootRocketPunch) == 0x6C);

#endif
