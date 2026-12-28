#ifndef PSO_PLAYER_ACTIONPALETTEINLINE_H
#define PSO_PLAYER_ACTIONPALETTEINLINE_H

// ActionPalette's, TPlyDispConfig's and CapturedTargetList's inline members, included at the end of TPlyDispConfig.h.

#include "pso/player/TPlyDispConfig.h"
#include "pso/player/CapturedTargetList.h"

inline int TPlyDispConfig::is_primary_first_bank() {
    return m_primary_palette.is_first_bank();
}

inline int ActionPalette::is_first_bank() {
    return bank == 0;
}

inline s32 ActionPalette::is_channel_active_at(s32 row, s32 index) {
    return get_row(row)[index].is_channel_active();
}

inline gc_tag *ActionPalette::get_row(s32 row) {
    if (row == 0) {
        return m_tags;
    }
    return m_tags1;
}

inline s32 ActionPalette::is_channel_active(s32 index) {
    return is_channel_active_at(bank, index);
}

inline void ActionPalette::set_tag(s32 row, s32 index, action_palette_mode mode, u16 slot) {
    gc_tag *tag = get_row(row) + index;
    tag->set_action_palette_tag_mode(static_cast<u8>(mode));
    tag->set_action_palette_tag_slot(static_cast<u8>(slot));
}

inline void ActionPalette::set_tag_slot(s32 row, s32 index, u16 slot) {
    get_row(row)[index].set_action_palette_tag_slot(static_cast<u8>(slot));
}

inline void ActionPalette::set_tag_mode(s32 row, s32 index, action_palette_mode mode) {
    get_row(row)[index].set_action_palette_tag_mode(static_cast<u8>(mode));
}

inline u16 ActionPalette::get_tag_slot(s32 row, s32 index) {
    return get_row(row)[index].get_action_palette_tag_slot();
}

inline u16 ActionPalette::get_current_tag_slot(s32 index) {
    return get_tag_slot(bank, index);
}

inline u16 ActionPalette::get_tag_mode(s32 row, s32 index) {
    return get_row(row)[index].get_action_palette_tag_mode();
}

inline u16 ActionPalette::get_current_tag_mode(s32 index) {
    return get_tag_mode(bank, index);
}

inline ActionPalette *TPlyDispConfig::ref_primary_palette() {
    return &m_primary_palette;
}

inline ActionPalette *TPlyDispConfig::ref_secondary_palette() {
    return &m_secondary_palette;
}

inline int TPlyDispConfig::test_photon_blast_modifier() {
    return m_secondary_palette.is_first_bank();
}

inline void TPlyDispConfig::clear_secondary_bank() {
    m_secondary_palette.clear_bank();
}

inline void ActionPalette::clear_bank() {
    bank = 0;
}

inline void TPlyDispConfig::clear_primary_bank() {
    m_primary_palette.clear_bank();
}

inline void TPlyDispConfig::set_secondary_bank() {
    m_secondary_palette.set_bank();
}

inline void ActionPalette::set_bank() {
    bank = 1;
}

inline void TPlyDispConfig::set_primary_bank() {
    m_primary_palette.set_bank();
}

inline int TPlyDispConfig::is_secondary_bank_empty(s32 bank) {
    return m_secondary_palette.is_bank_empty(bank);
}

inline void CapturedTargetList::bswap_received() {
    s32 i;
    bswap_32((u32 *)&count);
    for (i = 0; i < count; i++) {
        entries[i].bswap();
    }
}

inline void CapturedTarget::bswap() {
    bswap_16(&uid);
    bswap_16((u16 *)&collider_index);
}

inline void CapturedTargetList::bswap_for_send() {
    s32 i;
    for (i = 0; i < count; i++) {
        entries[i].bswap();
    }
    bswap_32((u32 *)&count);
}

#endif
