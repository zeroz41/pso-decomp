#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemToolSolAtomizer.h"
#include "pso/player/TObjPlayer.h"

TItem *TItemToolSolAtomizer::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolSolAtomizer(tl_05, item);
    }
    return NULL;
}

TItemToolSolAtomizer::TItemToolSolAtomizer(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemToolSolAtomizer::~TItemToolSolAtomizer() {}

void TItemToolSolAtomizer::apply_use_effect() {
    owner->clear_harmful_statuses();
}
