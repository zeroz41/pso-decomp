#include "types.h"
#include "pso/weapon/TItemWeaponHarisenBattleFan.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponHarisenBattleFan::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponHarisenBattleFan(tl_05, item);
    }
    return NULL;
}

TItemWeaponHarisenBattleFan::TItemWeaponHarisenBattleFan(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    scale.x = scale.y = scale.z = 1.0f;
}

TItemWeaponHarisenBattleFan::~TItemWeaponHarisenBattleFan() {}

void TItemWeaponHarisenBattleFan::update_weapon() {
    if (scale.y < 1.0f) {
        scale.y += 0.1f;
        if (1.0f <= scale.y) {
            scale.y = 1.0f;
        }
    }
}

void TItemWeaponHarisenBattleFan::emit_marker_effects() {
    scale.y = 0.1f;
}

void TItemWeaponHarisenBattleFan::transform_model_node() {
    if (get_model_node_counter() == 1) {
        scale_current_matrix(&scale.x);
    }
}
