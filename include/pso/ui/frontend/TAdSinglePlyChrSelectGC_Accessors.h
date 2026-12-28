#ifndef PSO_UI_FRONTEND_TADSINGLEPLYCHRSELECTGC_ACCESSORS_H
#define PSO_UI_FRONTEND_TADSINGLEPLYCHRSELECTGC_ACCESSORS_H

#include "types.h"
#include "pso/player/TPlyInventory.h"
#include "pso/system/CharacterSaveRecordLookup.h"
#include "pso/system/save/CharacterFile.h"
#include "pso/system/save/Pso3CharacterFile.h"
#include "pso/ui/frontend/CharacterSelectionRequest.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"

// Small accessors TAdSinglePlyChrSelectGC_CardSequence.cpp keeps the game's out-of-line copies of: they follow its
// own code, in the order its functions first need them.
SHARED_INLINE void CharacterSelectionRequest::reset_slot_lists() {
    s32 i;
    count = 0;
    for (i = 0; i < 4; i++) {
        card_slots[i] = -1;
        player_ids[i] = -1;
    }
}

SHARED_INLINE void TAdSinglePlyChrSelectGC::set_chr_select_state(int a0) {
    chr_select_game_mode = a0;
}

SHARED_INLINE void CharacterSelectionRequest::clear_slot_lists() {
    s32 i;
    count = 0;
    for (i = 0; i < 4; i++) {
        card_slots[i] = -1;
        player_ids[i] = -1;
    }
}

SHARED_INLINE void TAdSinglePlyChrSelectGC::set_state(int a0) {
    chr_select_scene_state = a0;
}

SHARED_INLINE u32 TAdSinglePlyChrSelectGC::check_flag(s32 flags) {
    if (active_character_save_record != NULL) {
        return (u8)((active_character_save_record->flags & flags) != 0);
    }
    return 0;
}

SHARED_INLINE void TAdSinglePlyChrSelectGC::clear_flags(s32 flags) {
    if (active_character_save_record != NULL) {
        active_character_save_record->flags &= ~flags;
    }
}

SHARED_INLINE void TAdSinglePlyChrSelectGC::set_save_slot(int a0) {
    chr_select_save_slot = a0;
}

SHARED_INLINE void TAdSinglePlyChrSelectGC::set_card_load_sequence_state(card_load_sequence_state_id state) {
    card_load_sequence_state = state;
}

SHARED_INLINE CharacterFile *TAdSinglePlyChrSelectGC::get_instance() {
    return card_character_save_buffer;
}

SHARED_INLINE void TAdSinglePlyChrSelectGC::set_global_flags(s32 flags) {
    if (active_character_save_record != NULL) {
        active_character_save_record->flags |= flags;
    }
}

SHARED_INLINE int TAdSinglePlyChrSelectGC::get_selection() {
    return selection_index;
}

SHARED_INLINE void TPlyInventory::clear_item(s32 index) {
    m_items[index].clear();
}

SHARED_INLINE TItemData *TPlyInventory::get_item_data(s32 index) {
    return &m_items[index].m_data;
}

SHARED_INLINE u8 TPlyInventory::get_item_count() {
    return m_num_items;
}

SHARED_INLINE TPlyInventoryItem *TPlyInventory::get_item(s32 index) {
    return &m_items[index];
}

SHARED_INLINE Pso3CharacterFileSlot::~Pso3CharacterFileSlot() {}

SHARED_INLINE Pso3CharacterFile::~Pso3CharacterFile() {}

SHARED_INLINE s32 Pso3CharacterFile::get_cipher_seed() {
    return cipher_seed;
}

inline u16 get_active_first_place_count() {
    return active_character_save_record->online_battle.place_counts[0];
}

inline void set_active_first_place_count(u16 count) {
    active_character_save_record->online_battle.place_counts[0] = count;
}

inline u16 get_active_second_place_count() {
    return active_character_save_record->online_battle.place_counts[1];
}

inline void set_active_second_place_count(u16 count) {
    active_character_save_record->online_battle.place_counts[1] = count;
}

inline u16 get_active_third_place_count() {
    return active_character_save_record->online_battle.place_counts[2];
}

inline void set_active_third_place_count(u16 count) {
    active_character_save_record->online_battle.place_counts[2] = count;
}

inline u16 get_active_fourth_place_count() {
    return active_character_save_record->online_battle.place_counts[3];
}

inline void set_active_fourth_place_count(u16 count) {
    active_character_save_record->online_battle.place_counts[3] = count;
}

inline u16 get_active_disconnect_count() {
    return active_character_save_record->online_battle.disconnect_count;
}

inline void set_active_disconnect_count(u16 count) {
    active_character_save_record->online_battle.disconnect_count = count;
}

#endif
