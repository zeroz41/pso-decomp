#ifndef PSO_UI_WINDOW_TWINDOWITEMICONLINE_H
#define PSO_UI_WINDOW_TWINDOWITEMICONLINE_H

#include "types.h"
struct NJS_POINT2;

struct TItemData;
#include "pso/ui/window/TWindowItemCursor.h"
struct TypeLayoutRecord;

struct TItem;

// A window list row: two icons, a label and a suffix (LAYOUT_RECORD_ITEM_LIST_ROW in init_window_layout_entries).
class TWindowItemIconLine : public TWindowItemCursor {
public:
    s32 item;
    u8 status_icon;
    u8 category_icon;
    u8 pad1e[2];
    char *label;
    char *suffix;
    s32 status_style;
    s32 category_style;
    s32 style;
    s32 suffix_style;

    TWindowItemIconLine(TypeLayoutRecord *rec, s32 client);
    virtual ~TWindowItemIconLine();
    virtual void update();
    virtual void render(WindowDrawContext *context);
    s32 get_item();
    void advance_state();
    void finalize_state();
    void reset();
    void update_stat_line(s32 value);
    void update_stat_line_if_positive(s32 count);
    void update_item_icon_colors(TItem *item);
    void update_item_colors(TItemData *item);
    void select_item_icon(s32 item_data, u8 item_type, u8 item_group, s32 wrapped);
    void setup_entry_msg_d1(s32 item);
    void setup_entry_msg_d0(s32 item);
    void init_no_item_entry(s32 item);
    void init_entry(u8 status_icon, u8 category_icon, u8 kind_icon, const char *src, s32 item);
    void setup_stat_line(const char *src, s32 stat, s32 item);
    void init_meseta(s32 meseta, s32 item);
    void init_status_entry_by_flag(s32 flag, const char *src, s32 item);
    void init_list_entry(u8 icon, const char *src, s32 item);
    void init_status_entry(u8 category_icon, const char *src, s32 item);
    void set_inventory_item(TItem *item, s32 count, s32 sid);
    void update_from_player(TItem *item, s32 price, s32 index);
    void init_item_row(TItem *item, s32 index);
    void set_item_info(TItemData *item, s32 index, s32 count);
    void set_ground_item(TItemData *item, s32 index);
    void init_display(const char *src, s32 item);
    char *replace_owned_string(const char *src, char *buf, s32 mask, s32 copy);
    void calc_row_width();
};

struct ItemListPosition {
    f32 x;
    f32 y;
};

#include <stddef.h>
LAYOUT_ASSERT(TWindowItemIconLine_size, sizeof(TWindowItemIconLine) == 0x38);
LAYOUT_ASSERT(TWindowItemIconLine_icons_offset, offsetof(TWindowItemIconLine, status_icon) == 0x1C);
LAYOUT_ASSERT(TWindowItemIconLine_label_offset, offsetof(TWindowItemIconLine, label) == 0x20);

// The item icon index that draws nothing (TWindowItemIconLine::status_icon / category_icon, TWindowItemTeamStatus::icon): one past
// the last entry of status_disp_item_icon_coord_table.
#define ITEM_LIST_ICON_NONE 51

// The pixel origin of item icon index on the HUD sprite sheet (status_disp_item_icon_coord_table).
const NJS_POINT2 *get_entry_ptr(int index);
void draw_item_list_icon(WindowDrawContext *context, ItemListPosition *position, s32 icon, s32 style, f32 depth);

inline s32 TWindowItemIconLine::get_item() {
    return item;
}

#endif
