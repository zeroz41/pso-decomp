#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponTechnicalCrozier.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecBarta.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffCane.h"

TItemWeaponTechnicalCrozier::~TItemWeaponTechnicalCrozier() {}

TItem *TItemWeaponTechnicalCrozier::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponTechnicalCrozier(tl_05, item);
    }
    return NULL;
}

TItemWeaponTechnicalCrozier::TItemWeaponTechnicalCrozier(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

void TItemWeaponTechnicalCrozier::emit_marker_effects() {
    Vec pos;

    if (get_attack_stage() == 0) {
        TItemEffCane::spawn_pair(tl_05, this, 3, 2);
    }
    get_joint_position(0, &pos);
    if (is_mode_two_and_ready()) {
        TTecBarta::create_ex(owner, &owner->position, owner->rotation.y, 3);
        return;
    }
    update_active_game_effect();
}
