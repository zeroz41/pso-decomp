#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemToolTelepipe.h"
#include "pso/technique/TTecCtrl.h"

TItem *TItemToolTelepipe::create(TItemData *item) {
    if (item != NULL) {
        return new TItemToolTelepipe(tl_05, item);
    }
    return NULL;
}

TItemToolTelepipe::TItemToolTelepipe(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemToolTelepipe::~TItemToolTelepipe() {}

void TItemToolTelepipe::apply_use_effect() {
    launch_technique(14, 0, this->owner);
}
