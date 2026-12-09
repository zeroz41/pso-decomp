#include "pso/effect/particle/ParticleFactory.h"
#include "types.h"
#include "string.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemData.h"
#include "pso/item/TItemHeapObject.h"
#include "pso/item/TItemTimerEvent.h"
#include "pso/object/key/TOKeyMachine01.h"
#include "pso/quest/TQuestListVM.h"
#include "pso/technique/TechniqueBoost.h"
#include "pso/player/PlayerAttackParams.h"
#include "pso/player/TObjPlayer.h"
#include "pso/object/base/TObjAction.h"
#include "pso/system/data/FlagWord.h"
#include "pso/map/FloorArea.h"
#include "pso/system/vector.h"
#include "pso/item/TItemLoad.h"
#include "pso/item/TItemLockCountCtrl.h"
#include "pso/item/StatusImmunityLocks.h"
#include "pso/object/base/ActorCollision.h"
#include "pso/item/ItemType.h"

const char *item_equip_base_class_name = "TItemEquipBase";

void AttackParams::add_atp_min(s16 amount) {
    atp_min += amount;
}

void AttackParams::add_atp_max(s16 amount) {
    atp_max += amount;
}

void AttackParams::add_ata(s16 amount) {
    ata += amount;
}

AttackParams *get_actor_attack_params(TObjAction *actor) {
    return actor->attack_params;
}

ActorParamBlock *get_actor_param_block(TObjAction *actor) {
    return actor->param_block;
}

void AttackParams::sub_atp_min(s16 amount) {
    atp_min -= amount;
}

void AttackParams::sub_atp_max(s16 amount) {
    atp_max -= amount;
}

void AttackParams::sub_ata(s16 amount) {
    ata -= amount;
}

void PlayerAttackController::clear_item_effect() {
    flags.clear(0x20);
}

void PlayerAttackController::set_item_effect() {
    flags.set(0x20);
}

void TechniqueBoost::clear() {
    technique = -1;
    flags = 0;
    amount = 0.0f;
}

TechniqueBoost::TechniqueBoost() {
    clear();
}

// Not a header inline: the game keeps this one copy for all 74 callers.
u8 TItem::get_item_index() {
    return item_index;
}

TItemEquipBase::TItemEquipBase(TObject *parent, TItemData *item) : TItem(parent, item) {
    m_name = item_equip_base_class_name;
    attach_slot = 0;
    attach_joint = 0;
    reset();
    model_resource_id = -1;
    effect_flags.reset();
    add_item_flags(ITEM_FLAG_EQUIPPABLE);
    effect_objects = new TItemHeapObject(this);
    model_motion = NULL;
    second_model = NULL;
    model_data[0] = NULL;
    model_data[1] = NULL;
}

TItemEquipBase::~TItemEquipBase() {
    remove_equip_effects();
}

void TItemEquipBase::request_equipped_model() {}

void TItemEquipBase::request_item_model() {
    request_model_load(get_item_group());
}

void TItemEquipBase::request_model_load(u8 group) {
    TItemData data;
    data.init();
    data.data1.data_u8[0] = get_item_type();
    data.data1.data_u8[1] = group;
    data.data1.data_u8[2] = get_item_index();
    model_resource_id = request_item_model_load(&data.data1.data_u8[0]);
}

void TItemEquipBase::release_model() {
    s16 id = model_resource_id;
    if (id != -1) {
        TItemLoad::release_resource_by_id(id);
        model_resource_id = -1;
        item_model = NULL;
        texlist = 0;
        second_model = NULL;
        model_motion = NULL;
        model_data[0] = NULL;
        model_data[1] = NULL;
    }
}

void TItemEquipBase::equip() {
    if (owner != NULL) {
        update_owner_visibility();
        set_mode(ITEM_MODE_EQUIPPED);
        add_item_flags(ITEM_FLAG_EQUIPPED);
        add_equip_stats(1);
        if ((get_current_floor_area() != AREA_LOBBY) && !effect_flags.test_flags_any(EQUIP_EFFECT_MODEL_REQUESTED)) {
            effect_flags.set(EQUIP_EFFECT_MODEL_REQUESTED);
            request_equipped_model();
        }
        apply_equip_effects();
        on_equip();
    }
}

