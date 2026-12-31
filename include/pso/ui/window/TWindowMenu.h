#ifndef PSO_UI_WINDOW_TWINDOWMENU_H
#define PSO_UI_WINDOW_TWINDOWMENU_H

#include "types.h"

class WindowHeading;
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/ui/window/WindowMenuFactory.h"

struct NJS_POINT2;
struct TWindowSubStatusDisp;
struct WindowScrollBar;
class TWindowItemString;

// One menu row's state: its flag bits (0x10 = disabled) and the value it returns when chosen.
struct TWindowMenuRow {
    u32 flags;
    s32 value;
};

struct TWindowMenu : public TWindowAddition {
    static const char *class_name;
    TWindowMenu(u32 rows, s32 client, const NJS_POINT2 *position);
    virtual ~TWindowMenu();
    TWindowItemString *get_selected_entry();
    void calc_window_size();
    void update_layout_height(f32 width);
    void calc_layout_height(f32 width);
    void disable_cursor_wrap();
    void clear_transition_flag();
    void open();
    void set_loss_flag();
    int is_input_disabled();
    s32 test_menu_flag(s32 buttons);
    void render_selected_entry(WindowDrawContext *context);
    void draw_selected_bar(WindowDrawContext *context);
    void layout_entries();
    void update_scroll_value();
    void advance_past_disabled_menu_rows();
    void clamp_menu_choice_scroll();
    void update_target_y();
    void reset_selection();
    int is_decided();
    int is_cancelled();
    void clear_flag_and_release();
    s32 get_selected_value();
    void set_cursor_ignores_main_stick();
    void disable_input();
    void enable_input();
    // Clears menu flag 0x80, which hides the selected entry's highlight.
    void show_selection_highlight();
    // Sets menu flag 0x80, the inverse of show_selection_highlight.
    void hide_selection_highlight();
    s32 add_text_entry(const char *text, s32 flags, s32 id, s32 color);
    s32 add_text_entry(const char *text, s32 flags, s32 id);
    virtual void render();
    // Flag bits: 1 no cursor wrap (disable_cursor_wrap), 2 decided, 4 cancelled, 8 no cancel, 0x200 keyboard ignored (set_loss_flag), 0x400 silent cancel.
    u16 menu_flags;
    s16 entry_count;
    s16 row_cursor;
    s16 row_count;
    s16 selected_row;
    // Row remembered by update_cursor_pos (-1 after reset_selection), e.g. the first of two rows to swap.
    s16 marked_row;
    f32 layout_height;
    TWindowMenuRow *rows;
    WindowScrollBar *scroll_bar; // the list scroll bar, made on demand by ensure_scroll_bar
    WindowHeading *heading;      // type-1 heading made by create_titled_window_menu
    void set_active_flag();
    void confirm_selection();
    void move_cursor_next();
    void move_cursor_prev();
    virtual void run_task();

    s32 test_keyboard_press_or_repeat(s32 buttons);
    void clamp_scroll_offset();
    // Row flag 0x10 marks a disabled row: confirming it plays the error sound.
    s32 is_row_enabled(s16 row);
    void disable_row(s16 row);
    void enable_row(s16 row, s32 color);
    s16 get_entry_count();
    s16 get_cursor_pos();
    void set_selected_index(s16 index);
    void set_marked_row(s16 row);
    void mark_selected_value();
    s16 get_selected_index();
    void update_cursor_pos();
    void reset_entries();
    void ensure_scroll_bar();
    void set_scroll_target(f32 width, f32 max_height);
    void update_scroll_target_position();
    // Flag 0x100: add_text_entry shows each entry added afterwards whole at once (reveal_all).
    void set_reveal_all_entries();
    void set_silent_cancel();
    void clear_cancelled();
    void align_menu_entry_positions();
    // Adds a grey text row (colour 0xFF909090) with the row flags plus 0x10.
    void add_gray_text_entry(const char *text, s32 flags, s32 id);
};

LAYOUT_ASSERT(TWindowMenu_size, sizeof(TWindowMenu) == 0x8C);
LAYOUT_ASSERT(TWindowMenu_layout_height_offset, offsetof(TWindowMenu, layout_height) == 0x7C);

// The TWindowMenu layout table (one LAYOUT_RECORD_TEXT record; set_window_menu_rows sets the row count) and
// the window descriptor the TWindowMenu constructor passes to TWindowAddition.
struct MenuWindowLayout {
    u32 cols;
    u32 rows;
    TextLayoutRecord rec;
};

inline void TWindowMenu::set_loss_flag() {
    menu_flags |= 0x200;
}

inline int TWindowMenu::is_decided() {
    return (this->menu_flags & 0x2) != 0;
}

inline void TWindowMenu::disable_input() {
    menu_flags |= 0x40;
}

inline s16 TWindowMenu::get_selected_index() {
    return marked_row;
}

inline void TWindowMenu::show_selection_highlight() {
    menu_flags &= ~0x80;
}

inline void TWindowMenu::enable_input() {
    menu_flags &= ~0x40;
}

inline void TWindowMenu::set_silent_cancel() {
    menu_flags |= 0x400;
}

inline void TWindowMenu::set_reveal_all_entries() {
    this->menu_flags |= 0x100;
}

inline void TWindowMenu::clear_cancelled() {
    menu_flags &= ~4;
}

#endif
