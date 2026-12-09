#include "types.h"
#include "pso/weapon/TItemWeaponStingTip.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemMenuCtrl.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"
#include "AngleUnits.h"

TItemWpnStingTip::~TItemWpnStingTip() {}

TItem *TItemWpnStingTip::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnStingTip(tl_05, item);
    }
    return NULL;
}

TItemWpnStingTip::TItemWpnStingTip(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    rotation_z = 0;
}

void TItemWpnStingTip::update_weapon() {
    advance_angle_wrap(&rotation_z, ANGLE_DEGREES(18));
}

void TItemWpnStingTip::transform_model_node() {
    switch (get_model_node_counter()) {
    case 1:
        begin_effect_render();
        rotate_matrix_z(NULL, rotation_z);
        return;
    case 2:
        begin_effect_render();
        rotate_matrix_z(NULL, -rotation_z);
        return;
    case 3:
        begin_effect_render();
        return;
    }
}
