#ifndef PSO_UI_WINDOW_TWINDOWMENUICONLINE_H
#define PSO_UI_WINDOW_TWINDOWMENUICONLINE_H
#include "types.h"

#include "pso/ui/window/HeadingEntry.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/network/TradeItemEntry.h"

struct TItem;
struct TItemData;
struct WindowScrollBar;
struct WindowDrawContext;
struct NJS_POINT2;
struct TWindowSubStatusDisp;
struct TObjPlayer;

class TWindowMenuIconLine : public TWindowAddition {
public:
    TWindowMenuIconLine(const NJS_POINT2 *position, u32 count, s16 client, WindowDescriptor *descriptor);
    TWindowMenuIconLine(const NJS_POINT2 *position, u32 count, s16 client);
    virtual ~TWindowMenuIconLine();
    static const char *class_name;
    virtual void run_task();
    virtual void render();
    virtual void init(u32 count, s32 client);
    void draw_selected_list_entry(WindowDrawContext *context);
    void update_scroll_offset();
    void clamp_item_list_scroll();
    void center_list_selection();
    void ensure_status_display(const char *);
    void create_menu_scroll_bar();
    void move_cursor_prev();
    void move_cursor_next();
    void decide();
    void cancel();
    void clear_cancelled();
    void disable_input();
    void enable_input();
    void hide_selection_bar();
    void show_selection_bar();
    void activate();
    void deactivate();
    // Opening the selected entry then plays no decide sound.
    void disable_decide_sound();
    int is_input_disabled();
    int is_decided();
    int is_cancelled();
    void clear_decided();
    void reset_list();
    void set_cursor_ignores_main_stick();
    void expand_to_height(f32 height);
    // Grows the window to fit the row under the cursor, once.
    void shrink_to_selected_entry();
    void add_status_entry(s8 flags, const char *src, s32 item);
    void add_list_entry(u8 icon, const char *src, s32 item);
    void add_list_entry(TItem *item, s32 index);
    void add_item(TItem *item, s32 price, s32 index);
    // Append a row for an item record kept outside the inventory (bank, shop stock); count 0 hides the stack size.
    void add_item_info_entry(TItemData *item, s32 index, s32 count);
    void add_ground_item(TItemData *item, s32 index);
    // Append a row with no item that shows message (-1 for the empty-list row).
    void add_list_entry(s32 message);
    void add_text_entry(const char *text, s32 id);
    void add_inventory_item(TItem *item, s32 count, s32 id);
    // Fill the list from the player's inventory: the 31 slots of a trade
    // offer, usable items, items of one type and group to equip (armor, shields,
    // units), items of one type to equip (weapons, mags), items to appraise.
    void fill_trade_item_list(TradeItemEntry *entries);
    void build_usable_item_list();
    void add_equip_candidates_by_group(u16 item_type, u16 group);
    void add_equip_candidates_by_type(u16 item_type);
    void populate_judgment_item_list();
    // The short list's pages: battle items, items for the item palette,
    // weapons the player can equip (the equipped one last).
    void build_battle_stat_list();
    void build_item_shortcut_list();
    void build_weapon_shortcut_list();
    void save_cursor_selection();
    void clamp_selection_to_valid_entry();
    // Rebuild the list keeping the cursor: usable items, items to appraise,
    // items of one type and group to equip, items of one type to equip.
    void refresh_usable_item_list();
    void refresh_judgment_item_list();
    void refresh_equip_list_by_group(u16 item_type, u16 group);
    void refresh_equip_list_by_type(u16 item_type);
    void refresh_trade_item_list(TradeItemEntry *entries);
    void refresh_battle_stat_list();
    void refresh_item_shortcut_list();
    void refresh_weapon_shortcut_list();
    s32 get_cursor_value();
    s16 get_cursor_index();
    void set_cursor_index(s16 index);
    void calc_content_extent();
    void clamp_scroll_offset();
    void disable_cancel();
    void advance_line(s32 message);
    void advance_status_disp_entry(s32 message);
    void advance_all_entries(s32 play_sound);
    void refresh_selected_entry(s32 play_sound);
    void append_entry(s32 flag, const char *src, s32 item, s32 extra_flag, s32 space_rows);
    void add_meseta_entry(s32 meseta, s32 id);
    // Append a row for one of the player's five battle items (stat 0-4) when
    // they hold any; gray_out greys it where items cannot be used.
    void add_battle_stat_entry(s32 stat, s32 item, s32 gray_out);
    // The equip menu's list (refresh keeps the cursor): one row per equip
    // slot, the armor's unit slots indented.
    void refresh_equipment_list();
    void build_equipment_list();
    // The weapon icon for the player's class flags: 0 (0x20), 1 (0x40), else 2; 0x33 without a player.
    u8 get_class_weapon_icon_index(TObjPlayer *player);
    void add_status_line(u8 category_icon, TItem *item, s32 slot);
    // Draws "current_items/capacity" on a tab above the list.
    void draw_item_list_capacity(WindowDrawContext *context, s32 current_items, s32 capacity);

