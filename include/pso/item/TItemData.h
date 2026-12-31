#ifndef PSO_ITEM_TITEMDATA_H
#define PSO_ITEM_TITEMDATA_H

#include "types.h"
#include "ByteOrder.h"
#include "pso/item/ItemType.h"
#include "pso/item/WeaponAttribute.h"
#include "pso/item/item_pmt.h"
#include "pso/player/PlayerStats.h"

struct ObjectSetData;
struct AttackParams;
struct ActorParamBlock;
struct TObjPlayer;
struct MagStats;

// What an equipped item adds to its owner's HP and TP maxima
// (add_actor_hp_bonus / add_actor_tp_bonus).
struct EquipHpTpBonus {
    s16 hp;
    s16 tp;
};

// What a ring shield (shield indices 0x53-0x82: the blue, green, yellow, purple, white and black rings, eight of
// each) adds per nearby player with the same shield (TItemData::apply_custom_shield_bonus); the shield's place in
// its colour's eight picks it.
enum ring_shield_bonus {
    RING_SHIELD_BONUS_NONE = 0,
    RING_SHIELD_BONUS_DFP = 1,
    RING_SHIELD_BONUS_EVP = 2,
    RING_SHIELD_BONUS_LCK = 3,
    RING_SHIELD_BONUS_ATA = 4,
    RING_SHIELD_BONUS_ATP = 5,
    RING_SHIELD_BONUS_MST = 6,
    RING_SHIELD_BONUS_RESISTANCES = 7,
    RING_SHIELD_BONUS_COUNT = 8,
};

struct TItemData {
    int isValidGroundDrop();
    void init();
    // Makes this item a meseta drop of `amount`.
    void init_meseta(s32 amount);
    void bswap();
    s32 is_usable();
    s32 lookup_item_def();
    s32 is_wrapped();
    s32 is_rare_item();
    s32 is_custom_name_srank();
    s32 is_frame();
    s32 is_unit();
    // Packs a mag's MagStats into its item data, and unpacks them.
    void serialize_mag(const MagStats *mag);
    void deserialize_mag(MagStats *mag);

    union {
        u8 data_u8[12];
        s8 data_s8[12];
        u8 data_u8_pair[6][2];
        u16 data_u16[6];
        s16 data_s16[6];
        u32 data_u32[3];

        // A weapon's three special attributes follow its first six bytes.
        struct WeaponData {
            u8 bytes[6];
            WeaponAttribute attributes[3];
        } weapon;
    } data1;

    u32 id;

    union {
        u8 data_u8[4];
        u16 data_u16[2];
        u32 data_u32;
        s32 price;  // a shop stock item's price
        s32 meseta; // a meseta item's amount

        // A mag's synchro, IQ, photon blast flags and color live in the word's bytes, synchro in the top one.
        struct MagBytes {
#if PSO_LITTLE_ENDIAN
            u8 color;
            u8 photon_blast_flags;
            u8 iq;
            u8 synchro;
#else
            u8 synchro;
            u8 iq;
            u8 photon_blast_flags;
            u8 color;
#endif
        } mag;
    } data2;

