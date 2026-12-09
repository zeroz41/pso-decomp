#include "types.h"
#include "pso/item/TItem.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemToolMate.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjActionHelpers.h"
#include "pso/ui/TLevelSelect.h"

TItem *TItemToolMate::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolMate(tl_05, item);
    }
    return NULL;
}

TItemToolMate::TItemToolMate(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemToolMate::~TItemToolMate() {}

// Monomate and dimate heal their PMT amount plus half of it per difficulty
// level; the trimate fills HP.
void TItemToolMate::apply_use_effect() {
    s32 t;
    if (get_item_index() != 2) {
        int heal;
        t = get_pmt_amount();
        heal = game_difficulty_selection;
        heal = t + (heal * (t / 2));
        add_actor_hp((TObjAction *)this->owner, heal);
    } else {
        add_actor_hp((TObjAction *)this->owner, ((TObjAction *)this->owner)->get_hpmax());
    }
}
