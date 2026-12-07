#include "types.h"
#include "pso/weapon/TItemWeaponMonkeyKingBar.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeapon.h"
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItem.h"

TItem *TItemWeaponMonkeyKingBar::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponMonkeyKingBar(tl_05, item);
    }
    return NULL;
}

TItemWeaponMonkeyKingBar::TItemWeaponMonkeyKingBar(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    scale.x = scale.y = scale.z = 1.0f;
}

TItemWeaponMonkeyKingBar::~TItemWeaponMonkeyKingBar() {}

void TItemWeaponMonkeyKingBar::transform_model_node() {
    if (get_model_node_counter() == 0) {
        scale_current_matrix(&scale.x);
    }
}

void TItemWeaponMonkeyKingBar::update_attack() {
    if (scale.z < 1.0f) {
        scale.z += 0.3f;
        if (1.0f < scale.z) {
            scale.z = 1.0f;
        }
    }
}

void TItemWeaponMonkeyKingBar::update_idle() {
    if (0.08f < scale.z) {
        scale.z -= 0.3f;
        if (scale.z < 0.08f) {
            scale.z = 0.08f;
        }
    }
}
