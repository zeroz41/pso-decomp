#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponCaduceus.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecFoie.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"

TItemWeaponCaduceus::~TItemWeaponCaduceus() {}

TItem *TItemWeaponCaduceus::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponCaduceus(tl_05, item);
    }
    return NULL;
}

TItemWeaponCaduceus::TItemWeaponCaduceus(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

void TItemWeaponCaduceus::emit_marker_effects() {
    Vec origin;
    TObjPlayer *owner;

    get_joint_position(2, &origin);
    spawn_particle_effect(&origin, 447);
    if (is_mode_two_and_ready()) {
        owner = this->owner;
        TTecFoie::create(owner, &origin, owner->rotation.y, 3);
        return;
    }
    ((TItemWeapon *)this)->update_active_game_effect();
}
