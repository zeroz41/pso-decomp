#ifndef PSO_UI_WINDOW_TWINDOWDD_WS_STRING_H
#define PSO_UI_WINDOW_TWINDOWDD_WS_STRING_H
#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowLayoutRecord.h"

class TWindowDD_WS_String : public TWindowBase {
public:
    static const char *class_name;
    TWindowDD_WS_String(NJS_POINT2 *position, NJS_POINT2 *size, const char *text, s32 style);
    virtual ~TWindowDD_WS_String();
    static TWindowDD_WS_String *create(f32 width, NJS_POINT2 *pos, NJS_POINT2 *size, const char *str, s32 style);
    void fit_width_to_text(); // widens target_size.x to the first entry's text
    virtual void run_task();
    virtual void render();
    void draw(WindowDrawContext *context, s32 idx, f32 offset);
    void move_to_start(s32 ticks);
    void update_position(s32 ticks);
    void set_first_entry_text(const char *str);
    void draw_entry_if_visible(WindowDrawContext *context);
    s32 text_style;            // point table index passed to draw (ctor argument; 1 and 3 recolor the text)
    NJS_POINT2 start_position; // position given to the ctor; move_to_start tweens back to it
    NJS_POINT2 end_position;   // second ctor vector (update_position: negative x/y anchor right/bottom)
};

LAYOUT_ASSERT(TWindowDD_WS_String_size, sizeof(TWindowDD_WS_String) == 0x74);

// Entry layout table of the window: one column, one row, one LAYOUT_RECORD_TEXT record.
struct TWindowDD_WS_StringLayout {
    u32 cols;
    u32 rows;
    TextLayoutRecord rec_0;
};

#endif
