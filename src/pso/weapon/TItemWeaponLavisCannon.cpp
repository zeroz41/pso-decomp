#include "types.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/weapon/TItemWeaponLavisCannon.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/effect/item/TItemEffLavis.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItemWpnOriginalSaber::~TItemWpnOriginalSaber() {}

TItem *TItemWpnOriginalSaber::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnOriginalSaber(tl_05, item);
    }
    return NULL;
}

TItemWpnOriginalSaber::TItemWpnOriginalSaber(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_SPECIAL_AS_HEAVY | WEAPON_FLAG_NO_DEFAULT_ATTACK);
    shot_callback = create_lavis_shot;
    shot_speed = 10.0f;
    rotation_z = 0;
}

void TItemWpnOriginalSaber::transform_model_node() {
    if (get_model_node_counter() == 2) {
        rotate_matrix_z(NULL, rotation_z);
        advance_angle_wrap(&rotation_z, ANGLE_DEGREES(36));
    }
}

void TItemWpnOriginalSaber::emit_marker_effects() {
    if (is_special_attack()) {
        drain_owner_hp_fraction(0.05f);
        launch_rare_weapon_special(0, 1, 1.0f);
        return;
    }
    update_active_game_effect();
}
