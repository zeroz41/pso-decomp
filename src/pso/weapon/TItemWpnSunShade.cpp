#include "types.h"
#include "pso/math/ClampedStep.h"
#include "pso/weapon/TItemWpnSunShade.h"
#include "pso/item/TItemHeapObject.h"
#include "pso/item/TItemUpHP.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixStack.h>
#include "pso/system/SoundEffect.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnSunShade::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnSunShade(tl_05, item);
    }
    return NULL;
}

TItemWpnSunShade::TItemWpnSunShade(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    scale.x = scale.y = scale.z = 1.0f;
}

TItemWpnSunShade::~TItemWpnSunShade() {}

void TItemWpnSunShade::update_attack() {
    approach_value(&scale.x, -0.14f, 0.3f);
    approach_value(&scale.y, 0.04000001f, 1.2f);
    approach_value(&scale.z, -0.14f, 0.3f);
}

void TItemWpnSunShade::update_idle() {
    s32 reached_limit = 0;
    if (scale.x < 1.0f) {
        scale.x += 0.14f;
        if (1.0f <= scale.x) {
            scale.x = 1.0f;
            reached_limit = 1;
        }
    }
    approach_value(&scale.y, -0.04000001f, 1.0f);
    approach_value(&scale.z, 0.14f, 1.0f);
    if (reached_limit == 1) {
        play_sound_effect(0x4001AA24, &owner->position, 0, 0);
    }
}

// Starts a 90-frame timer event on the effect objects (named
// madam_parasol_start_regen before; vtable slot 57).
void TItemWpnSunShade::on_equipped() {
    if (effect_objects != NULL) {
        new TItemUpHP(effect_objects, get_owner_client(), 90);
    }
}

void TItemWpnSunShade::transform_model_node() {
    if (get_model_node_counter() == 2) {
        scale_current_matrix(&scale.x);
    }
}
