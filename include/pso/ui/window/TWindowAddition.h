#ifndef PSO_UI_WINDOW_TWINDOWADDITION_H
#define PSO_UI_WINDOW_TWINDOWADDITION_H
#include "types.h"
#include "pso/ui/window/TWindowBase.h"

class TWindowAddition : public TWindowBase {
public:
    static const char *class_name;
    TWindowAddition(WindowDescriptor *descriptor, s16 client, const NJS_POINT2 *position);
    virtual ~TWindowAddition();
    // Flag 1 of entry `index`: the cursor only stops on entries that have it.
    s32 is_entry_selectable(s32 index);
    void init_addition(WindowDescriptor *descriptor);
    WindowDrawContext *get_draw_context();
    void step_window_tween();
    void set_position_xy(f32, f32);

    f32 content_scale[2];
    f32 scroll_offset[2];
};

LAYOUT_ASSERT(WindowAdditionSize, sizeof(TWindowAddition) == 0x70);
LAYOUT_ASSERT(WindowContentScaleOffset, offsetof(TWindowAddition, content_scale) == 0x60);
LAYOUT_ASSERT(WindowScrollOffset, offsetof(TWindowAddition, scroll_offset) == 0x68);

#endif
