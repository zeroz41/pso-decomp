#ifndef PSO_UI_WINDOW_TWINDOWLAYOUTRECT_H
#define PSO_UI_WINDOW_TWINDOWLAYOUTRECT_H

#include "types.h"
#include "pso/ui/window/TWindowLayoutEntry.h"

struct WindowLayoutRectRecord {
    s32 type;
    f32 x;
    f32 y;
    f32 width;
    f32 height;
};

// A window part with a position and size (LAYOUT_RECORD_RECT in init_window_layout_entries).
class TWindowItemCursor : public TWindowItem {
public:
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    TWindowItemCursor(s32 client);
    TWindowItemCursor(WindowLayoutRectRecord *rec, s32 client);
    virtual ~TWindowItemCursor();
    virtual void update();
    virtual void render(WindowDrawContext *context);
};

LAYOUT_ASSERT(TWindowItemCursor_size, sizeof(TWindowItemCursor) == 0x18);

#endif