void TItemEquipBase::add_equip_stats(s32 apply) {
    TItemData data;
    AttackParams *attack;
    ActorParamBlock *params;
    s32 item = (saddr)this;
    if (owner != NULL) {
        copy_to_item_data(&data);
        data.apply_equip_effects(owner, &attack_bonus, &param_bonus, &stat_bonus, &hp_tp_bonus);
        attack = get_actor_attack_params(owner);
        if (attack != NULL) {
            attack->add_atp_min(attack_bonus.get_atp_min());
            attack->add_atp_max(attack_bonus.get_atp_max());
            attack->add_ata(attack_bonus.get_ata());
        }
        params = get_actor_param_block(owner);
        if (params != NULL) {
            params->values[0] += param_bonus.values[0];
            params->value_1c += param_bonus.value_1c;
            params->values[1] += param_bonus.values[1];
            params->values[2] += param_bonus.values[2];
            params->values[3] += param_bonus.values[3];
            params->values[4] += param_bonus.values[4];
            params->values[5] += param_bonus.values[5];
        }
        if (owner->get_stats() != NULL) {
            s16 excess = owner->add_stat(stat_bonus.stats.atp);
            deduct_cap_excess(item, &stat_bonus.stats.atp, excess);
            deduct_cap_excess(item, &stat_bonus.stats.mst, owner->add_mst(stat_bonus.stats.mst));
            deduct_cap_excess(item, &stat_bonus.stats.evp, owner->add_evp(stat_bonus.stats.evp));
            deduct_cap_excess(item, &stat_bonus.stats.hp, owner->add_hp(stat_bonus.stats.hp));
            deduct_cap_excess(item, &stat_bonus.stats.dfp, owner->add_dfp(stat_bonus.stats.dfp));
            deduct_cap_excess(item, &stat_bonus.stats.ata, owner->add_ata(stat_bonus.stats.ata));
            deduct_cap_excess(item, &stat_bonus.stats.lck, owner->add_lck(stat_bonus.stats.lck));
        }
        if (apply) {
            add_actor_hp_bonus(owner, hp_tp_bonus.hp);
            add_actor_tp_bonus(owner, hp_tp_bonus.tp);
            apply_owner_bonuses();
            owner->recalc_stats();
        }
    }
}

void TItemEquipBase::unequip() {
    if (owner != NULL) {
        set_mode(ITEM_MODE_OWNED);
        clear_item_flags(ITEM_FLAG_EQUIPPED | 0x20);
        remove_equip_stats(1);
        remove_equip_effects();
        on_unequip();
        if (effect_objects != NULL) {
            effect_objects->delete_children();
        }
    }
}

void TItemEquipBase::remove_equip_stats(s32 apply) {
    if (owner != NULL) {
        AttackParams *attack = get_actor_attack_params(owner);
        ActorParamBlock *params = get_actor_param_block(owner);
        player_stats *stats = owner->get_stats();
        subtract_equip_stats(attack, params, stats);
        if (apply) {
            add_actor_hp_bonus(owner, (s16)-hp_tp_bonus.hp);
            add_actor_tp_bonus(owner, (s16)-hp_tp_bonus.tp);
            remove_owner_bonuses();
            owner->recalc_stats();
            owner->clamp_hp();
            owner->clamp_tp();
        }
        reset();
    }
}

void TItemEquipBase::destroy() {
    if (get_mode() == ITEM_MODE_EQUIPPED) {
        unequip();
    }
    TItem::destroy();
}

void TItemEquipBase::reset() {
    memset(&stat_bonus, 0, sizeof(stat_bonus));
    memset(&attack_bonus, 0, sizeof(attack_bonus));
    memset(&param_bonus, 0, sizeof(param_bonus));
    memset(&hp_tp_bonus, 0, sizeof(hp_tp_bonus));
}

void TItemEquipBase::subtract_item_stat_bonus(AttackParams *attack, ActorParamBlock *params, s16 *stats) {
    EquipHpTpBonus hp_tp;
    TItemData data;
    player_stats bonus;
    copy_to_item_data(&data);
    memset(&bonus, 0, sizeof(bonus));
    memset(&hp_tp, 0, sizeof(hp_tp));
    data.apply_equip_effects(owner, attack, params, &bonus, &hp_tp);
    if (stats != NULL) {
        stats[0] -= bonus.stats.atp;
        stats[1] -= bonus.stats.mst;
        stats[2] -= bonus.stats.evp;
        stats[3] -= bonus.stats.hp;
        stats[4] -= bonus.stats.dfp;
        stats[5] -= bonus.stats.ata;
        stats[6] -= bonus.stats.lck;
    }
}

