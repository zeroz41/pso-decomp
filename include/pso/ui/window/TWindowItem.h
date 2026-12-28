#ifndef PSO_UI_WINDOW_TWINDOWITEM_H
#define PSO_UI_WINDOW_TWINDOWITEM_H

#include "types.h"

struct WindowDrawContext;

// Polymorphic entry stored in a window layout entry list.
class TWindowItem {
public:
    int has_content() const;
    int is_grayed_out() const;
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

inline void TWindowItem::show() {
    flags &= ~2;
}

inline void TWindowItem::hide() {
    flags |= 2;
}

inline int TWindowItem::has_content() const {
    return flags & 0x4;
}

#endif
