#include "types.h"
#include "pso/weapon/TItemWeaponRabbitWand.h"
#include "pso/item/TItem.h"
#include <ginja/DebugFont.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWeaponRabbitWand::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponRabbitWand(tl_05, item);
    }
    return NULL;
}

TItemWeaponRabbitWand::TItemWeaponRabbitWand(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {}

TItemWeaponRabbitWand::~TItemWeaponRabbitWand() {}

void TItemWeaponRabbitWand::transform_model_node() {
    s32 player_list;

    player_list = get_model_node_counter();
    get_current_matrix(&owner->item_node_matrices[player_list]);
    if (player_list == 9) {
        TItem::begin_effect_render();
    }
}
