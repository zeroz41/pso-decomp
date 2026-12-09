#include "types.h"
#include "pso/weapon/TItemWeaponMadamsUmbrella.h"
#include "pso/item/TItemHeapObject.h"
#include "pso/item/TItemTimerEventTpRegen.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixStack.h>
#include "pso/system/SoundEffect.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnUmbrella::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnUmbrella(tl_05, item);
    }
    return NULL;
}

TItemWpnUmbrella::TItemWpnUmbrella(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    scale.x = scale.y = scale.z = 1.0f;
}

TItemWpnUmbrella::~TItemWpnUmbrella() {}

void TItemWpnUmbrella::update_attack() {
    scale.close();
}

void TItemWpnUmbrella::update_idle() {
    if (scale.open() == 1) {
        play_sound_effect(0x4001AA24, &owner->position, 0, 0);
    }
}

// Starts a 90-frame timer event on the effect objects (named
// madam_umbrella_start_regen before; vtable slot 57).
void TItemWpnUmbrella::on_equipped() {
    if (effect_objects != NULL) {
        new TItemTimerEventTpRegen(effect_objects, get_owner_client(), 90);
    }
}

void TItemWpnUmbrella::transform_model_node() {
    if (get_model_node_counter() == 2) {
        scale_current_matrix(&scale.x);
    }
}
