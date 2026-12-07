#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWeaponFlowerBouquet.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponFlowerBouquet::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponFlowerBouquet(tl_05, item);
    }
    return NULL;
}

TItemWeaponFlowerBouquet::TItemWeaponFlowerBouquet(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {}

TItemWeaponFlowerBouquet::~TItemWeaponFlowerBouquet() {}

void TItemWeaponFlowerBouquet::emit_marker_effects() {
    Vec muzzle;

    get_joint_position(1, &muzzle);
    spawn_particle_effect(&muzzle, 193);
}
