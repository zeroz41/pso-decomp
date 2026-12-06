#ifndef PSO_UI_WINDOW_LABELVALUEROW_H
#define PSO_UI_WINDOW_LABELVALUEROW_H

#include "types.h"
#include "pso/ui/window/TWindowLayoutRect.h"

struct WindowDrawContext;

// A menu information line (LAYOUT_RECORD_LABEL_VALUE_ROW in init_window_layout_entries): a label, ":" unless flag 0x10
// is set, and a value string, both owned copies. TWindowMenuInfomation finds lines by id.
// Flag 1: marked, 4: filled, 0x10: centred label without value.
// Label/value row (class name from what render draws).
class LabelValueRow : public TWindowLayoutRect {
public:
    s32 id;
    char *label;
    char *value;
    s32 color;

    LabelValueRow(u8 *rec, s32 client);
    virtual ~LabelValueRow();
    virtual void update();
    virtual void render(WindowDrawContext *context);
    void set_string(const char *string);
    void set_text(const char *label_text, const char *string, s32 id);
    void set_text(const char *label_text, s32 id);
    s32 get_entry_id();
    int is_flag_4_set();
    // LabelValueRow's copy of TWindowLayoutEntry::is_flag80_set (next to get_entry_id).
    int is_flag80_set();
};

LAYOUT_ASSERT(LabelValueRow_size, sizeof(LabelValueRow) == 0x28);

extern "C" {
// LabelValueRow::LabelValueRow(u8 *, s32). init_window_layout_entries cannot use new: calc_bar_width
// stays pure (slot 0 of the vtable), so the class is abstract.
void *__ct__13LabelValueRowFPUcl(void *p, u8 *rec, s32 client);
}

#endif
