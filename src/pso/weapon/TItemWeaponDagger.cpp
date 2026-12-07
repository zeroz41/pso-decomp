#include "pso/math/ClampedStep.h"
#include "types.h"
#include "pso/item/TItem.h"
#include "pso/player/TObjPlayer.h"
#include "pso/weapon/TItemWeaponDagger.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixOps.h>

void TItemWeapon::set_color_node(s16 node) {
    color_node = node;
}

TItemWeaponDagger::~TItemWeaponDagger() {}

TItem *TItemWeaponDagger::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponDagger(tl_05, item);
    }
    return NULL;
}

TItemWeaponDagger::TItemWeaponDagger(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    u8 kind;
    set_weapon_flags(WEAPON_FLAG_MODEL_IN_BOTH_HANDS | WEAPON_FLAG_BOTH_HANDS);
    blade_scale = 1.0f;
    kind = item->data1.data_u8[2];
    if ((kind >= 5U) && (kind != 7)) {
        set_color_node(-1);
    }
}

void TItemWeaponDagger::update_attack() {
    if (get_item_index() == 5) {
        ::approach_value(&blade_scale, 0.5f, 1.0f);
    }
}

void TItemWeaponDagger::update_idle() {
    if (get_item_index() == 5) {
        ::approach_value(&blade_scale, 0.2f, 0.0f);
    }
}

void TItemWeaponDagger::transform_model_node() {
    if (get_item_index() == 5) {
        s32 n = get_model_node_counter();
        switch (n) {
        case 3:
        case 4:
            scale_matrix(0, 1.0f, blade_scale, blade_scale);
            break;
        }
    }
}
