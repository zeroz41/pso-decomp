#include "pso/item/TItemData.h"
#include "pso/item/TItem.h"
#include "pso/weapon/TItemWeaponSealedJSword.h"
#include "pso/item/TItemTimerEventSlowCurse.h"
#include "types.h"
#include <stddef.h>
#include "pso/player/TObjPlayer.h"
#include "pso/item/armor/TItemProArmor.h"
#include "pso/weapon/TItemWeapon.h"
#include "pso/technique/TTecSlicer.h"
#include "pso/weapon/TItemWeaponFlightCutter.h"
#include "pso/weapon/TItemAttacker.h"
#include "pso/item/TItemHeapObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/item/ItemType.h"

// This object's copy of the slow curse timer's constructor (on_equipped calls
// it first).
TItemTimerEventSlowCurse::TItemTimerEventSlowCurse(TItemHeapObject *parent, u16 client, s32 period, f32 rate)
    : TItemTimerEvent(parent, client, period) {
    chance = rate;
}

s16 TObjPlayer::get_kill_count() {
    return this->kill_count;
}

TItem *TItemWeaponSealedJSword::create(TItemData *item) {
    if (item != NULL) {
        return new TItemWeaponSealedJSword(tl_05, item);
    }
    return NULL;
}

TItemWeaponSealedJSword::TItemWeaponSealedJSword(TObject *parent, TItemData *item) : TItemWeapon(parent, item) {}

TItemWeaponSealedJSword::~TItemWeaponSealedJSword() {}

void TItemWeaponSealedJSword::on_equipped() {
    if (effect_objects != NULL) {
        new TItemTimerEventSlowCurse(effect_objects, get_owner_client(), 3600, 0.25f);
    }
    kill_count_seen = owner->get_kill_count();
}

void TItemWeaponSealedJSword::update_weapon() {
    if (kill_count_seen < owner->get_kill_count()) {
        set_kill_count(get_kill_count() + 1);
        kill_count_seen = owner->get_kill_count();
    }
    if (get_kill_count() >= 0x59D8U && !test_item_flags(ITEM_FLAG_UNSEALED)) {
        add_item_flags(ITEM_FLAG_UNSEALED);
    }
}

void TItemWeaponSealedJSword::use() {
    TItemData item_data;
    if (get_kill_count() >= 0x59D8U) {
        item_data.data1.data_u8[0] = ITEM_TYPE_WEAPON;
        item_data.data1.data_u8[1] = WEAPON_GROUP_TSUMIKIRI_J_SWORD;
        item_data.data1.data_u8[2] = 0;
        replace_item_with_new_code(&item_data, this);
    }
}
