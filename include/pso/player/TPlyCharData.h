#ifndef PSO_PLAYER_TPLYCHARDATA_H
#define PSO_PLAYER_TPLYCHARDATA_H

#include <stddef.h>
#include "types.h"
#include "pso/macros.h"
#include "pso/network/protocol/protocol.h"
#include "pso/player/TPlyInventory.h"
#include "pso/player/TPlyDispData.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/player/PlayerTechniqueStateLevels.h"

class TObjPlayer;

class TPlyCharData {
public:
    TPlyCharData();
    ~TPlyCharData();
    void bswap();
    void some_stub() {};

public:
    u8 m_num_items;
    u8 m_hp_materials_used;
    u8 m_tp_materials_used;
    u8 m_language;
    TPlyInventoryItem m_items[30];
    player_stats m_stats;
    disp_data_part2 m_disp_part2;
    TPlyDispConfig m_config;
    u8 m_tech_levels[20];

public:
    TPlyInventoryItem *get_items();
    TPlyInventoryItem *get_item(s32 index);
    u8 get_item_count();
    TItemData *get_item_data(s32 index);
    void clear_item(s32 index);
    // Clears the equipped flag of every unit.
    void unequip_units();
    // Puts item in a freed slot at the end; 0 when all 30 slots are used.
    s32 append_item(TItemData *item);
    void init_inventory_items();
    void initialize_player_data();
    // Every technique level to 255, not learned.
    void clear_technique_levels();
    // Material usage counts, kept in the last m_present byte of inventory slots 8-12.
    void set_luck_materials_used(u8 count);
    void set_def_materials_used(u8 count);
    void set_evade_materials_used(u8 count);
    void set_mind_materials_used(u8 count);
    void set_power_materials_used(u8 count);
    u8 get_luck_materials_used();
    s32 get_record_byte_at(s32 tech);
    // TObjPlayer's class flag bytes (init_class_flags), kept in the last m_present byte of items 13-15.
    u8 get_mag_level();
    u8 get_class_flag_1();
    u8 get_battle_mode();
    // The words fill_player_record packs into the last m_present byte of items 0-3 (lo) and 4-7 (hi).
    u32 unpack_u32_hi();
    u32 unpack_u32_lo();
    u8 get_def_materials_used();
    u8 get_evade_materials_used();
    u8 get_mind_materials_used();
    u8 get_power_materials_used();
    // Set on a record saved from a disc whose game files failed the size/CRC check.
    void mark_game_files_modified();
    // Cast level of technique `tech` up to 14; the levels above it are kept in m_present[2] of inventory slot `tech`.
    u8 *technique_level(s32 tech);
    u8 *technique_level_overflow(s32 tech);
    // Name inferred from set_technique_level, which it mirrors.
    s32 get_technique_level(s32 tech);
    void set_technique_level(s32 tech, u8 level);
    void set_technique_level_overflow(s32 tech, u8 level);
    u8 *get_technique_levels();
    // Copies `player`'s stats, inventory, look and palettes into this record.
    void copy_from_player(TObjPlayer *player);
    // copy_from_player of the player of `client`; 0 when that client has no player.
    s32 capture_client_player(u16 client);
    void clear_inventory();
    void set_mag_level(u8 level);
    void set_battle_mode(u8 mode);
    void set_class_flag_1(u8 value);
    void set_pending_action(u32 action);
    void set_save_time(u32 seconds);
    // set_save_time with the current date in seconds.
    void stamp_save_time();
    void clear_technique_level_overflows();
    // Every technique back to its starting level, with no overflow.
    void reset_technique_levels();
};

LAYOUT_ASSERT(PlyCharDataSize, sizeof(TPlyCharData) == 0x41C);
LAYOUT_ASSERT(PlyCharDataItemsOffset, offsetof(TPlyCharData, m_items) == 4);
LAYOUT_ASSERT(PlyCharDataStatsOffset, offsetof(TPlyCharData, m_stats) == 0x34C);
LAYOUT_ASSERT(PlyCharDataAppearanceOffset, offsetof(TPlyCharData, m_disp_part2) == 0x370);

inline void set_first_inventory_item_flag(TPlyCharData *chr) {
    chr->m_items[0].m_present[3] |= 1;
}

inline u32 TPlyCharData::unpack_u32_hi() {
    TPlyInventoryItem *items = m_items;
    u32 r = (u8)items[4].m_present[3];
    r |= (u8)items[5].m_present[3] << 8;
    r |= (u8)items[6].m_present[3] << 16;
    r |= (u8)items[7].m_present[3] << 24;
    return r;
}

inline u32 TPlyCharData::unpack_u32_lo() {
    TPlyInventoryItem *items = m_items;
    u32 r = (u8)items[0].m_present[3];
    r |= (u8)items[1].m_present[3] << 8;
    r |= (u8)items[2].m_present[3] << 16;
    r |= (u8)items[3].m_present[3] << 24;
    return r;
}

inline u8 TPlyCharData::get_battle_mode() {
    return m_items[15].m_present[3];
}

inline u8 TPlyCharData::get_class_flag_1() {
    return m_items[14].m_present[3];
}

inline u8 TPlyCharData::get_mag_level() {
    return m_items[13].m_present[3];
}

inline s32 TPlyCharData::get_record_byte_at(s32 tech) {
    return (u8)m_items[tech].m_present[2];
}

inline s32 TPlyCharData::get_technique_level(s32 tech) {
    u8 level = m_tech_levels[tech];
    is_slot_within_limit(m_disp_part2.char_class, tech, level);
    return level;
}

inline TPlyInventoryItem *TPlyCharData::get_items() {
    return m_items;
}

inline u8 TPlyCharData::get_luck_materials_used() {
    return m_items[12].m_present[3];
}

inline u8 TPlyCharData::get_def_materials_used() {
    return m_items[11].m_present[3];
}

inline u8 TPlyCharData::get_evade_materials_used() {
    return m_items[10].m_present[3];
}

inline u8 TPlyCharData::get_mind_materials_used() {
    return m_items[9].m_present[3];
}

inline u8 TPlyCharData::get_power_materials_used() {
    return m_items[8].m_present[3];
}

#include "pso/player/TPlyCharDataInlines.h"

#endif
