#include "types.h"
#include <string.h>
#include "pso/item/armor/TItemProUnit.h"
#include "pso/item/TItemData.h"
#include "pso/item/TItemHeapObject.h"
#include "pso/item/TItemTimerEventPbCharge.h"
#include "pso/item/TItemTimerEventTpRegen.h"
#include "pso/item/TItemTimerEventHpRegen.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/player/TObjPlayer.h"
#include "pso/item/item_pmt.h"
#include "pso/system/data/FlagWord.h"
#include "pso/system/task/TMainTask.h"

const char *item_pro_unit_class_name = "TItemProUnit";

// This object's copy of the timer event constructor (on_equip calls it).
TItemTimerEventPbCharge::TItemTimerEventPbCharge(TItemHeapObject *parent, u16 client, s32 period)
    : TItemTimerEvent(parent, client, period) {}

// The out-of-line copies of PlayerAttackController's EVP scale accessors.
f32 PlayerAttackController::get_evp() {
    return evp_scale;
}

void PlayerAttackController::set_evp(f32 scale) {
    evp_scale = scale;
}

TItemProUnit::~TItemProUnit() {}

void TItemProUnit::load_data() {}

void TItemProUnit::free() {}

TItem *TItemProUnit::create(u8 *item) {
    if (item != NULL) {
        return new TItemProUnit(tl_05, item);
    }
    return NULL;
}

TItemProUnit::TItemProUnit(TObject *parent, u8 *item) : TItemEquipBase(parent, item) {
    UnitPmtEntry *pmt;
    m_name = item_pro_unit_class_name;
    set_attach_slot(item[4] + EQUIP_SLOT_UNIT_1);
    technique_bonus = 0;
    evp_scale = 1.0f;
    pmt = (UnitPmtEntry *)lookup_item_pmt_record(item);
    if (pmt != NULL) {
        effect_type = pmt->stat;
        effect_amount = pmt->stat_amount;
        modifier_limit = pmt->modifier_amount * 2;
    } else {
        effect_type = 0;
        effect_amount = 0;
        modifier_limit = 0;
    }
    modifier = TItemData::get_unit_modifier(item);
    if ((modifier <= -10) || (modifier >= 10)) {
        modifier = 0;
    }
    memset(technique_added, 0, sizeof(technique_added));
    apply_unit_effect_flags();
}

void TItemProUnit::apply_unit_effect_flags() {
    switch (effect_type) {
    case UNIT_EFFECT_TECHNIQUE_LEVELS:
        technique_bonus = effect_amount;
        return;
    case UNIT_EFFECT_STATUS_CLEANSE:
        effect_flags.set(EQUIP_EFFECT_STATUS_CLEANSE);
        return;
    case UNIT_EFFECT_TIMER_EVENT:
        effect_flags.set(EQUIP_EFFECT_TIMER_EVENT);
        return;
    case UNIT_EFFECT_EVP_SCALE:
        evp_scale = 1.0f + (f32)effect_amount / 100.0f;
        return;
    case UNIT_EFFECT_POISON_IMMUNITY:
        effect_flags.set(EQUIP_EFFECT_POISON_IMMUNITY);
        return;
    case UNIT_EFFECT_PARALYSIS_IMMUNITY:
        effect_flags.set(EQUIP_EFFECT_PARALYSIS_IMMUNITY);
        return;
    case UNIT_EFFECT_SHOCK_IMMUNITY:
        effect_flags.set(EQUIP_EFFECT_SHOCK_IMMUNITY);
        return;
    case UNIT_EFFECT_SLOW_IMMUNITY:
        effect_flags.set(EQUIP_EFFECT_SLOW_IMMUNITY);
        return;
    case UNIT_EFFECT_CONFUSION_IMMUNITY:
        effect_flags.set(EQUIP_EFFECT_CONFUSION_IMMUNITY);
        return;
    case UNIT_EFFECT_FREEZE_IMMUNITY:
        effect_flags.set(EQUIP_EFFECT_FREEZE_IMMUNITY);
    default:
        return;
    }
}

void TItemProUnit::on_equip() {
    switch (effect_type) {
    case UNIT_EFFECT_HP_REGEN:
        if (effect_objects != NULL) {
            new TItemTimerEventHpRegen(effect_objects, get_owner_client(), (s32)(30.0f * effect_amount));
        }
        break;
    case UNIT_EFFECT_TP_REGEN:
        if (effect_objects != NULL) {
            new TItemTimerEventTpRegen(effect_objects, get_owner_client(), (s32)(30.0f * effect_amount));
        }
        break;
    case UNIT_EFFECT_PB_CHARGE:
        if (effect_objects != NULL) {
            new TItemTimerEventPbCharge(effect_objects, get_owner_client(), (s32)(30.0f * effect_amount));
        }
        break;
    }
}

// Built without common subexpression elimination: the owner is reloaded for
// every technique.
#pragma push
#pragma opt_common_subs off

void TItemProUnit::apply_owner_bonuses() {
    u8 level;
    s16 i;
    u8 limit;
    s16 bonus;
    u8 total;
    if (technique_bonus != 0) {
        for (i = 0; i != TECHNIQUE_COUNT; i++) {
            if (i == TECHNIQUE_RYUKER || i == TECHNIQUE_REVERSER) {
                continue;
            }
            level = owner->technique_state.get_cast_technique_level(i);
            if (level != 0xFF) {
                // Called with the class byte unextended: this TU saw the
                // limit lookup as taking two u8s.
                limit = get_technique_learn_limit(owner->appearance.classId, (u8)i);
                bonus = technique_bonus;
                total = level + bonus;
                if (limit < total) {
                    technique_added[i] = bonus + limit - total;
                    total = limit;
                } else {
                    technique_added[i] = bonus;
                }
                owner->technique_state.set_learned_level(i, total);
            }
        }
    }
}

#pragma pop

void TItemProUnit::update_equipped() {
    if (effect_type == UNIT_EFFECT_EVP_SCALE) {
        if (owner->attack_state.get_evp() < evp_scale) {
            owner->attack_state.set_evp(evp_scale);
        }
    }
}

void TItemProUnit::on_unequip() {
    set_attach_slot(EQUIP_SLOT_UNIT_1);
}

void TItemProUnit::remove_owner_bonuses() {
    s32 i;
    if (effect_type == UNIT_EFFECT_EVP_SCALE) {
        owner->attack_state.set_evp(1.0f);
    }
    i = 0;
    do {
        owner->technique_state.set_learned_level(
            (s16)i, (u8)(owner->technique_state.get_cast_technique_level((s16)i) - technique_added[i]));
        i += 1;
    } while (i != TECHNIQUE_COUNT);
    memset(technique_added, 0, sizeof(technique_added));
}

void TItemProUnit::write_item_data(TItemData *data) {
    data->data1.data_u8[4] = (s8)get_attach_slot() - EQUIP_SLOT_UNIT_1;
    data->set_unit_modifier(modifier);
}

void TItemProUnit::update_owned() {
    if ((modifier_limit < modifier) || (modifier < -modifier_limit)) {
        modifier = 0;
    }
}

void TItemProUnit::carry_over_stats(TItemData *, TItem *) {}
