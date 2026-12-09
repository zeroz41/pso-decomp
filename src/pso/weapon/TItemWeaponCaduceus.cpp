#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponCaduceus.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecFoie.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItemWpnCaduseus::~TItemWpnCaduseus() {}

TItem *TItemWpnCaduseus::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnCaduseus(tl_05, item);
    }
    return NULL;
}

TItemWpnCaduseus::TItemWpnCaduseus(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

void TItemWpnCaduseus::emit_marker_effects() {
    Vec origin;
    TObjPlayer *owner;

    get_joint_position(2, &origin);
    spawn_particle_effect(&origin, 447);
    if (is_special_attack()) {
        owner = this->owner;
        TTecFoie::create(owner, &origin, owner->rotation.y, 3);
        return;
    }
    update_active_game_effect();
}
