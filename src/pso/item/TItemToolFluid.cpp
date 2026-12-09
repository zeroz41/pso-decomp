#include "pso/object/base/TObjAction.h"
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemToolFluid.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/ui/TLevelSelect.h"

TItem *TItemToolFluid::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolFluid(tl_05, item);
    }
    return NULL;
}

TItemToolFluid::TItemToolFluid(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemToolFluid::~TItemToolFluid() {}

void TItemToolFluid::apply_use_effect() {
    s16 stat_value;

    stat_value = 0;
    switch ((s32)this->get_item_index()) {
    case 0:
        stat_value = calc_small_tp();
        break;
    case 1:
        stat_value = calc_large_tp();
        break;
    case 2:
        stat_value = get_max_tp();
        break;
    }
    add_actor_tp(this->owner, stat_value);
}

s16 TItemToolFluid::calc_small_tp() {
    return (game_difficulty_selection * 25) + get_pmt_amount();
}

s16 TItemToolFluid::calc_large_tp() {
    return (game_difficulty_selection * 50) + get_pmt_amount();
}

s16 TItemToolFluid::get_max_tp() {
    return this->owner->get_tpmax();
}
