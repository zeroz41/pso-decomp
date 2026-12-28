#ifndef PSO_PLAYER_TPLYCHARDATAINLINE_H
#define PSO_PLAYER_TPLYCHARDATAINLINE_H

// TPlyCharData's accessors, defined inline for the player files that include this header.

inline u32 TPlyCharData::unpack_u32_hi() {
    TPlyInventoryItem *items = m_inventory.m_items;
    u32 r = (u8)items[4].m_present[3];
    r |= (u8)items[5].m_present[3] << 8;
    r |= (u8)items[6].m_present[3] << 16;
    r |= (u8)items[7].m_present[3] << 24;
    return r;
}

inline u32 TPlyCharData::unpack_u32_lo() {
    TPlyInventoryItem *items = m_inventory.m_items;
    u32 r = (u8)items[0].m_present[3];
    r |= (u8)items[1].m_present[3] << 8;
    r |= (u8)items[2].m_present[3] << 16;
    r |= (u8)items[3].m_present[3] << 24;
    return r;
}

inline u8 TPlyCharData::get_class_flag_2() {
    return m_inventory.m_items[15].m_present[3];
}

inline u8 TPlyCharData::get_class_flag_1() {
    return m_inventory.m_items[14].m_present[3];
}

inline u8 TPlyCharData::get_class_flag_0() {
    return m_inventory.m_items[13].m_present[3];
}

inline s32 TPlyCharData::get_record_byte_at(s32 tech) {
    return (u8)m_inventory.m_items[tech].m_present[2];
}

inline s32 TPlyCharData::get_technique_level(s32 tech) {
    u8 level = m_tech_levels[tech];
    is_slot_within_limit(m_disp_part2.char_class, tech, level);
    return level;
}

SHARED_INLINE TPlyInventoryItem *TPlyInventory::get_items() {
    return m_items;
}

inline u8 TPlyCharData::get_luck_materials_used() {
    return m_inventory.m_items[12].m_present[3];
}

inline u8 TPlyCharData::get_def_materials_used() {
    return m_inventory.m_items[11].m_present[3];
}

inline u8 TPlyCharData::get_evade_materials_used() {
    return m_inventory.m_items[10].m_present[3];
}

inline u8 TPlyCharData::get_mind_materials_used() {
    return m_inventory.m_items[9].m_present[3];
}

inline u8 TPlyCharData::get_power_materials_used() {
    return m_inventory.m_items[8].m_present[3];
}

#endif
