#include "pso/math/ClampedStep.h"
#include "types.h"
#include "pso/weapon/TItemWeaponRifle.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/effect/item/TItemEffLandHit.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItem.h"
#include <ginja/MatrixOps.h>

TItemWeaponRifle::~TItemWeaponRifle() {}

TItem *TItemWeaponRifle::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponRifle(tl_05, item);
    }
    return NULL;
}

TItemWeaponRifle::TItemWeaponRifle(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    impact_callback = spawn_weapon_impact_effect;
    barrel_scale = 1.0f;
    if (item->data1.data_u8[2] >= 5U) {
        set_color_node(-1);
    }
}

void TItemWeaponRifle::update_attack() {
    if (get_item_index() == 5) {
        ::approach_value(&barrel_scale, 0.2f, 1.0f);
    }
}

void TItemWeaponRifle::update_idle() {
    if (get_item_index() == 5) {
        ::approach_value(&barrel_scale, 0.1f, 0.6f);
    }
}

void TItemWeaponRifle::transform_model_node() {
    if ((get_item_index() == 5) && (get_model_node_counter() == 3)) {
        scale_matrix(NULL, 1.0f, barrel_scale, 1.0f);
    }
}
