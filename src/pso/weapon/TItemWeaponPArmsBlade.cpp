#include "types.h"
#include "pso/weapon/TItemWeaponPArmsBlade.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/system/data/FlagWord.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/system/task/TMainTask.h"
#include <stdlib.h>

s16 TItemWeaponPArmsBlade::get_photon_color_id() {
    return this->photon_color_id;
}

void TItemWeaponPArmsBlade::set_photon_color_id(s16 v) {
    this->photon_color_id = v;
}

TItemWeaponPArmsBlade::~TItemWeaponPArmsBlade() {}

TItem *TItemWeaponPArmsBlade::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponPArmsBlade(tl_05, item);
    }
    return NULL;
}

TItemWeaponPArmsBlade::TItemWeaponPArmsBlade(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    set_weapon_flags(WEAPON_FLAG_BOTH_HANDS | WEAPON_FLAG_NO_DEFAULT_MODEL_DRAW);
}

void TItemWeaponPArmsBlade::draw_held_model() {
    s32 saved = get_photon_color_id();
    NJS_OBJECT *saved_model = item_model;
    if (is_rand_below_threshold() == 0) {
        set_photon_color_id(8);
        item_render_state.set(4);
    }
    draw_weapon_model();
    if (get_photon_color_id() != 8) {
        update_trail_slot(0);
    }
    item_model = second_model;
    if (is_rand_below_threshold() == 0) {
        set_photon_color_id(8);
        item_render_state.set(4);
    } else {
        set_photon_color_id(saved);
    }
    draw_weapon_at_joint(35);
    if (get_photon_color_id() != 8) {
        update_trail_slot(1);
    }
    item_model = saved_model;
    set_photon_color_id(saved);
}

s32 TItemWeaponPArmsBlade::is_rand_below_threshold() {
    if ((1.0f / 32768.0f) * (f32)rand() < 0.3f) {
        return 0;
    }
    return 1;
}
