#include "types.h"
#include "pso/weapon/TItemWeaponMadamsParasol.h"
#include "pso/item/TItemHeapObject.h"
#include "pso/item/TItemTimerEventHpRegen.h"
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
    scale.close();
}

void TItemWpnSunShade::update_idle() {
    if (scale.open() == 1) {
        play_sound_effect(0x4001AA24, &owner->position, 0, 0);
    }
}

// Starts a 90-frame timer event on the effect objects (named
// madam_parasol_start_regen before; vtable slot 57).
void TItemWpnSunShade::on_equipped() {
    if (effect_objects != NULL) {
        new TItemTimerEventHpRegen(effect_objects, get_owner_client(), 90);
    }
}

void TItemWpnSunShade::transform_model_node() {
    if (get_model_node_counter() == 2) {
        scale_current_matrix(&scale.x);
    }
}
