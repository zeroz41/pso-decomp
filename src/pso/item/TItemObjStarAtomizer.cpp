#include "types.h"
#include "pso/item/TItemObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjStarAtomizer.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjStarAtomizer::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjStarAtomizer(tl_05, item);
    }
    return NULL;
}

TItemObjStarAtomizer::TItemObjStarAtomizer(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjStarAtomizer::~TItemObjStarAtomizer() {}

void TItemObjStarAtomizer::apply_use_effect() {
    send_star_atomizer_targets(this->owner);
}
