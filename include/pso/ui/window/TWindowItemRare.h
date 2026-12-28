#ifndef PSO_UI_WINDOW_TWINDOWITEMRARE_H
#define PSO_UI_WINDOW_TWINDOWITEMRARE_H

#include "types.h"
#include "pso/ui/window/TWindowItem.h"
#include "pso/ui/window/WindowLayoutRecord.h"

// A row of at least ten star slots with the first `stars` lit (case 10 of
// init_window_layout_entries).
class TWindowItemRare : public TWindowItem {
public:
    NJS_POINT2 pos;
    s32 stars;

    f32 get_item_star_row_width();
    virtual void render(WindowDrawContext *context);
    virtual void update();
    virtual ~TWindowItemRare();
    TWindowItemRare(PointLayoutRecord *rec, s32 client);
};

LAYOUT_ASSERT(TWindowItemRare_size, sizeof(TWindowItemRare) == 0x14);

struct StarUV {
    f32 u;
    f32 v;
};

#endif
