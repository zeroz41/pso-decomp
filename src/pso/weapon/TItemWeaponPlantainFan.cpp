#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponPlantainFan.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"
#include "pso/weapon/TItemWeaponPlantainHugeFan.h"

TItem *TItemWeaponPlantainFan::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponPlantainFan(tl_05, item);
    }
    return NULL;
}

TItemWeaponPlantainFan::TItemWeaponPlantainFan(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    shot_callback = create_item_shoot_model;
    shot_speed = 10.0f;
}

TItemWeaponPlantainFan::~TItemWeaponPlantainFan() {}

void TItemWeaponPlantainFan::emit_marker_effects() {
    Vec pos;

    if (is_mode_two_and_ready()) {
        get_gun_point(&pos);
        launch_shot(&pos, 0, 0, 1);
        return;
    }
    update_active_game_effect();
}
