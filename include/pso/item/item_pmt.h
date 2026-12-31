#ifndef PSO_ITEM_ITEM_PMT_H
#define PSO_ITEM_ITEM_PMT_H

#include "types.h"
#include "pso/technique/TechniqueBoost.h"
#include "pso/player/PlayerClassFlags.h"
#include "pso/item/ItemType.h"

struct TObjPlayer;
class TObjAction;
struct TItem;
struct TItemData;
struct WeaponColorDescriptor;

// What the item sound players read: the item's group and index, the player
// using it and, for a hit, what it hit and which of its colliders.
struct ItemSoundRequest {
    u8 group;
    u8 index;
    u8 pad_2[2];
    TObjPlayer *player;
    s32 unused;
    TObjAction *target;
    s32 collider;

    void clear();
};

void play_shield_sound_cue(ItemSoundRequest *cue);
void play_weapon_hit_sound(ItemSoundRequest *request);
void play_weapon_owner_sounds(ItemSoundRequest *request);

void free_item_pmt(void);
void load_item_pmt(void);
void load_items(void);
void unload_items(void);

void find_tool_pmt_base_id(s32 item_id, u8 *item_code);
f32 get_item_price_coefficient(u8 type, u8 sub);
// The star count of weapon special `special` (0: none or unidentified).
s32 get_weapon_special_star_count(u8 special);
s32 get_item_star_count(s32 id);
u8 get_weapon_class_motion_type(u8 group);
u8 roll_weapon_special_for_stars(u8 stars);

// ItemStatBoost::stat: what a weapon's or an armor's stat boost does, named
// after what TItemData::apply_bonuses adds (1-8) or subtracts (9-16).
enum item_stat_boost_id {
    ITEM_STAT_BOOST_ATP = 1,
    ITEM_STAT_BOOST_ATA = 2,
    ITEM_STAT_BOOST_EVP = 3,
    ITEM_STAT_BOOST_DFP = 4,
    ITEM_STAT_BOOST_MST = 5,
    ITEM_STAT_BOOST_HP = 6,
    ITEM_STAT_BOOST_LCK = 7,
    ITEM_STAT_BOOST_ALL = 8,
    ITEM_STAT_LOWER_ATP = 9,
    ITEM_STAT_LOWER_ATA = 10,
    ITEM_STAT_LOWER_EVP = 11,
    ITEM_STAT_LOWER_DFP = 12,
    ITEM_STAT_LOWER_MST = 13,
    ITEM_STAT_LOWER_HP = 14,
    ITEM_STAT_LOWER_LCK = 15,
    ITEM_STAT_LOWER_ALL = 16,
};

// A weapon's or armor's stat boost (ItemPmt::stat_boosts): the stat it
// changes and by how much.
struct ItemStatBoost {
    u8 stat; // item_stat_boost_id
    u8 pad_1;
    s16 amount;
    u8 pad_4[2];
};

ItemStatBoost *get_item_stat_boost_record(s32 item_type, s32 group, s32 index);
s8 *get_mag_feed_result(s32 feed_table, s32 food_id);
u8 get_technique_learn_limit(s8 char_class, u8 technique);
void get_weapon_special_type_amount(u8 x, s16 *a, s16 *b);
s32 is_unsealable_item(TItemData *item);
u32 roll_item_channel_below(u32 count, s32 channel);

// One row of the item combination table: using use_item while equipped_item
// is equipped turns it into result_item; 0xFF fields match anything.
struct ItemCombination {
    u8 use_item[3];
    u8 equipped_item[3];
    u8 result_item[3];
    u8 mag_level;
    u8 grind;
    u8 level;
    u8 section_id;
    u8 pad_D[3];
};

ItemCombination *find_item_combination_recipe(u8 *id, TItem *item);

// The start every ItemPMT record shares (lookup_item_pmt_record): its id and
// the ItemModel.afs / ItemTexture.afs file indices of the item's model.
struct ItemPmtHeader {
    u32 id;
    s16 model;
    s16 texture;
};

// WeaponParams::flags.
enum weapon_param_flag {
    WEAPON_PARAM_ATTACK_ITEM_EFFECT = 0x1, // sets EQUIP_EFFECT_ATTACK_ITEM_EFFECT
    WEAPON_PARAM_RUMBLE = 0x2,             // sets WEAPON_FLAG_RUMBLE
    WEAPON_PARAM_SPECIAL_RUMBLE = 0x4,     // sets WEAPON_FLAG_SPECIAL_RUMBLE
    WEAPON_PARAM_NO_ATTRIBUTES = 0x8,      // update_owned drops the attributes; apply_owner_bonuses applies none
};

