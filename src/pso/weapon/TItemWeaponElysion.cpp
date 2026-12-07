#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponElysion.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecFoie.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponElysion::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponElysion(tl_05, item);
    }
    return NULL;
}

TItemWeaponElysion::TItemWeaponElysion(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

TItemWeaponElysion::~TItemWeaponElysion() {}

void TItemWeaponElysion::emit_marker_effects() {
    Vec pos;
    TObjPlayer *player;

    if (is_mode_two_and_ready()) {
        if (get_joint_position(1, &pos) != 0) {
            player = owner;
            TTecFoie::create(player, &pos, player->rotation.y, 5);
        }
    } else {
        update_active_game_effect();
    }
}
