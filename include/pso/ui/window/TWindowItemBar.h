#ifndef PSO_UI_WINDOW_TWINDOWITEMBAR_H
#define PSO_UI_WINDOW_TWINDOWITEMBAR_H
#include "types.h"
#include <stddef.h>
#include "pso/render/RgbaColor.h"
#include "pso/ui/window/TWindowItem.h"

struct NJS_POINT2;

struct StatusGaugeLayout;

// A layout entry that renders a gauge and moves its displayed width toward a target.
class TWindowItemBar : public TWindowItem {
public:
    virtual ~TWindowItemBar();
    virtual void update();
    virtual void render(WindowDrawContext *context);
    virtual void calc_bar_width();

    f32 depth;
    f32 x;
    f32 y;
    f32 length; // full bar width: the bar shows target * length / maximum
    RgbaColor color;
    f32 width;
    f32 maximum;
    f32 target;

    TWindowItemBar(StatusGaugeLayout *source, s32 client);
    void draw_status_gauge_bar(WindowDrawContext *context, NJS_POINT2 *position, f32 depth, f32 length);
    void draw_gauge_frame(WindowDrawContext *context, NJS_POINT2 *position, f32 depth);
};

LAYOUT_ASSERT(TWindowItemBar_size, sizeof(TWindowItemBar) == 0x28);
LAYOUT_ASSERT(TWindowItemBar_target_offset, offsetof(TWindowItemBar, target) == 0x24);

#endif
