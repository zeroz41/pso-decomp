#ifndef PSO_ITEM_ARMOR_TITEMPROUNIT_H
#define PSO_ITEM_ARMOR_TITEMPROUNIT_H

#include "types.h"
#include "pso/item/TItemEquipBase.h"
#include "pso/item/item_pmt.h"
#include "pso/technique/TechniqueId.h"

struct TItem;
struct TItemData;

// UnitPmtEntry::stat: what a unit gives, named after what
// TItemData::apply_unit_stat_bonus adds (0-14), the timer event
// TItemProUnit::on_equip starts (15-17), and what
// TItemProUnit::apply_unit_effect_flags sets (18-27).
typedef enum {
    UNIT_EFFECT_ATP = 0,
    UNIT_EFFECT_MST = 1,
    UNIT_EFFECT_ATA = 2,
    UNIT_EFFECT_EVP = 3,
    UNIT_EFFECT_HP = 4,
    UNIT_EFFECT_TP = 5,
    UNIT_EFFECT_DFP = 6,
    UNIT_EFFECT_LCK = 7,
    UNIT_EFFECT_ALL_STATS = 8,
    UNIT_EFFECT_EFR = 9,
    UNIT_EFFECT_EIC = 10,
    UNIT_EFFECT_ETH = 11,
    UNIT_EFFECT_ELT = 12,
    UNIT_EFFECT_EDK = 13,
    UNIT_EFFECT_ALL_RESISTS = 14,
    UNIT_EFFECT_HP_REGEN = 15,
    UNIT_EFFECT_TP_REGEN = 16,
    UNIT_EFFECT_PB_CHARGE = 17,
    UNIT_EFFECT_TECHNIQUE_LEVELS = 18,
    UNIT_EFFECT_EVP_SCALE = 19,
    UNIT_EFFECT_STATUS_CLEANSE = 20,
    UNIT_EFFECT_TIMER_EVENT = 21,
    UNIT_EFFECT_POISON_IMMUNITY = 22,
    UNIT_EFFECT_PARALYSIS_IMMUNITY = 23,
    UNIT_EFFECT_SHOCK_IMMUNITY = 24,
    UNIT_EFFECT_SLOW_IMMUNITY = 25,
    UNIT_EFFECT_CONFUSION_IMMUNITY = 26,
    UNIT_EFFECT_FREEZE_IMMUNITY = 27,
} unit_effect_id;

// An equipped unit: a stat effect from its ItemPMT record, a +/- modifier
// kept in the item data, and the technique levels it adds to its owner.
struct TItemProUnit : public TItemEquipBase {
    TItemProUnit(TObject *parent, TItemData *item);
    virtual ~TItemProUnit();
    virtual void update_owned();
    virtual void update_equipped();
    virtual void write_item_data(TItemData *data);
    virtual void on_equip();
    virtual void on_unequip();
    virtual void apply_owner_bonuses();
    virtual void remove_owner_bonuses();

    // Copies what an item of this class keeps when it is replaced by a new
    // item code (replace_item_with_new_code) into the new item's data.
    static void carry_over_stats(TItemData *data, TItem *item);
    // The unit entry of construct_item's table: NULL without data.
    static TItem *create(TItemData *item);
    // The unit entries of the item class load/unload table (nothing to do).
    static void free();
    static void load_data();
    // Sets what the unit's stat effect asks for: the technique bonus, the
    // EVP scale or an effect_flags bit.
    void apply_unit_effect_flags();

    s16 effect_type;     // UnitPmtEntry::stat
    s16 effect_amount;   // UnitPmtEntry::stat_amount
    s16 technique_bonus; // added to each technique level while equipped
    // What apply_owner_bonuses really added.
    s16 technique_added[TECHNIQUE_COUNT];
    f32 evp_scale;      // the owner's PlayerAttackController::evp_scale floor
    s16 modifier;       // the item data's unit modifier
    s16 modifier_limit; // twice UnitPmtEntry::modifier_amount
};

LAYOUT_ASSERT(TItemProUnit_size, sizeof(TItemProUnit) == 0x1C0);
LAYOUT_ASSERT(TItemProUnitModifierOffset, offsetof(TItemProUnit, modifier) == 0x1BC);

#endif
