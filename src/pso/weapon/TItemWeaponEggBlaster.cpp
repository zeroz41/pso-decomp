#include "types.h"
#include "pso/weapon/TItemWeaponEggBlaster.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/shoot/TItemShoot.h"
#include "pso/system/task/TMainTask.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItem.h"

TItemWpnEggman::~TItemWpnEggman() {}

TItem *TItemWpnEggman::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnEggman(tl_05, item);
    }
    return NULL;
}

TItemWpnEggman::TItemWpnEggman(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    shot_callback = spawn_shoot_particle_9f;
    shot_speed = 11.0f;
}