// A weapon's item parameter record (lookup_item_pmt_record).
struct WeaponParams {
    ItemPmtHeader header;
    u16 class_flags; // equip_class_flag bits: the classes that can equip it
    u16 atp_min;
    u16 atp_max;
    u16 atp_required; // the ATP, MST and ATA a player needs to equip it
    u16 mst_required;
    u16 ata_required;
    u16 mst; // MST the equipped weapon adds
    u8 max_grind;
    u8 photon_color;    // signed; -1: no photon colour
    u8 special;         // the weapon's fixed special, 0 for none
    u8 ata;             // ATA the equipped weapon adds
    u8 stat_boost;      // get_item_stat_boost_record's index
    u8 gun_point_joint; // where shots start
    u8 trail_joints[4]; // start and end joints of trails 0 and 1
    u8 color_node;      // model node drawn in the photon colour
    u8 effect_nodes[3]; // model nodes apply_weapon_node_material draws with the effect render
    u8 pad_24[0x26 - 0x24];
    u8 technique_boost; // get_shield_pmt_entry index of the technique boosts
    u8 flags;           // weapon_param_flag bits
};

// ArmorPmtEntry::model_type, named after what TItemProArmor::create and
// apply_armor_effect_flags do with it.
enum armor_model_type {
    ARMOR_MODEL_PLAIN = 0,
    ARMOR_MODEL_REFRESH_STATS = 1, // ARMOR_FLAG_REFRESH_STATS
    ARMOR_MODEL_PARTICLE = 2,      // a TItemProArmorParticle
};

// An armor's ItemPMT record (lookup_item_pmt_record), the fields
// TItemProArmor reads.
struct ArmorPmtEntry {
    ItemPmtHeader header;
    s16 dfp; // scaled by the set bonus and the clock bonus
    s16 evp;
    u8 block_particle;
    s8 block_effect;
    u16 class_flags;   // equip_class_flag bits: the classes that can equip it
    u8 required_level; // calc_price: (required_level + 1) * slots price
    s8 efr;            // the resistances the armor adds
    s8 eth;
    s8 eic;
    s8 edk;
    s8 elt;
    u8 dfp_range;  // the largest DFP bonus the item keeps
    u8 evp_range;  // the largest EVP bonus the item keeps
    u8 stat_boost; // get_item_stat_boost_record's index
    u8 pad_19;
    u8 model_type; // armor_model_type
};

// A shield's ItemPMT record (lookup_item_pmt_record), the fields
// TItemProShield reads.
struct ShieldPmtEntry {
    ItemPmtHeader header;
    s16 dfp;
    s16 evp; // scaled by the set bonus and the clock bonus
    u8 pad_c;
    s8 block_effect; // index into TItemProShield::shield_table
    u8 pad_e[0x3];
    s8 efr; // the resistances the shield adds
    s8 eth;
    s8 eic;
    s8 edk;
    s8 elt;
    u8 evp_range;       // the largest EVP bonus the item keeps
    u8 dfp_range;       // the largest DFP bonus the item keeps
    u8 stat_boost;      // get_item_stat_boost_record's index
    u8 technique_boost; // get_shield_pmt_entry's index
    u8 model_type;      // 1 refreshes the owner's stats, 3 draws two models
};

// The armors' and the shields' lists hold records of one size, and keep the
// stat-boost index at the same place.
union ArmorPmtRecord {
    ArmorPmtEntry armor;
    ShieldPmtEntry shield;
};

// A unit's ItemPMT record (lookup_item_pmt_record): the effect it gives and
// how far its +/- modifier may go.
struct UnitPmtEntry {
    u32 id;
    u16 type;
    u16 skin;
    s16 stat; // unit_effect_id
    s16 stat_amount;
    s16 modifier_amount;
};

// A tool's ItemPMT entry (lookup_item_pmt_record).
struct ItemToolPmt {
    s32 id;
    s16 type; // ground model - 4, 0 for the default one
    s16 skin;
    u16 amount; // what using it gives (HP restored, grinds added, ...)
    s16 technique;
    s32 cost;
    u32 flags; // bit 0: used up when used (ITEM_FLAG_CONSUMABLE)
};

// A mag's ItemPMT record (get_pmt_record by item group).
struct MagPmtRecord {
    ItemPmtHeader header;
    s16 feed_table;
    u8 photon_blast; // the blast its form adds
    u8 activation_rate;
    u8 trigger_actions[4]; // TItemMag::trigger_actions
    u8 trigger_modes[4];
    u16 class_flags; // equip_class_flag bits: the classes that can equip it
};

LAYOUT_ASSERT(WeaponParams_size, sizeof(WeaponParams) == 0x28);
LAYOUT_ASSERT(ArmorPmtRecord_size, sizeof(ArmorPmtRecord) == 0x1C);
LAYOUT_ASSERT(UnitPmtEntry_size, sizeof(UnitPmtEntry) == 0x10);
LAYOUT_ASSERT(ItemToolPmt_size, sizeof(ItemToolPmt) == 0x14);
LAYOUT_ASSERT(MagPmtRecord_size, sizeof(MagPmtRecord) == 0x18);

// The item parameter table's lists: a count and that many records.
struct ItemPmtWeaponList {
    s32 count;
    WeaponParams *records;
};

// ItemPmt::armors[0] lists the armors, armors[1] the shields.
struct ItemPmtArmorList {
    s32 count;
    ArmorPmtRecord *records;
};

