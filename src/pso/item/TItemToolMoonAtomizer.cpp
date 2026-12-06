#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemToolMoonAtomizer.h"
#include "pso/ui/hud/TLockOnCursor.h"
#include "pso/player/TObjPlayer.h"
#include "pso/player/TObjPlayerActions.h"
#include "pso/object/base/TObjBase.h"
#include "pso/object/base/EntityId.h"

TItem *TItemToolMoonAtomizer::create(u8 *item) {
    if (item != NULL) {
        return new TItemToolMoonAtomizer(tl_05, item);
    }
    return NULL;
}

TItemToolMoonAtomizer::TItemToolMoonAtomizer(TObject *parent, u8 *item) : TItemObject(parent, item) {}

TItemToolMoonAtomizer::~TItemToolMoonAtomizer() {}

#pragma push
#pragma scheduling off

void TItemToolMoonAtomizer::apply_use_effect() {
    LockOnActionSlot *slot;
    TLockOnCursor *cursor;
    if (((TObjPlayer *)this->owner)->is_local_or_split_screen()) {
        cursor = this->owner->lock_on_cursor;
        if (cursor != NULL) {
            slot = cursor->find_by_pos(ACTION_PALETTE_MODE_ITEM, ACTION_PALETTE_ITEM_MOON_ATOMIZER);
            if (slot != NULL) {
                if (slot->target_records.get_record(0)->get_entity_id() != NO_ENTITY_ID) {
                    send_6x33_revive_player(this->owner->get_entity_id(),
                                            slot->target_records.get_record(0)->get_entity_id());
                }
            }
        }
    }
}

#pragma pop
