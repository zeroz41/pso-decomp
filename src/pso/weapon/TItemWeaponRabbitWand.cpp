#include "types.h"
#include "pso/weapon/TItemWeaponRabbitWand.h"
#include "pso/item/TItem.h"
#include <ginja/DebugFont.h>
#include "pso/player/TObjPlayer.h"
#include "pso/system/task/TMainTask.h"

TItem *TItemWpnRabbitCane::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWpnRabbitCane(tl_05, item);
    }
    return NULL;
}

TItemWpnRabbitCane::TItemWpnRabbitCane(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {}

TItemWpnRabbitCane::~TItemWpnRabbitCane() {}

void TItemWpnRabbitCane::transform_model_node() {
    s32 player_list;

    player_list = get_model_node_counter();
    get_current_matrix(&owner->item_node_matrices[player_list]);
    if (player_list == 9) {
        begin_effect_render();
    }
}
