#ifndef PSO_PLAYER_TPLYDISPCONFIG_H
#define PSO_PLAYER_TPLYDISPCONFIG_H

#include "types.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/ui/window/ActionPaletteTag.h"
#include "pso/system/byteswap.h"

class TObjPlayer;

// One action palette: the bank it shows and the guild-card tags of its two
// rows of slots.
class ActionPalette {
public:
    ActionPalette();
    ~ActionPalette();
    // Shows bank 0 and clears every tag.
    void init();
    void bswap();
    ActionPalette *copy(ActionPalette *src);
    int is_first_bank();
    void clear_bank();
    void set_bank();
    // The tags of row 0 or row 1.
    gc_tag *get_row(s32 row);
    s32 get_bank();
    // The tags of the row of the bank shown.
    gc_tag *get_current_row();
    s32 is_channel_active_at(s32 row, s32 index);
    s32 is_channel_active(s32 index);
    void set_tag(s32 row, s32 index, action_palette_mode mode, u16 slot);
    // set_tag; used to lay out the default palette (TObjPlayer::setup_effect_slots).
    void init_tag(s32 row, s32 index, action_palette_mode mode, u16 slot);
    void set_tag_slot(s32 row, s32 index, u16 slot);
    void set_tag_mode(s32 row, s32 index, action_palette_mode mode);
    u16 get_tag_slot(s32 row, s32 index);
    u16 get_current_tag_slot(s32 index);
    u16 get_tag_mode(s32 row, s32 index);
    u16 get_current_tag_mode(s32 index);
    // The action_palette_slot of the given row whose tag shows `mode` (ACTION_PALETTE_MODE_INTERACT tags match
    // their mode, the others mode and tag_slot), or -1; the player's lock-on palette override, when active, is
    // checked first and counts as ACTION_PALETTE_SLOT_TARGET.
    s32 find_action_slot(TObjPlayer *player, s16 mode, s32 tag_slot, s32 row);
    // find_action_slot on the row of the bank shown.
    s32 find_action_slot_for_target(TObjPlayer *player, s16 mode, s32 tag_slot);
    // Whether every tag of the given row (bank) is ACTION_PALETTE_MODE_NONE.
    int is_bank_empty(s32 bank);

public:
    s32 bank; // the bank shown: 0 or 1
    gc_tag m_tags[ACTION_PALETTE_SLOT_COUNT];
    gc_tag m_tags1[ACTION_PALETTE_SLOT_COUNT];
};

// The player's two action palettes (primary and secondary).
class TPlyDispConfig {
public:
    TPlyDispConfig();
    ~TPlyDispConfig();
    void bswap();

public:
    ActionPalette m_primary_palette;
    ActionPalette m_secondary_palette;

public:
    TPlyDispConfig *copy_full(TPlyDispConfig *src);
    // Initialises both palettes.
    void init();
    ActionPalette *ref_primary_palette();
    ActionPalette *ref_secondary_palette();
    int is_primary_first_bank();
    int test_photon_blast_modifier();
    void clear_primary_bank();
    void clear_secondary_bank();
    void set_primary_bank();
    void set_secondary_bank();
    int is_secondary_bank_empty(s32 bank);
};

// Resets a player's action palettes to the default photon blast slots.
void assign_default_photon_blast_palette_slots(TPlyDispConfig *palettes);
// Puts a photon blast into the first free one of slots 1-3 of the palettes.
void assign_photon_blast_palette_slot(TPlyDispConfig *palettes, s32 slot);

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

inline void gc_tag::set_action_channel_active() {
    tag2 &= ~1;
}

inline int gc_tag::matches_action_palette_tag(u8 mode, u8 tag_slot) const {
    s32 matched = 0;
    if ((mode == get_action_palette_tag_mode()) && (tag_slot == get_action_palette_tag_slot())) {
        matched = 1;
    }
    return (u8)matched;
}

inline void gc_tag::set_action_palette_tag_mode(u8 mode) {
    tag0 = mode;
}

inline void gc_tag::set_action_palette_tag_slot(u8 slot) {
    tag1 = slot;
}

inline u8 gc_tag::get_action_palette_tag_mode() const {
    return tag0;
}

inline u8 gc_tag::get_action_palette_tag_slot() const {
    return tag1;
}

inline s32 find_action_slot_for_target(ActionPalette *palette, TObjPlayer *player, s16 mode, s32 tag_slot) {
    return palette->find_action_slot_for_target(player, mode, tag_slot);
}

inline s32 gc_tag::is_channel_active() const {
    return (u8)((tag2 & 1) ^ 1);
}

inline void gc_tag::set_action_channel_inactive() {
    tag2 |= 1;
}

inline void gc_tag::bswap_disp_config_field() {
    bswap_16((u16 *)&tag2);
}

#endif
