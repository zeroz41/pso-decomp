#ifndef PSO_UNK_TWINDOW_LAYOUT_ENTRY_H
#define PSO_UNK_TWINDOW_LAYOUT_ENTRY_H

#include "types.h"

struct WindowDrawContext;

// Polymorphic entry stored in a window layout entry list.
class TWindowItem {
public:
    int is_flag_4_set() const;
    int is_flag80_set() const;
    // Flag 2 keeps draw_visible_window_entries from rendering the entry.
    void show();
    void hide();
    u16 flags;
    s16 client;

    TWindowItem(s32 client);
    virtual ~TWindowItem();
    virtual void update();
    virtual void render(WindowDrawContext *context);
};

LAYOUT_ASSERT(TWindowItem_size, sizeof(TWindowItem) == 8);

#endif
