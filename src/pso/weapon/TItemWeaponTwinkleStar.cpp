#include "types.h"
#include "pso/weapon/TItemWeaponTwinkleStar.h"
#include "pso/player/TObjPlayer.h"
#include <ginja/MatrixReflect.h>
#include "pso/system/task/TMainTask.h"
#include "pso/effect/item/TItemEffCane.h"
#include "AngleUnits.h"

TItem *TItemWeaponTwinkleStar::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponTwinkleStar(tl_05, item);
    }
    return NULL;
}

TItemWeaponTwinkleStar::TItemWeaponTwinkleStar(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    star_angle = 0;
}

TItemWeaponTwinkleStar::~TItemWeaponTwinkleStar() {}

void TItemWeaponTwinkleStar::emit_marker_effects() {
    if (get_attack_stage() == 0) {
        TItemEffCane::spawn_pair(tl_05, this, 2, 4);
    }
}

void TItemWeaponTwinkleStar::update_weapon() {
    star_angle += ANGLE_DEGREES(18);
}

void TItemWeaponTwinkleStar::transform_model_node() {
    switch (get_model_node_counter()) {
    case 1:
        TItem::begin_effect_render();
        rotate_matrix_y(0, star_angle);
        return;
    case 3:
        TItem::begin_effect_render();
        rotate_matrix_y(0, -star_angle);
    case 2:
        return;
    }
}
