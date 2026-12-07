#ifndef PSO_WEAPON_SHOOT_TITEMSHOOTGUN_H
#define PSO_WEAPON_SHOOT_TITEMSHOOTGUN_H

#include "pso/weapon/shoot/TItemShootModel.h"
#include "types.h"

struct TItem;

class TItemShootGun : public TItemShootModel {
public:
    s32 spin;
    s32 texture_id;

public:
    TItemShootGun(TItem *owner, const Vec *pos, const Vec *endpoint, f32 life);
    // render is the key function (the vtable follows its definition order).
    virtual void render();
    virtual void hook();
    virtual ~TItemShootGun();

public:
    static TItemShoot *create(TItemWeapon *owner, const Vec *pos, const Vec *endpoint, f32 life);
    void set_texture_id(s32 id);
};

#endif
