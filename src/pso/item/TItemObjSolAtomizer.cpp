#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjSolAtomizer.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjSolAtomizer::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjSolAtomizer(tl_05, item);
    }
    return NULL;
}

TItemObjSolAtomizer::TItemObjSolAtomizer(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjSolAtomizer::~TItemObjSolAtomizer() {}

void TItemObjSolAtomizer::apply_use_effect() {
    owner->clear_harmful_statuses();
}
