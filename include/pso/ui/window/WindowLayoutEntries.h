#ifndef PSO_UI_WINDOW_WINDOWLAYOUTENTRIES_H
#define PSO_UI_WINDOW_WINDOWLAYOUTENTRIES_H

#include "types.h"
#include <stddef.h>

struct WindowDrawContext;
struct GuildCardRecord;
class TWindowItem;

struct WindowLayoutEntries {
    u32 count;
    TWindowItem **items;

    void destroy_all_items();
    // The user sort window's rows: name, ship, block and team of the card's owner.
    void fill_card_text_entries(GuildCardRecord *record);
};

LAYOUT_ASSERT(WindowEntriesSize, sizeof(WindowLayoutEntries) == 8);
LAYOUT_ASSERT(WindowEntriesItemsOffset, offsetof(WindowLayoutEntries, items) == 4);

void draw_visible_window_entries(const void *window, const WindowLayoutEntries *entries, WindowDrawContext *context);
// Populate the entry list from the dimensions and packed part descriptors.
void init_window_layout_entries(WindowLayoutEntries *entries, const void *layout, s32 client);

struct WindowLayoutEntriesDesc {
    u32 cols;
    u32 rows;
    u32 recs[1];
};

#endif
