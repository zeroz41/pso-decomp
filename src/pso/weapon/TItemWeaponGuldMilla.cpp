#include "types.h"
#include "pso/weapon/TItemWeaponGuldMilla.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/item/TItem.h"
#include "pso/player/TObjPlayer.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/weapon/shoot/TItemShoot.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponGuldMilla::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponGuldMilla(tl_05, item);
    }
    return NULL;
}

TItemWeaponGuldMilla::TItemWeaponGuldMilla(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_NO_DEFAULT_ATTACK | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
    impact_callback = spawn_weapon_impact_effect;
}

TItemWeaponGuldMilla::~TItemWeaponGuldMilla() {}

void TItemWeaponGuldMilla::draw_held_model() {
    NJS_OBJECT *model;

    model = item_model;
    draw_weapon_model();
    get_gun_point(&gun_point);
    item_model = model_data[0];
    draw_weapon_at_joint(35);
    get_gun_point(&second_gun_point);
    item_model = model;
}

void TItemWeaponGuldMilla::emit_marker_effects() {
    if (is_mode_two_and_ready()) {
        shot_callback = create_shoot_model_rot_z;
        impact_callback = NULL;
    } else {
        shot_callback = create_gun_shot;
        impact_callback = spawn_weapon_impact_effect;
    }
    if (launch_shot(&gun_point, 0, 0, 1) != 0) {
        launch_shot(&second_gun_point, 0, 0, 0);
    } else {
        launch_shot(&second_gun_point, 0, 0, 1);
    }
}
