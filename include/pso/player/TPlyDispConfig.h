#ifndef PSO_PLAYER_TPLYDISPCONFIG_H
#define PSO_PLAYER_TPLYDISPCONFIG_H

#include "types.h"
#include "pso/player/TPlyGuildCardTag.h"
#include "pso/ui/window/ActionPaletteTag.h"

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

#include "pso/player/ActionPaletteInline.h"

#endif
