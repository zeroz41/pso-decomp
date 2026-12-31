#ifndef PSO_UI_WINDOW_TWINDOWITEMPARAMITEM_H
#define PSO_UI_WINDOW_TWINDOWITEMPARAMITEM_H

#include "types.h"
#include "pso/ui/window/TWindowItem.h"
#include "pso/ui/window/WindowLayoutRecord.h"

// A stat line of the help item window: its label, ":", the value and, once a compare value is set, an arrow and the
// value the item on show would give (LAYOUT_RECORD_HELP_ITEM_STAT_COMPARE_ROW in init_window_layout_entries).
// Flag 4: value set, 8: compare value set, 0x10: compare enabled, 0x20: draw as a percentage.
class TWindowItemParamItem : public TWindowItem {
public:
    NJS_POINT2 pos;
    s32 color; // -1, or the colour of the last change while highlight_timer runs
    s32 highlight_timer;
    char *label;
    s32 value;
    s32 compare_value;

    TWindowItemParamItem(PointLayoutRecord *rec, s32 client);
    virtual ~TWindowItemParamItem();
    virtual void update();
    virtual void render(WindowDrawContext *context);
    void update_visible_flags();
    void draw_number_value(f32 *pos, s32 value, s32 color, s32 percent);
    void set_compare_enabled(s32 enable);
    void set_compare_value(s32 value);
    void set_compare_color(s32 count);
    void set_value(s32 value);
    void set_help_text(const char *str);
    int shows_percent();
    void set_shows_percent();
    s32 get_value();
};

LAYOUT_ASSERT(TWindowItemParamItem_size, sizeof(TWindowItemParamItem) == 0x24);

inline void TWindowItemParamItem::set_shows_percent() {
    flags |= 0x20;
}

inline s32 TWindowItemParamItem::get_value() {
    return value;
}

#endif
