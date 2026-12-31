#ifndef PSO_ITEM_TITEMEQUIPBASE_H
#define PSO_ITEM_TITEMEQUIPBASE_H

#include "types.h"
#include "pso/item/TItem.h"
#include "pso/item/TItemData.h"
#include "pso/system/data/FlagWord.h"
#include "pso/player/PlayerAttackParams.h"

class TItemHeapObject;
struct TechniqueBoostParam;

// effect_flags bits (equip_effect_flag): each equip effect has a "wanted" bit and, one above it,
// a "started" bit (start_effect / stop_effect); bit 0 records that the
// equipped model was requested. The effects are named after what
// apply_equip_effects starts for them.
typedef enum {
    EQUIP_EFFECT_MODEL_REQUESTED = 0x1,
    // The trap vision lock TItemObjTrapVision takes (TItemTimerEvent::start_event_by_index).
    EQUIP_EFFECT_TIMER_EVENT = 0x2,
    EQUIP_EFFECT_TIMER_EVENT_STARTED = 0x4,
    // 0x8 and 0x80-0x20000 hold StatusImmunityLocks effects 0-6 (lock_effect).
    EQUIP_EFFECT_STATUS_CLEANSE = 0x8,
    EQUIP_EFFECT_STATUS_CLEANSE_STARTED = 0x10,
    EQUIP_EFFECT_ATTACK_ITEM_EFFECT = 0x20, // PlayerAttackController::set_item_effect
    EQUIP_EFFECT_ATTACK_ITEM_EFFECT_STARTED = 0x40,
    EQUIP_EFFECT_POISON_IMMUNITY = 0x80,
    EQUIP_EFFECT_POISON_IMMUNITY_STARTED = 0x100,
    EQUIP_EFFECT_PARALYSIS_IMMUNITY = 0x200,
    EQUIP_EFFECT_PARALYSIS_IMMUNITY_STARTED = 0x400,
    EQUIP_EFFECT_SHOCK_IMMUNITY = 0x800,
    EQUIP_EFFECT_SHOCK_IMMUNITY_STARTED = 0x1000,
    EQUIP_EFFECT_SLOW_IMMUNITY = 0x2000,
    EQUIP_EFFECT_SLOW_IMMUNITY_STARTED = 0x4000,
    EQUIP_EFFECT_CONFUSION_IMMUNITY = 0x8000,
    EQUIP_EFFECT_CONFUSION_IMMUNITY_STARTED = 0x10000,
    EQUIP_EFFECT_FREEZE_IMMUNITY = 0x20000,
    EQUIP_EFFECT_FREEZE_IMMUNITY_STARTED = 0x40000,
} equip_effect_flag;

// The base of every item that can be equipped: weapons, armor, shields,
// units and mags. It keeps the stat bonuses the item gives its owner and the
// model drawn on the owner while equipped.
struct TItemEquipBase : public TItem {
    TItemEquipBase(TObject *parent, TItemData *item);
    virtual ~TItemEquipBase();
    virtual void set_attach_slot(s8 slot);
    virtual void equip();
    virtual void unequip();
    virtual void add_equip_stats(s32 apply);
    virtual void remove_equip_stats(s32 apply);
    virtual void subtract_item_stat_bonus(AttackParams *attack, ActorParamBlock *params, s16 *stats);
    virtual void subtract_equip_stats(AttackParams *attack, ActorParamBlock *params, player_stats *stats);
    virtual void destroy();
    virtual s8 get_attach_slot();
    // The last step of equip() / of unequip() (armor and units start and
    // stop their effect objects, shields and weapons clear technique boosts).
    virtual void on_equip();
    virtual void on_unequip();
    // equip() asks once for the model drawn on the owner (request_model_load).
    virtual void request_equipped_model();
    virtual void release_model();
    // add_equip_stats / remove_equip_stats: what a class adds to its owner
    // beyond the stat blocks (unit technique levels, weapon attributes).
    virtual void apply_owner_bonuses();
    virtual void remove_owner_bonuses();
    // bind_loaded_resources bound the loaded model.
    virtual void on_model_loaded();

    void refresh_owner_stats();
    void request_model_load(u8 group);
    EquipHpTpBonus *get_stat_bonus_ptr();
    s8 get_attach_joint();
    void bind_loaded_resources();
    void clear_technique_boosts();
    void register_technique_boosts(const TechniqueBoostParam *params);
    void apply_equip_effects();
    void remove_equip_effects();
    s32 start_effect(u32 wanted, u32 started);
    s32 stop_effect(u32 started);
    void set_attach_joint(s32 joint);
    static void deduct_cap_excess(TItem *item, s16 *stat, s16 excess);
    void reset();
    void request_item_model();

    // What the item adds to its owner's stats: apply_equip_effects fills it and
    // add_equip_stats hands each stat to TObjPlayer::add_<stat>.
    player_stats stat_bonus;
    AttackParams attack_bonus;
    ActorParamBlock param_bonus;
    EquipHpTpBonus hp_tp_bonus;
    u8 attach_slot;
    u8 attach_joint;                 // the owner joint the model hangs from
    s16 model_resource_id;           // TItemLoad resource, -1 while none
    TItemHeapObject *effect_objects; // parent of the objects the equip effects create
    FlagWord effect_flags;
    NJS_MOTION *model_motion; // drawn with draw_model_motion
    NJS_OBJECT *model_data[2];
    NJS_OBJECT *second_model;
};

LAYOUT_ASSERT(TItemEquipBaseFlagsOffset, offsetof(TItemEquipBase, effect_flags) == 0x178);
LAYOUT_ASSERT(TItemEquipBase_size, sizeof(TItemEquipBase) == 0x18C);

// A weapon's hit callback: a small burst at the target hit.
void play_target_impact_effect(TObject *layer, TItemEquipBase *weapon, u16 actor_id, s32 collider);

#endif
