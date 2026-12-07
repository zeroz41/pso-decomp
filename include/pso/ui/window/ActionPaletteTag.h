#ifndef PSO_UI_WINDOW_ACTIONPALETTETAG_H
#define PSO_UI_WINDOW_ACTIONPALETTETAG_H

#include <stddef.h>
#include "pso/player/TPlyGuildCardTag.h"

// Cursor and palette records hold a gc_tag: tag0 is the action mode, tag1 the slot.
LAYOUT_ASSERT(ActionPaletteTagSize, sizeof(gc_tag) == 4);
LAYOUT_ASSERT(ActionPaletteTagModeOffset, offsetof(gc_tag, tag0) == 0);
LAYOUT_ASSERT(ActionPaletteTagSlotOffset, offsetof(gc_tag, tag1) == 1);

u8 get_action_palette_tag_slot(const gc_tag *tag);
u8 get_action_palette_tag_mode(const gc_tag *tag);
void set_action_palette_tag_slot(gc_tag *tag, u8 slot);
void set_action_palette_tag_mode(gc_tag *tag, u8 mode);
int matches_type_and_enabled(const gc_tag *tag, u8 type, u8 enabled);
int check_type_and_enabled(const gc_tag *tag, u8 type, u8 enabled);

#endif
