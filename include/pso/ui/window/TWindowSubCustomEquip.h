#ifndef PSO_UI_WINDOW_TWINDOWSUBCUSTOMEQUIP_H
#define PSO_UI_WINDOW_TWINDOWSUBCUSTOMEQUIP_H

#include <stddef.h>
#include "types.h"

#include "pso/ui/window/HeadingEntry.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowLayoutRecord.h"
#include "pso/ui/window/TWindowSubCustomSelect.h"

class TWindowSubStatusDisp;
class TWindowItemTexture;
struct NJS_POINT2;
struct PaletteAction;

void set_relative_pos(NJS_POINT2 *position, TWindowItemTexture *entry);

struct TWindowSubCustomEquip : public TWindowBase {
    static u8 bank_ring_init_done;
    static f32 ring_scale;
    TWindowSubCustomEquip(s32 client);
    virtual ~TWindowSubCustomEquip();
    static const char *class_name;
    void handle_cursor_input();
    void update_palette_slot(s32, u16, u16);
    void get_cursor_origin(NJS_POINT2 *position);
    virtual void render();
    s8 state_flags;
    u8 cursor_pos;
    u8 bank;
    u8 bank_swap_timer;
    s8 front_bank;
    s8 back_bank;
    s16 cursor_frame;
    u32 angle;
    WindowHeading *status_disp;
    void layout_selection_parts(s32 selection);
    void layout_entry_group(s32 index);
    void reset_selection();
    void refresh_palette_slots();
    void update_rotate_anim();
    void handle_cancel();
    void handle_decide();
    virtual void run_task();

    int is_selected() {
        return this->state_flags & 0x1;
    }

    void clear_flag_and_set_entry_state() {
        this->state_flags &= ~1;
        status_disp->set_state(HEADING_STATE_ACTIVE);
    }

    void draw_cursor(WindowDrawContext *context);
    static void draw_cursor_sprite(f32 depth_scale, WindowDrawContext *context, NJS_POINT2 *position, s32 frame);
    s32 get_bank_row(u8 unused_bank);
    s32 get_action_slot_for_cursor(u8 cursor);
    void get_cursor_slot_action(PaletteAction *tag);
    void remove_duplicate_bindings(const PaletteAction *tag);
    void toggle_action_binding(PaletteAction *tag);
    void place_bank_slot_on_ring(s32 angle, s32 index);

    int is_custom_equip_cancelled() {
        return state_flags & 0x2;
    }
};

LAYOUT_ASSERT(TWindowSubCustomEquip_size, sizeof(TWindowSubCustomEquip) == 0x70);

LAYOUT_ASSERT(TWindowSubCustomEquipHeadingOffset, offsetof(TWindowSubCustomEquip, status_disp) == 0x6C);

// Window layout: two rows of panel, three palette icons, three count labels and two tabs.
struct CustomEquipLayout {
    u32 cols;
    u32 rows;
    SpritePartLayoutRecord rec_0;
    SpritePartLayoutRecord rec_1;
    SpritePartLayoutRecord rec_2;
    SpritePartLayoutRecord rec_3;
    ValueLayoutRecord rec_4;
    ValueLayoutRecord rec_5;
    ValueLayoutRecord rec_6;
    SpritePartLayoutRecord rec_7;
    SpritePartLayoutRecord rec_8;
    SpritePartLayoutRecord rec_9;
    SpritePartLayoutRecord rec_10;
    SpritePartLayoutRecord rec_11;
    SpritePartLayoutRecord rec_12;
    ValueLayoutRecord rec_13;
    ValueLayoutRecord rec_14;
    ValueLayoutRecord rec_15;
    SpritePartLayoutRecord rec_16;
    SpritePartLayoutRecord rec_17;
};

#endif
