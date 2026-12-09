#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponLavisBlade.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/effect/item/TItemEffLavis.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnLavisBlade::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnLavisBlade(tl_05, item);
    }
    return NULL;
}

TItemWpnLavisBlade::TItemWpnLavisBlade(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_NORMAL | WEAPON_FLAG_MODEL_IN_BOTH_HANDS | WEAPON_FLAG_BOTH_HANDS |
                     WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    shot_callback = create_lavis_shot;
    shot_speed = 10.0f;
}

TItemWpnLavisBlade::~TItemWpnLavisBlade() {}

void TItemWpnLavisBlade::emit_marker_effects() {
    if (is_special_attack()) {
        drain_owner_hp_fraction(0.05f);
        launch_rare_weapon_special(0, 1, 1.1666666f);
        return;
    }
    update_active_game_effect();
}
