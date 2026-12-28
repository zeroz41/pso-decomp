#include "types.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/TItemObjTrapVision.h"
#include "pso/item/TItemObjectTV.h"
#include "pso/item/TItemTimerEvent.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/player/PlayerCommands.h"
#include "pso/object/base/TObjBase.h"
#include "pso/player/PlayerSlots.h"
#include "pso/item/TItemInline.h"

TItem *TItemObjTrapVision::create(TItemData *item) {
    if (item != NULL) {
        return new TItemObjTrapVision(tl_05, item);
    }
    return NULL;
}

TItemObjTrapVision::TItemObjTrapVision(TObject *parent, TItemData *item) : TItemObject(parent, item) {}

TItemObjTrapVision::~TItemObjTrapVision() {}

void TItemObjTrapVision::apply_use_effect() {
    TItemObjectTV::create(tl_05, owner);
}

void TItemObjectTV::create(TObject *parent, TObjPlayer *player) {
    if (parent != NULL && player != NULL) {
        new TItemObjectTV(parent, player);
    }
}

TItemObjectTV::TItemObjectTV(TObject *parent, TObjPlayer *player) : TObject(parent) {
    client_id = player->get_entity_id();
    TItemTimerEvent::start_event_by_index(client_id);
    frames_left = 3;
}

TItemObjectTV::~TItemObjectTV() {
    TItemTimerEvent::clear_timer_slot(client_id);
}

void TItemObjectTV::run_task() {
    s32 frames;

    if (get_player_by_client_id(client_id) == NULL) {
        queue_destruction();
        return;
    }
    frames = frames_left;
    if (frames == 0) {
        queue_destruction();
        return;
    }
    frames_left = frames - 1;
}
