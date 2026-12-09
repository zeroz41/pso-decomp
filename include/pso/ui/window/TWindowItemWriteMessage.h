#ifndef PSO_UI_WINDOW_TWINDOWITEMWRITEMESSAGE_H
#define PSO_UI_WINDOW_TWINDOWITEMWRITEMESSAGE_H

#include "types.h"
#include "pso/ui/window/TWindowItemCursor.h"
struct TypeLayoutRecord;

struct WindowDrawContext;

// A menu information line (LAYOUT_RECORD_LABEL_VALUE_ROW in init_window_layout_entries): a label, ":" unless flag 0x10
// is set, and a value string, both owned copies. TWindowMenuInfomation finds lines by id.
// Flag 1: marked, 4: filled, 0x10: centred label without value.
class TWindowItemWriteMessage : public TWindowItemCursor {
public:
    s32 id;
    char *label;
    char *value;
    s32 color;

    TWindowItemWriteMessage(TypeLayoutRecord *rec, s32 client);
    virtual ~TWindowItemWriteMessage();
    virtual void update();
    virtual void render(WindowDrawContext *context);
    void set_string(const char *string);
    void set_text(const char *label_text, const char *string, s32 id);
    void set_text(const char *label_text, s32 id);
    s32 get_entry_id();
    int is_flag_4_set();
    // TWindowItemWriteMessage's copy of TWindowItem::is_flag80_set (next to get_entry_id).
    int is_flag80_set();
};

LAYOUT_ASSERT(TWindowItemWriteMessage_size, sizeof(TWindowItemWriteMessage) == 0x28);

#endif
