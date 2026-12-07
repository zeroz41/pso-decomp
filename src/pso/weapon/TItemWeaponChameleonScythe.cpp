#include "pso/math/ClampedStep.h"
#include "types.h"
#include "pso/weapon/TItemWeaponChameleonScythe.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponChameleonScythe::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponChameleonScythe(tl_05, item);
    }
    return NULL;
}

TItemWeaponChameleonScythe::TItemWeaponChameleonScythe(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    scale.x = scale.y = scale.z = 1.0f;
}

TItemWeaponChameleonScythe::~TItemWeaponChameleonScythe() {}

void TItemWeaponChameleonScythe::on_equipped() {}

void TItemWeaponChameleonScythe::update_attack() {
    ::approach_value(&scale.z, 0.6f, 4.0f);
}

void TItemWeaponChameleonScythe::update_idle() {
    ::approach_value(&scale.z, -0.6f, 1.0f);
}

void TItemWeaponChameleonScythe::transform_model_node() {
    if (get_model_node_counter() == 2) {
        scale_current_matrix(&scale.x);
    }
}
