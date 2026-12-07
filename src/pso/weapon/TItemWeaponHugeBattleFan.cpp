#include "types.h"
#include "pso/weapon/TItemWeaponHugeBattleFan.h"
#include "pso/weapon/TItemWeaponBelraCannon.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponHugeBattleFan::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponHugeBattleFan(tl_05, item);
    }
    return NULL;
}

TItemWeaponHugeBattleFan::TItemWeaponHugeBattleFan(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    scale.x = scale.y = scale.z = 1.0f;
}

TItemWeaponHugeBattleFan::~TItemWeaponHugeBattleFan() {}

void TItemWeaponHugeBattleFan::update_weapon() {
    f32 y;

    y = scale.y;
    if (y < 1.0f) {
        scale.y += 0.1f;
        if (1.0f <= scale.y) {
            scale.y = 1.0f;
        }
    }
}

void TItemWeaponHugeBattleFan::emit_marker_effects() {
    scale.y = 0.1f;
}

void TItemWeaponHugeBattleFan::transform_model_node() {
    if (get_model_node_counter() == 1) {
        scale_current_matrix(&scale.x);
    }
}

void belra_cannon_return_timer(TObject *weapon) {
    if (weapon != NULL) {
        static_cast<TItemWeaponBelraCannon *>(weapon)->shot_ready = 1;
    }
}
