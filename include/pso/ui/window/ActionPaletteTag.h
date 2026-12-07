#ifndef PSO_UI_WINDOW_ACTIONPALETTETAG_H
#define PSO_UI_WINDOW_ACTIONPALETTETAG_H

#include <stddef.h>
#include "pso/player/TPlyGuildCardTag.h"

// What an action palette entry does (tag0 of its gc_tag, PaletteAction::mode); the entry's
// slot (tag1) selects the action within the mode.
enum action_palette_mode {
    ACTION_PALETTE_MODE_NONE = 0,
    ACTION_PALETTE_MODE_INTERACT = 1,      // act on the cursor's target
    ACTION_PALETTE_MODE_ATTACK = 2,        // slot: PLAYER_ATTACK_KIND_*
    ACTION_PALETTE_MODE_TECHNIQUE = 3,     // slot: TECHNIQUE_*
    ACTION_PALETTE_MODE_ITEM = 4,          // slot: ACTION_PALETTE_ITEM_*
    ACTION_PALETTE_MODE_PHOTON_BLAST = 5,  // slot: PHOTON_BLAST_*
    ACTION_PALETTE_MODE_PALETTEX = 6,      // runs the quest's PaletteX callback
    ACTION_PALETTE_MODE_CURSOR_ACTION = 7, // drawn only; slot: CURSOR_ACTION_*, 7 for the PaletteX icon
    ACTION_PALETTE_MODE_TABLE_END = 8,     // ends a custom-select PaletteAction table
};

// The slot (tag1) of an ACTION_PALETTE_MODE_ITEM entry: the tool it uses (action_palette_item_kinds
// gives the tool group and index of the first 13) or the trap it sets (TRAP_KIND_* + FIRE_TRAP).
enum action_palette_item {
    ACTION_PALETTE_ITEM_MONOMATE = 0,
    ACTION_PALETTE_ITEM_DIMATE = 1,
    ACTION_PALETTE_ITEM_TRIMATE = 2,
    ACTION_PALETTE_ITEM_MONOFLUID = 3,
    ACTION_PALETTE_ITEM_DIFLUID = 4,
    ACTION_PALETTE_ITEM_TRIFLUID = 5,
    ACTION_PALETTE_ITEM_ANTIDOTE = 6,
    ACTION_PALETTE_ITEM_ANTIPARALYSIS = 7,
    ACTION_PALETTE_ITEM_SOL_ATOMIZER = 8,
    ACTION_PALETTE_ITEM_MOON_ATOMIZER = 9,
    ACTION_PALETTE_ITEM_STAR_ATOMIZER = 10,
    ACTION_PALETTE_ITEM_TELEPIPE = 11,
    ACTION_PALETTE_ITEM_TRAP_VISION = 12,
    ACTION_PALETTE_ITEM_FIRE_TRAP = 13,
    ACTION_PALETTE_ITEM_FREEZE_TRAP = 14,
    ACTION_PALETTE_ITEM_SLOW_TRAP = 15,
    ACTION_PALETTE_ITEM_CONFUSE_TRAP = 16,
    ACTION_PALETTE_ITEM_COUNT = 17,
};

// The entries of an action palette row: one per action button, and the entry the A button runs
// instead while the cursor has a target.
enum action_palette_slot {
    ACTION_PALETTE_SLOT_TARGET = 0,
    ACTION_PALETTE_SLOT_A = 1,
    ACTION_PALETTE_SLOT_X = 2,
    ACTION_PALETTE_SLOT_B = 3,
    ACTION_PALETTE_SLOT_COUNT = 4,
};

// Cursor and palette records hold a gc_tag: tag0 is the action mode, tag1 the slot.
LAYOUT_ASSERT(ActionPaletteTagSize, sizeof(gc_tag) == 4);
LAYOUT_ASSERT(ActionPaletteTagModeOffset, offsetof(gc_tag, tag0) == 0);
LAYOUT_ASSERT(ActionPaletteTagSlotOffset, offsetof(gc_tag, tag1) == 1);

u8 get_action_palette_tag_slot(const gc_tag *tag);
u8 get_action_palette_tag_mode(const gc_tag *tag);
void set_action_palette_tag_slot(gc_tag *tag, u8 slot);
void set_action_palette_tag_mode(gc_tag *tag, u8 mode);
int matches_action_palette_tag(const gc_tag *tag, u8 mode, u8 tag_slot);
// The same check: only calls matches_action_palette_tag.
int action_palette_tag_matches(const gc_tag *tag, u8 mode, u8 tag_slot);

#endif