    // A letter's index in the alphabet (1 for 'a' or 'A'), 0 for anything else,
    // and back to its capital.
    s8 char_to_letter_index(s8 c);
    s8 letter_index_to_char(s8 index);
    void copy_from(TItemData *src);
    // Empty in this build: an item received from the network is converted
    // from the sender's version (0: DC v1, 2: v2 and later) and decoded, and
    // one sent is encoded.
    void convert_from_version(s32 version);
    // 2 draws the item name in the window's alternate style; always 0 here.
    s32 get_name_style();
    void decode_from_network();
    void encode_for_network();
    // A weapon's highest grind (its WeaponParams::max_grind).
    u8 get_max_grind();
    void register_drop();
    static void register_item_drop(TItemData *item);
    s32 get_max_stack_size();
    // A tool's stack count (data1 byte 5); 1 for an item that does not stack.
    s32 get_stack_count();
    void set_stack_count(u8 count);
    void set_unit_modifier(s16 modifier);
    // The item's byte-swapped data1 s16 3 (a unit's modifier).
    static s16 get_unit_modifier(TItemData *item);
    // The byte-swapped data1 s16s 3 and 4 (an armor's or shield's DFP and EVP bonus),
    // returned as a full word: the stat contribution code adds the word as it is,
    // and the callers that want the s16 narrow it themselves.
    static s32 get_dfp_bonus(TItemData *item);
    static s32 get_evp_bonus(TItemData *item);
    void set_evp_bonus(s16 evp_bonus);
    void set_dfp_bonus(s16 dfp_bonus);
    s16 get_technique_level();
    s32 has_bonus_stats();
    void bswap_fields();
    f32 get_shield_set_multiplier(TObjPlayer *player);
    f32 get_armor_set_multiplier(TObjPlayer *player);
    f32 get_weapon_set_multiplier(TObjPlayer *player);
    // Adds what this item gives `owner` (the local player for 0) when
    // equipped; each item kind's part takes the same arguments.
    void apply_equip_effects(TObjPlayer *owner, AttackParams *attack, ActorParamBlock *params, player_stats *stats,
                             EquipHpTpBonus *hp_tp);
    void apply_custom_shield_bonus(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params,
                                   player_stats *stats, EquipHpTpBonus *hp_tp);
    void apply_bonuses(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params, player_stats *stats,
                       EquipHpTpBonus *hp_tp);
    void apply_unit_stat_bonus(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params, player_stats *stats,
                               EquipHpTpBonus *hp_tp);
    void add_shield_stat_contribution(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params,
                                      player_stats *stats, EquipHpTpBonus *hp_tp);
    void add_armor_stat_contribution(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params,
                                     player_stats *stats, EquipHpTpBonus *hp_tp);
    f32 calc_clock_bonus(TObjPlayer *player);
    const char *calc_buy_price();
    void format_item_name(char *buf);
    int calc_display_grade();
    s32 get_base_rarity();
    s32 check_item_flags();
    void clear_unidentified_flag();
    static s32 is_item_usable(TObjPlayer *player, TItemData *item);
    void set_present_color(s8 color);
    s32 get_type_nibble();
    void add_weapon_stat_bonuses(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params, player_stats *stats,
                                 EquipHpTpBonus *hp_tp);
    void set_wrapped();
    void set_packed_value(u16 kill_count);
    void unpack_from_item(ObjectSetData *set);
    void pack_three_colors(const char *in);
    u32 calc_action_flags(s32 mask, TObjPlayer *player);
    s32 calc_price();
    // calc_price, or 0 without an item.
    u16 get_packed_value();
    void decode_packed_name_chars(s8 *out);
    void add_mag_stat_bonuses(TObjPlayer *player, AttackParams *attack, ActorParamBlock *params, player_stats *stats,
                              EquipHpTpBonus *hp_tp);
    f32 get_set_bonus_multiplier(TObjPlayer *player);
    void init_srank_weapon_item(const char *name, u8 group);
};

// The ItemPMT record for an item's type bytes, NULL for none.
void *lookup_item_pmt_record(u8 *item);
// The help text of an item: its description, with a unit's modifier or a tool's count filled in.
const char *format_item_description(TItemData *item);
// The inventory icon of an item: 1-3 by weapon class for a weapon, 0 otherwise.
s32 get_item_icon_index(const TItemData *item);

#include <stddef.h>
LAYOUT_ASSERT(ItemDataSize, sizeof(TItemData) == 0x14);
LAYOUT_ASSERT(ItemDataIDOffset, offsetof(TItemData, id) == 0xC);
LAYOUT_ASSERT(ItemDataExtensionOffset, offsetof(TItemData, data2) == 0x10);

// get_item_icon_index copies the table whole.
struct ItemIconIndexTable {
    s32 w[19];
};

inline s32 TItemData::is_unit() {
    return data1.data_u8[0] == ITEM_TYPE_ARMOR && data1.data_u8[1] == ARMOR_GROUP_UNIT;
}

#endif
