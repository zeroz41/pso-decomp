#include "pso/math/ClampedStep.h"
#include "types.h"
#include <stddef.h>
#include "pso/weapon/TItemWeaponDemolitionComet.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixTransforms.h>
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponDemolitionComet::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponDemolitionComet(tl_05, item);
    }
    return NULL;
}

TItemWeaponDemolitionComet::TItemWeaponDemolitionComet(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    z_offset = 0.0f;
    alpha_offset = 1.0f;
}

TItemWeaponDemolitionComet::~TItemWeaponDemolitionComet() {}

void TItemWeaponDemolitionComet::update_attack() {
    ::approach_value(&z_offset, -1.0f, 0.0f);
    ::approach_value(&alpha_offset, 0.2f, 0.0f);
}

void TItemWeaponDemolitionComet::update_idle() {
    ::approach_value(&z_offset, 0.5f, 5.0f);
    ::approach_value(&alpha_offset, -0.1f, -1.0f);
}

void TItemWeaponDemolitionComet::transform_model_node() {
    switch (get_model_node_counter()) {
    case 2: {
        NJS_ARGB color = { alpha_offset, 0.0f, 0.0f, 0.0f };
        TItem::begin_offset_material_color(&color);
        break;
    }
    case 3:
        translate_matrix(0, 0.0f, 0.0f, -z_offset);
        break;
    case 4:
        translate_matrix(0, 0.0f, 0.0f, z_offset);
        break;
    }
}
