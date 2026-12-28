#include "pso/object/base/TObjAction.h"
#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjTpRecover.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItem.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjTpRecover::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjTpRecover(tl_05, item);
    }
    return NULL;
}

TItemObjTpRecover::TItemObjTpRecover(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjTpRecover::~TItemObjTpRecover() {}

void TItemObjTpRecover::apply_use_effect() {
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
    this->owner->add_actor_tp(stat_value);
}

s16 TItemObjTpRecover::calc_small_tp() {
    return (game_difficulty_selection * 25) + get_pmt_amount();
}

s16 TItemObjTpRecover::calc_large_tp() {
    return (game_difficulty_selection * 50) + get_pmt_amount();
}

s16 TItemObjTpRecover::get_max_tp() {
    return this->owner->get_tpmax();
}