void TItemEquipBase::subtract_equip_stats(AttackParams *attack, ActorParamBlock *params, player_stats *stats) {
    if (attack != NULL) {
        attack->sub_atp_min(attack_bonus.get_atp_min());
        attack->sub_atp_max(attack_bonus.get_atp_max());
        attack->sub_ata(attack_bonus.get_ata());
    }
    if (params != NULL) {
        params->values[0] -= param_bonus.values[0];
        params->value_1c -= param_bonus.value_1c;
        params->values[1] -= param_bonus.values[1];
        params->values[2] -= param_bonus.values[2];
        params->values[3] -= param_bonus.values[3];
        params->values[4] -= param_bonus.values[4];
        params->values[5] -= param_bonus.values[5];
    }
    if (stats != NULL) {
        stats->stats.atp -= stat_bonus.stats.atp;
        stats->stats.mst -= stat_bonus.stats.mst;
        stats->stats.evp -= stat_bonus.stats.evp;
        stats->stats.hp -= stat_bonus.stats.hp;
        stats->stats.dfp -= stat_bonus.stats.dfp;
        stats->stats.ata -= stat_bonus.stats.ata;
        stats->stats.lck -= stat_bonus.stats.lck;
    }
}

void TItemEquipBase::deduct_cap_excess(s32 item, s16 *stat, s16 excess) {
    if (excess > 0) {
        *stat -= excess;
    }
}

void TItemEquipBase::set_attach_slot(s8 slot) {
    attach_slot = slot;
    set_attach_joint((s8)item_equip_attach_equip_flag_table[get_attach_slot()]);
}

void TItemEquipBase::set_attach_joint(s32 joint) {
    attach_joint = joint;
}

s32 TItemEquipBase::stop_effect(u32 started) {
    if (effect_flags.test_flags_any(started)) {
        effect_flags.clear(started);
        return 1;
    }
    return 0;
}

s32 TItemEquipBase::start_effect(u32 wanted, u32 started) {
    if (effect_flags.test_flags_any(wanted) && !effect_flags.test_flags_any(started)) {
        effect_flags.set(started);
        return 1;
    }
    return 0;
}

void TItemEquipBase::remove_equip_effects() {
    if (stop_effect(EQUIP_EFFECT_MODEL_REQUESTED)) {
        release_model();
    }
    if (stop_effect(EQUIP_EFFECT_TIMER_EVENT_STARTED)) {
        TItemTimerEvent::clear_timer_slot(get_owner_client());
    }
    if (stop_effect(EQUIP_EFFECT_STATUS_CLEANSE_STARTED)) {
        unlock_effect(get_owner_client(), ITEM_LOCK_STATUS_CLEANSE);
    }
    if (stop_effect(EQUIP_EFFECT_ATTACK_ITEM_EFFECT_STARTED)) {
        TObjPlayer *player = owner;
        if (player != NULL) {
            player->attack_state.clear_item_effect();
        }
    }
    if (stop_effect(EQUIP_EFFECT_POISON_IMMUNITY_STARTED)) {
        unlock_effect(get_owner_client(), ITEM_LOCK_POISON_IMMUNITY);
    }
    if (stop_effect(EQUIP_EFFECT_PARALYSIS_IMMUNITY_STARTED)) {
        unlock_effect(get_owner_client(), ITEM_LOCK_PARALYSIS_IMMUNITY);
    }
    if (stop_effect(EQUIP_EFFECT_SHOCK_IMMUNITY_STARTED)) {
        unlock_effect(get_owner_client(), ITEM_LOCK_SHOCK_IMMUNITY);
    }
    if (stop_effect(EQUIP_EFFECT_SLOW_IMMUNITY_STARTED)) {
        unlock_effect(get_owner_client(), ITEM_LOCK_SLOW_IMMUNITY);
    }
    if (stop_effect(EQUIP_EFFECT_CONFUSION_IMMUNITY_STARTED)) {
        unlock_effect(get_owner_client(), ITEM_LOCK_CONFUSION_IMMUNITY);
    }
    if (stop_effect(EQUIP_EFFECT_FREEZE_IMMUNITY_STARTED)) {
        unlock_effect(get_owner_client(), ITEM_LOCK_FREEZE_IMMUNITY);
    }
}

