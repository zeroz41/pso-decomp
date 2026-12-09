#include "types.h"
#include <stddef.h>
#include "pso/weapon/TItemWeaponAngelHarp.h"
#include "pso/weapon/shoot/TItemShootGun.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnAngelHarp::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnAngelHarp(tl_05, item);
    }
    return NULL;
}

TItemWpnAngelHarp::TItemWpnAngelHarp(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    shot_callback = TItemShootGun::create;
}

TItemWpnAngelHarp::~TItemWpnAngelHarp() {}
