#include "types.h"
#include "pso/item/TItemObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemToolStarAtomizer.h"
#include "pso/player/TObjPlayer.h"

TItem *TItemToolStarAtomizer::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolStarAtomizer(tl_05, item);
    }
    return NULL;
}

TItemToolStarAtomizer::TItemToolStarAtomizer(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemToolStarAtomizer::~TItemToolStarAtomizer() {}

void TItemToolStarAtomizer::apply_use_effect() {
    send_star_atomizer_targets(this->owner);
}
