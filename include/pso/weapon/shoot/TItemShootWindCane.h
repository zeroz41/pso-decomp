#ifndef PSO_WEAPON_SHOOT_TITEMSHOOTWINDCANE_H
#define PSO_WEAPON_SHOOT_TITEMSHOOTWINDCANE_H
#include "types.h"
#include "pso/weapon/shoot/TItemShootModel.h"

class TItemShootWindCane : public TItemShootModel {
public:
    TItemShootWindCane(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life);
    // Declared first: it is the key function, which puts the vtable in .data as in the original.
    virtual void render();
    virtual ~TItemShootWindCane();
    virtual void hook();
};

LAYOUT_ASSERT(TItemShootWindCane_size, sizeof(TItemShootWindCane) == 0x6C);

#endif
