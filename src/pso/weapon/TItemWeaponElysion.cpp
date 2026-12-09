#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponElysion.h"
#include "pso/player/TObjPlayer.h"
#include "pso/technique/TTecFoie.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnMagicSaber::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnMagicSaber(tl_05, item);
    }
    return NULL;
}

TItemWpnMagicSaber::TItemWpnMagicSaber(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
}

TItemWpnMagicSaber::~TItemWpnMagicSaber() {}

void TItemWpnMagicSaber::emit_marker_effects() {
    Vec pos;
    TObjPlayer *player;

    if (is_special_attack()) {
        if (get_joint_position(1, &pos) != 0) {
            player = owner;
            TTecFoie::create(player, &pos, player->rotation.y, 5);
        }
    } else {
        update_active_game_effect();
    }
}
