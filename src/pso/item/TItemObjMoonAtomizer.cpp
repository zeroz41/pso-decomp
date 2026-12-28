#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjMoonAtomizer.h"
#include "pso/ui/hud/TLockOnCursor.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/TObjPlayerActions.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/EntityId.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjMoonAtomizer::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjMoonAtomizer(tl_05, item);
    }
    return NULL;
}

TItemObjMoonAtomizer::TItemObjMoonAtomizer(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjMoonAtomizer::~TItemObjMoonAtomizer() {}

void TItemObjMoonAtomizer::apply_use_effect() {
    LockOnActionSlot *slot;
    TLockOnCursor *cursor;
    if (this->owner->is_local_or_split_screen()) {
        cursor = this->owner->lock_on_cursor;
        if (cursor != NULL) {
            slot = cursor->find_by_palette_tag(ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_MOON_ATOMIZER);
            if (slot != NULL) {
                if (slot->target_records.get_record(0)->get_entity_id() != NO_ENTITY_ID) {
                    send_6x33_revive_player(this->owner->get_entity_id(),
                                            slot->target_records.get_record(0)->get_entity_id());
                }
            }
        }
    }
}
