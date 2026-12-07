#include "types.h"
#include "pso/weapon/TItemWeaponStingTip.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItemWeaponStingTip::~TItemWeaponStingTip() {}

TItem *TItemWeaponStingTip::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponStingTip(tl_05, item);
    }
    return NULL;
}

TItemWeaponStingTip::TItemWeaponStingTip(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    rotation_z = 0;
}

void TItemWeaponStingTip::update_weapon() {
    advance_angle_wrap(&rotation_z, ANGLE_DEGREES(18));
}

void TItemWeaponStingTip::transform_model_node() {
    switch (get_model_node_counter()) {
    case 1:
        TItem::begin_effect_render();
        rotate_matrix_z(NULL, rotation_z);
        return;
    case 2:
        TItem::begin_effect_render();
        rotate_matrix_z(NULL, -rotation_z);
        return;
    case 3:
        TItem::begin_effect_render();
        return;
    }
}