struct ItemPmtUnitList {
    s32 count;
    UnitPmtEntry *records;
};

struct ItemPmtToolList {
    s32 count;
    ItemToolPmt *records;
};

struct ItemPmtMagList {
    s32 count;
    MagPmtRecord *records;
};

// Item codes (type, group, index) that is_unsealable_item accepts.
struct ItemPmtCode {
    u8 code[3];
    u8 pad_3;
};

struct ItemPmtCodeList {
    s32 count;
    ItemPmtCode *codes;
};

struct ItemCombinationList {
    s32 count;
    ItemCombination *recipes;
};

// A weapon's lock-on cursor: how far it reaches past the cone's apex, the
// cone's angles and how many targets it locks at once.
struct WeaponRangeRecord {
    f32 reach;
    f32 apex_offset;
    s32 horizontal_angle;
    s32 vertical_angle;
    s32 max_targets;
};

// The per-group range records, then the special ones the rules pick.
struct WeaponRangeTable {
    WeaponRangeRecord groups[WEAPON_GROUP_COUNT];
    WeaponRangeRecord specials[6];
};

// Picks the special range record for a weapon group and index (0xFF: any)
// in a mode (1: always, 0: only for PLAYER_ATTACK_KIND_SPECIAL when the weapon asks for it).
struct WeaponRangeRule {
    u8 group;
    u8 index;
    u8 record;
    u8 mode;
};

struct WeaponRangeRuleList {
    s32 count;
    WeaponRangeRule *rules;
};

// What a random item can turn into: item codes with their weights out of 256.
struct ItemChoice {
    u8 code[3];
    u8 weight;
};

struct ItemChoiceList {
    s32 count;
    ItemChoice *choices;
};

struct ItemChoiceListTable {
    s32 count;
    ItemChoiceList *lists;
};

// get_weapon_special_type_amount's pair for one weapon special.
struct WeaponSpecialParam {
    s16 type;
    s16 amount;
};

// A sound effect and its pitch request (0: none).
struct ItemSoundCue {
    s32 key;
    s32 pitch;
};

// The sounds a weapon group plays for its owner and on what it hits.
struct WeaponSoundSet {
    ItemSoundCue owner[2];
    ItemSoundCue target[2];
};

// Replaces a hit sound by the target's type or class.
struct ItemSoundRemap {
    s32 key;
    s32 *by_target_type;
    s32 *by_class;
};

struct ItemSoundRemapList {
    s32 count;
    ItemSoundRemap *entries;
};

// The root of ItemPMT.prs; field names follow the functions that read them.
// units and mags are inferred from the item type order (weapon, armor,
// unit, tool, mag) of the first five lists.
struct ItemPmt {
    ItemPmtWeaponList *weapons; // per weapon group, 170 of them
    ItemPmtArmorList *armors;   // armors, shields
    ItemPmtUnitList *units;
    ItemPmtToolList *tools; // per tool group, 24 of them
    ItemPmtMagList *mags;
    u8 *weapon_motion_types;              // per weapon group
    WeaponColorDescriptor *photon_colors; // 20 of them
    WeaponRangeTable *weapon_ranges;
    f32 *weapon_price_coefficients; // per weapon group
    f32 *price_coefficients;        // armor, shield, unit, mag
    s8 **mag_feed_tables;           // 8 tables of 8-byte results
    u8 *star_counts;                // from item id 0x94
    WeaponSpecialParam *weapon_specials;
    WeaponSoundSet *weapon_sounds; // per weapon group
    ItemStatBoost *stat_boosts;
    s32 *shield_sounds;                       // a sound and its pitch request per shield index
    u8 (*technique_limits)[CHAR_CLASS_COUNT]; // per technique, per character class
    ItemCombinationList *combinations;
    ItemSoundRemapList *sound_remaps;
    TechniqueBoostParam (*technique_boosts)[3]; // per get_shield_pmt_entry index
    ItemChoiceListTable *random_items;          // per random item index
    ItemPmtCodeList *unsealable_items;
    WeaponRangeRuleList *weapon_range_rules;
};

extern ItemPmt *item_pmt_tbl;

WeaponRangeRecord *get_weapon_range_record(TItem *item, s16 attack_kind);
ItemChoiceList *get_item_pmt_entry(u8 index);
TechniqueBoostParam *get_shield_pmt_entry(u8 index);
f32 get_drop_random_float(u32 channel);
void drop_item_from_slot(s32 rt_index, s32 slot, TItemData *item);
void drop_item(s32 slot, TItemData *item);
void drop_meseta_from_slot(s32 slot, TItemData *item);
const char *get_item_by_slot_flag(u8 flags);
MagPmtRecord *get_pmt_record(int i);
ArmorPmtRecord *get_armor_pmt_record(int type, int id);
WeaponParams *get_item_pmt_record(int type, int id);
ItemToolPmt *get_pmt_record_by_type_id(int type, int id);
UnitPmtEntry *get_pmt_record_by_index(int i);

struct WeaponColorDescriptor;

WeaponColorDescriptor *get_photon_color_record(int i);

#endif
