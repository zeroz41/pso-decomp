#include "types.h"
#include "pso/weapon/TItemWeaponSRankHarisen.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixStack.h>
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnOnHarisen::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnOnHarisen(tl_05, item);
    }
    return NULL;
}

TItemWpnOnHarisen::TItemWpnOnHarisen(TObject *parent, TItemData *item) : TItemWpnOriginalName(parent, item) {
    scale.x = scale.y = scale.z = 1.0f;
}

TItemWpnOnHarisen::~TItemWpnOnHarisen() {}

void TItemWpnOnHarisen::update_weapon() {
    if (scale.y < 1.0f) {
        scale.y += 0.1f;
        if (1.0f <= scale.y) {
            scale.y = 1.0f;
        }
    }
}

void TItemWpnOnHarisen::start_attack_effect() {
    scale.y = 0.1f;
}

void TItemWpnOnHarisen::transform_model_node() {
    if (get_model_node_counter() == 1) {
        scale_current_matrix(&scale.x);
    }
}
