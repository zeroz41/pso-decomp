#ifndef PSO_UI_WINDOW_TWINDOW_MENU_INFOMATION_H
#define PSO_UI_WINDOW_TWINDOW_MENU_INFOMATION_H
#include "types.h"

#include "pso/ui/window/HeadingEntry.h"
#include "pso/ui/window/TWindowAddition.h"

class TWindowSubStatusDisp;
struct WindowScrollBar;

class TWindowMenuInfomation : public TWindowAddition {
public:
    static const char *class_name;
    TWindowMenuInfomation(const NJS_POINT2 *position, s32 rows);
    void init_entries(u32 rows);
    virtual ~TWindowMenuInfomation();
    virtual void run_task();
    virtual void render();
    void decide();
    void draw_setting(WindowDrawContext *context);
    void clamp_scroll();
    void update_scroll_offset();
    void move_cursor_prev();
    void move_next_choice();
    void cancel();
    int is_selected();
    int is_decided();

    int is_cancelled() {
        return (state_flags & STATE_FLAG_CANCELLED) != 0;
    }

    void clear_decided() {
        state_flags &= ~STATE_FLAG_DECIDED;
        if (heading != NULL) {
            heading->set_state(HEADING_STATE_ACTIVE);
        }
    }

    void set_cursor_ignores_main_stick();
    s32 get_selected_entry_id();
    char *find_entry_value_by_id(s32 key);
    void mark_entry_by_id(s32 entry_id);
    void disable_entry_by_id(s32 id);
    void update_next_entry(const char *label, const char *string, s32 id);
    void add_text_entry(const char *label_text, s32 id);
    void set_entry_string_by_id(const char *string, s32 entry_id);
    void create_sub_window(const char *title);

    // Bits of state_flags.
    enum state_flag_id {
        STATE_FLAG_NO_WRAP = 0x1,         // the cursor stops at the first and the last row
        STATE_FLAG_DECIDED = 0x2,         // decide: A on a row that is not grayed out
        STATE_FLAG_CANCELLED = 0x4,       // cancel: B
        STATE_FLAG_CANCEL_DISABLED = 0x8, // B does nothing
        STATE_FLAG_CURSOR_IGNORES_MAIN_STICK = 0x10,
    };

    u16 state_flags;
    s16 next_entry;
    s16 index;
    s16 entry_capacity;
    WindowHeading *heading; // type-1 heading made by create_sub_window
    WindowScrollBar *scroll_bar;
};

LAYOUT_ASSERT(TWindowMenuInfomation_size, sizeof(TWindowMenuInfomation) == 0x80);

inline int TWindowMenuInfomation::is_decided() {
    return (this->state_flags & STATE_FLAG_DECIDED) != 0;
}

inline int TWindowMenuInfomation::is_selected() {
    return (this->state_flags & 0x20) != 0;
}

#endif