    // Bits of state_flags.
    enum state_flag_id {
        STATE_FLAG_NO_WRAP = 0x1,         // the cursor stops at the first and the last row
        STATE_FLAG_DECIDED = 0x2,         // decide: A on a row that can be chosen
        STATE_FLAG_CANCELLED = 0x4,       // cancel: B
        STATE_FLAG_CANCEL_DISABLED = 0x8, // B does nothing
        STATE_FLAG_CURSOR_IGNORES_MAIN_STICK = 0x10,
        STATE_FLAG_FITTED_TO_SELECTED_ROW =
            0x20, // shrink_to_selected_entry: only the row under the cursor shows, until expand_to_height
        STATE_FLAG_INPUT_DISABLED = 0x40,
        STATE_FLAG_SELECTION_BAR_HIDDEN = 0x80,
        STATE_FLAG_DECIDE_SOUND_OFF = 0x100,
    };

    u16 state_flags;
    s16 entry_count;
    s16 cursor;
    s16 entry_capacity;
    s16 saved_cursor; // save_cursor_selection, before the list is rebuilt
    u8 pad_7A[0x2];
    s32 saved_cursor_value;
    WindowHeading *status_display;
    WindowScrollBar *scroll_bar; // created by create_menu_scroll_bar, drawn by draw_window_scrollbar
};

LAYOUT_ASSERT(TWindowMenuIconLine_size, sizeof(TWindowMenuIconLine) == 0x88);

// The size, row count and flags of the next list window built from the shared list descriptor.
void set_menu_icon_line_params(const NJS_POINT2 *size, s32 count);
void set_menu_icon_line_flags(s32 flags);
TWindowMenuIconLine *create_menu_icon_line(const NJS_POINT2 *position, const NJS_POINT2 *size, u32 count, s16 client);
void get_shortcut_entry_codes(s32 index, u8 *first, u8 *second, s32 player);

inline void TWindowMenuIconLine::set_cursor_ignores_main_stick() {
    this->state_flags |= STATE_FLAG_CURSOR_IGNORES_MAIN_STICK;
}

inline void TWindowMenuIconLine::clear_decided() {
    this->state_flags &= ~STATE_FLAG_DECIDED;
    if (this->status_display != NULL) {
        this->status_display->set_state(HEADING_STATE_ACTIVE);
    }
}

inline void TWindowMenuIconLine::disable_decide_sound() {
    state_flags |= STATE_FLAG_DECIDE_SOUND_OFF;
}

inline int TWindowMenuIconLine::is_input_disabled() {
    return (this->state_flags & STATE_FLAG_INPUT_DISABLED) != 0;
}

inline void TWindowMenuIconLine::clear_cancelled() {
    state_flags &= ~STATE_FLAG_CANCELLED;
}

inline void TWindowMenuIconLine::hide_selection_bar() {
    state_flags |= STATE_FLAG_SELECTION_BAR_HIDDEN;
}

inline void TWindowMenuIconLine::disable_input() {
    state_flags |= STATE_FLAG_INPUT_DISABLED;
}

#endif