void TItemEquipBase::apply_equip_effects() {
    if (start_effect(EQUIP_EFFECT_TIMER_EVENT, EQUIP_EFFECT_TIMER_EVENT_STARTED)) {
        TItemTimerEvent::start_event_by_index(get_owner_client());
    }
    if (start_effect(EQUIP_EFFECT_STATUS_CLEANSE, EQUIP_EFFECT_STATUS_CLEANSE_STARTED)) {
        lock_effect(get_owner_client(), ITEM_LOCK_STATUS_CLEANSE);
    }
    if (start_effect(EQUIP_EFFECT_ATTACK_ITEM_EFFECT, EQUIP_EFFECT_ATTACK_ITEM_EFFECT_STARTED)) {
        owner->attack_state.set_item_effect();
    }
    if (start_effect(EQUIP_EFFECT_POISON_IMMUNITY, EQUIP_EFFECT_POISON_IMMUNITY_STARTED)) {
        lock_effect(get_owner_client(), ITEM_LOCK_POISON_IMMUNITY);
    }
    if (start_effect(EQUIP_EFFECT_PARALYSIS_IMMUNITY, EQUIP_EFFECT_PARALYSIS_IMMUNITY_STARTED)) {
        lock_effect(get_owner_client(), ITEM_LOCK_PARALYSIS_IMMUNITY);
    }
    if (start_effect(EQUIP_EFFECT_SHOCK_IMMUNITY, EQUIP_EFFECT_SHOCK_IMMUNITY_STARTED)) {
        lock_effect(get_owner_client(), ITEM_LOCK_SHOCK_IMMUNITY);
    }
    if (start_effect(EQUIP_EFFECT_SLOW_IMMUNITY, EQUIP_EFFECT_SLOW_IMMUNITY_STARTED)) {
        lock_effect(get_owner_client(), ITEM_LOCK_SLOW_IMMUNITY);
    }
    if (start_effect(EQUIP_EFFECT_CONFUSION_IMMUNITY, EQUIP_EFFECT_CONFUSION_IMMUNITY_STARTED)) {
        lock_effect(get_owner_client(), ITEM_LOCK_CONFUSION_IMMUNITY);
    }
    if (start_effect(EQUIP_EFFECT_FREEZE_IMMUNITY, EQUIP_EFFECT_FREEZE_IMMUNITY_STARTED)) {
        lock_effect(get_owner_client(), ITEM_LOCK_FREEZE_IMMUNITY);
    }
}

void TItemEquipBase::on_equip() {}

void TItemEquipBase::on_unequip() {}

void TItemEquipBase::apply_owner_bonuses() {}

void TItemEquipBase::remove_owner_bonuses() {}

void TItemEquipBase::register_technique_boosts(const TechniqueBoostParam *params) {
    s32 first;
    const TechniqueBoostParam *param;
    s32 i;

    if (params == NULL) {
        return;
    }
    first = (get_item_type() != ITEM_TYPE_WEAPON) ? 3 : 0;
    param = params;
    i = 0;
    do {
        TechniqueBoost boost;
        boost.technique = param->technique;
        boost.flags = param->flags;
        boost.amount = param->amount;
        set_technique_boost(&boost, get_owner_client(), first + i);
        i++;
        param++;
    } while (i != 3);
}

void TItemEquipBase::clear_technique_boosts() {
    s32 first = (get_item_type() != ITEM_TYPE_WEAPON) ? 3 : 0;
    TechniqueBoost boost;
    s32 i = 0;
    do {
        set_technique_boost(&boost, get_owner_client(), first + i);
        i++;
    } while (i != 3);
}

void TItemEquipBase::bind_loaded_resources() {
    ItemModelResource *resource;
    if (item_model == NULL) {
        s16 id = model_resource_id;
        if ((id != -1) && (TItemLoad::has_resource_id(id) == 1)) {
            resource = TItemLoad::find_node_by_id(model_resource_id);
            if (resource != NULL) {
                item_model = resource->models[0];
                second_model = resource->models[1];
                texlist = resource->texlist;
                model_motion = resource->motion;
                model_data[0] = resource->models[2];
                model_data[1] = resource->models[3];
                on_model_loaded();
            }
        }
    }
}

void TItemEquipBase::on_model_loaded() {}

s8 TItemEquipBase::get_attach_slot() {
    return attach_slot;
}

s8 TItemEquipBase::get_attach_joint() {
    return attach_joint;
}

EquipHpTpBonus *TItemEquipBase::get_stat_bonus_ptr() {
    return &hp_tp_bonus;
}

void play_target_impact_effect(TObject *layer, TItemEquipBase *weapon, u16 actor_id, s32 collider) {
    Vec pos;
    TObjAction *target = resolve_hittable_target(actor_id, collider);
    if (target != NULL) {
        VecCopy(&pos, &target->position);
        pos.y = target->body_center.y;
    }
    spawn_particle_effect(&pos, 69);
}
