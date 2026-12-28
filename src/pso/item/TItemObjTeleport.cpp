#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjTeleport.h"
#include "pso/technique/TTecCtrl.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjTeleport::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjTeleport(tl_05, item);
    }
    return NULL;
}

TItemObjTeleport::TItemObjTeleport(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjTeleport::~TItemObjTeleport() {}

void TItemObjTeleport::apply_use_effect() {
    launch_technique(14, 0, this->owner);
}
