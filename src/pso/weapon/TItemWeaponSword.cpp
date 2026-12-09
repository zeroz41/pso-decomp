#include "types.h"
#include "pso/weapon/TItemWeaponSword.h"
#include "pso/item/TItem.h"
#include "pso/item/ItemType.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnSword::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnSword(tl_05, item);
    }
    return NULL;
}

TItemWpnSword::TItemWpnSword(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {
    if (item->data1.data_u8[2] == 5 || item->data1.data_u8[1] == WEAPON_GROUP_FLOWENS_SWORD) {
        glows = 1;
    } else {
        glows = 0;
    }
    if (glows != 0) {
        set_weapon_flags(WEAPON_FLAG_DEFERRED_DRAW);
    }
    if (item->data1.data_u8[2] > 5U) {
        set_color_node(-1);
    }
}

TItemWpnSword::~TItemWpnSword() {}

void TItemWpnSword::update_weapon() {
    if (get_item_index() == 5) {
        refresh_owner_stats();
    }
}

void TItemWpnSword::transform_model_node() {
    if (glows != 0 && get_model_node_counter() == 1) {
        begin_particle_tev();
        load_projection_tex(0);
    }
}
