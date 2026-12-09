#include "pso/math/ClampedStep.h"
#include "types.h"
#include <stddef.h>
#include "pso/weapon/TItemWeaponPartisanOfLightning.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixOps.h>
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnBeamNaginata::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnBeamNaginata(tl_05, item);
    }
    return NULL;
}

TItemWpnBeamNaginata::TItemWpnBeamNaginata(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    effect_thickness = 1.0f;
}

TItemWpnBeamNaginata::~TItemWpnBeamNaginata() {}

void TItemWpnBeamNaginata::update_attack() {
    ::approach_value(&effect_thickness, 0.3f, 1.0f);
}

void TItemWpnBeamNaginata::update_idle() {
    ::approach_value(&effect_thickness, 0.1f, 0.0f);
}

void TItemWpnBeamNaginata::transform_model_node() {
    switch (get_model_node_counter()) {
    case 1:
    case 2:
        scale_matrix(NULL, 1.0f, effect_thickness, effect_thickness);
        begin_effect_render();
        break;
    }
}
