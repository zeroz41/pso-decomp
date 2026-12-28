#include "types.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjHpRecover.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/TLevelSelect.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjHpRecover::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjHpRecover(tl_05, item);
    }
    return NULL;
}

TItemObjHpRecover::TItemObjHpRecover(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjHpRecover::~TItemObjHpRecover() {}

// Monomate and dimate heal their PMT amount plus half of it per difficulty
// level; the trimate fills HP.
void TItemObjHpRecover::apply_use_effect() {
    s32 t;
    if (get_item_index() != 2) {
        int heal;
        t = get_pmt_amount();
        heal = game_difficulty_selection;
        heal = t + (heal * (t / 2));
        this->owner->add_actor_hp(heal);
    } else {
        this->owner->add_actor_hp(((TObjAction *)this->owner)->get_hpmax());
    }
}
