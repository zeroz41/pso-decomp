#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponLavisBlade.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/effect/item/TItemEffLavis.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponLavisBlade::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponLavisBlade(tl_05, item);
    }
    return NULL;
}

TItemWeaponLavisBlade::TItemWeaponLavisBlade(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_NORMAL | WEAPON_FLAG_MODEL_IN_BOTH_HANDS | WEAPON_FLAG_BOTH_HANDS |
                     WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    shot_callback = create_lavis_shot;
    shot_speed = 10.0f;
}

TItemWeaponLavisBlade::~TItemWeaponLavisBlade() {}

void TItemWeaponLavisBlade::emit_marker_effects() {
    if (is_mode_two_and_ready()) {
        drain_owner_hp_fraction(0.05f);
        launch_rare_weapon_special(0, 1, 1.1666666f);
        return;
    }
    update_active_game_effect();
}
