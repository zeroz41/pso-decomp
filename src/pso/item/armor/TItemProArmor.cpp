#include "types.h"
#include "pso/item/armor/TItemProArmor.h"
#include "pso/item/armor/TItemProArmorParticle.h"
#include "pso/item/TItemData.h"
#include "pso/item/TItemHeapObject.h"
#include "pso/effect/item/TItemEffArmor.h"
#include "pso/item/TItemTimerEvent.h"
#include "pso/item/TItemTimerEventTpDrain.h"
#include "pso/item/TItemTimerEventHpDrain.h"
#include "pso/item/TItemTimerEventTpRegen.h"
#include "pso/item/TItemTimerEventHpRegen.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/system/data/FlagWord.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/base/TObjBase.h"

// Defined in TItemData.cpp, which has no header yet.

const char *item_pro_armor_class_name = "TItemProArmor";

// The four timer event constructors, last in this unit's code, are this object's copies of the ones on_equip
// calls (TItemProShield and TItemProUnit call two of them too).

TItemTimerEventHpRegen::TItemTimerEventHpRegen(TItemHeapObject *parent, u16 client, s32 period)
    : TItemTimerEvent(parent, client, period) {}

TItemTimerEventTpRegen::TItemTimerEventTpRegen(TItemHeapObject *parent, u16 client, s32 period)
    : TItemTimerEvent(parent, client, period) {}

TItemTimerEventHpDrain::TItemTimerEventHpDrain(TItemHeapObject *parent, u16 client, s32 period)
    : TItemTimerEvent(parent, client, period) {}

TItemTimerEventTpDrain::TItemTimerEventTpDrain(TItemHeapObject *parent, u16 client, s32 period)
    : TItemTimerEvent(parent, client, period) {}

TItemProArmor::~TItemProArmor() {}

void TItemProArmor::load_data() {}

void TItemProArmor::free() {}

TItem *TItemProArmor::create(u8 *item) {
    if (item != NULL) {
        switch (((ArmorPmtEntry *)lookup_item_pmt_record(item))->model_type) {
        case ARMOR_MODEL_PLAIN:
        case ARMOR_MODEL_REFRESH_STATS:
            return new TItemProArmor(tl_05, item);
        case ARMOR_MODEL_PARTICLE:
            return new TItemProArmorParticle(tl_05, item);
        }
    }
    return NULL;
}

TItemProArmor::TItemProArmor(TObject *parent, u8 *item) : TItemEquipBase(parent, item) {
    m_name = item_pro_armor_class_name;
    set_attach_slot(EQUIP_SLOT_ARMOR);
    armor_flags = 0;
    slot_count = item[5];
    TItemData *record = reinterpret_cast<TItemData *>(item);
    dfp_bonus = TItemData::get_dfp_bonus(record);
    evp_bonus = TItemData::get_evp_bonus(record);
    pmt = (ArmorPmtEntry *)lookup_item_pmt_record(item);
    dfp_range = pmt->dfp_range;
    evp_range = pmt->evp_range;
    if (slot_count > ARMOR_MAX_SLOTS) {
        slot_count = ARMOR_MAX_SLOTS;
    }
    apply_armor_effect_flags();
}

void TItemProArmor::request_equipped_model() {
    if (!is_hidden()) {
        TObjPlayer::spawn_appearance_effect(owner->get_entity_id());
    }
}

void TItemProArmor::update_equipped() {
    if (armor_flags & ARMOR_FLAG_REFRESH_STATS) {
        refresh_owner_stats();
    }
}

void TItemProArmor::on_equip() {
    if (effect_objects == NULL) {
        return;
    }
    switch (get_item_index()) {
    case 27:
        new TItemTimerEventHpRegen(effect_objects, get_owner_client(), 150);
        break;
    case 28:
        new TItemTimerEventTpRegen(effect_objects, get_owner_client(), 300);
        break;
    case 32:
        new TItemTimerEventHpDrain(effect_objects, get_owner_client(), 300);
        break;
    case 33:
        new TItemTimerEventHpDrain(effect_objects, get_owner_client(), 240);
        break;
    case 34:
        new TItemTimerEventHpDrain(effect_objects, get_owner_client(), 210);
        break;
    case 43:
        new TItemTimerEventHpDrain(effect_objects, get_owner_client(), 150);
        break;
    case 49:
        new TItemTimerEventTpDrain(effect_objects, get_owner_client(), 150);
        break;
    case 45:
        new TItemEffArmorPulse(effect_objects, get_owner_client());
        break;
    }
}

void TItemProArmor::write_item_data(TItemData *data) {
    data->data1.data_u8[5] = slot_count;
    data->set_dfp_bonus(dfp_bonus);
    data->set_evp_bonus(evp_bonus);
}

void TItemProArmor::update_owned() {
    if (dfp_range < dfp_bonus) {
        dfp_bonus = 0;
    }
    if (evp_range < evp_bonus) {
        evp_bonus = 0;
    }
}

u8 TItemProArmor::get_slot_count() {
    return slot_count;
}

void TItemProArmor::add_slot() {
    if (slot_count < ARMOR_MAX_SLOTS) {
        slot_count++;
    }
}

void TItemProArmor::carry_over_stats(TItemData *data, TItem *item) {
    data->data1.data_u8[5] = ((TItemProArmor *)item)->slot_count;
}

void TItemProArmor::apply_armor_effect_flags() {
    switch (get_item_index()) {
    case 35:
        effect_flags.set(EQUIP_EFFECT_TIMER_EVENT);
        break;
    case 51:
        effect_flags.set(EQUIP_EFFECT_PARALYSIS_IMMUNITY);
        break;
    }
    switch (pmt->model_type) {
    case ARMOR_MODEL_PLAIN:
        break;
    case ARMOR_MODEL_REFRESH_STATS:
        armor_flags |= ARMOR_FLAG_REFRESH_STATS;
        break;
    case ARMOR_MODEL_PARTICLE:
        break;
    }
}
