#ifndef PSO_WEAPON_SHOOT_TITEMSHOOTPLANTAINHUGEFAN_H
#define PSO_WEAPON_SHOOT_TITEMSHOOTPLANTAINHUGEFAN_H
#include "types.h"
#include "pso/weapon/shoot/TItemShootModel.h"

class TItemShootBasyoSen2 : public TItemShootModel {
public:
    // Declared first: it is the key function, which puts the vtable in .data as in the original.
    virtual void render();
    virtual ~TItemShootBasyoSen2();
    TItemShootBasyoSen2(TItemWeapon *owner, const Vec *pos, const Vec *dir, f32 life);
    virtual void hook();
};

LAYOUT_ASSERT(TItemShootBasyoSen2_size, sizeof(TItemShootBasyoSen2) == 0x6C);

#endif
