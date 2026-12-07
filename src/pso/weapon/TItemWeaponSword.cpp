#include "types.h"
#include "pso/weapon/TItemWeaponSword.h"
#include "pso/item/TItem.h"
#include "pso/item/ItemType.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponSword::create(u8 *item) {
    if (item != NULL) {
        return new TItemWeaponSword(tl_05, item);
    }
    return NULL;
}

TItemWeaponSword::TItemWeaponSword(TObject *parent, u8 *item) : TItemWeapon(parent, item) {
    if (item[2] == 5 || item[1] == WEAPON_GROUP_FLOWENS_SWORD) {
        glows = 1;
    } else {
        glows = 0;
    }
    if (glows != 0) {
        set_weapon_flags(WEAPON_FLAG_DEFERRED_DRAW);
    }
    if (item[2] > 5U) {
        set_color_node(-1);
    }
}

TItemWeaponSword::~TItemWeaponSword() {}

void TItemWeaponSword::update_weapon() {
    if (get_item_index() == 5) {
        refresh_owner_stats();
    }
}

void TItemWeaponSword::transform_model_node() {
    if (glows != 0 && get_model_node_counter() == 1) {
        begin_particle_tev();
        load_projection_tex(0);
    }
}
