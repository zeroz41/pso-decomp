#include "types.h"
#include "pso/weapon/TItemWeaponYamigarasu.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemHeapObject.h"
#include "pso/item/TItemTimerEventConfusionCurse.h"
#include "pso/item/TItemTimerEventHpDrain.h"
#include "pso/system/task/TMainTask.h"

// This object's copy of the confusion curse timer's constructor (on_equipped
// calls it first).
TItemTimerEventConfusionCurse::TItemTimerEventConfusionCurse(TItemHeapObject *parent, u16 client, s32 period, f32 rate)
    : TItemTimerEvent(parent, client, period) {
    chance = rate;
}

TItem *TItemWeaponYamigarasu::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponYamigarasu(tl_05, item);
    }
    return NULL;
}

TItemWeaponYamigarasu::TItemWeaponYamigarasu(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {}

TItemWeaponYamigarasu::~TItemWeaponYamigarasu() {}

void TItemWeaponYamigarasu::on_equipped() {
    if (effect_objects != NULL) {
        new TItemTimerEventConfusionCurse(effect_objects, get_owner_client(), 3600, 0.25f);
        new TItemTimerEventHpDrain(effect_objects, get_owner_client(), 90);
    }
}
