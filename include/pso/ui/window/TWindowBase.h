#ifndef PSO_UI_WINDOW_TWINDOWBASE_H
#define PSO_UI_WINDOW_TWINDOWBASE_H
#include "types.h"
#include <stddef.h>
#include "pso/system/task/TObject.h"
#include "pso/ui/window/WindowLayoutEntries.h"
#include "pso/system/NinjaTypes.h"

struct WindowDescriptor;

struct WindowDrawContext;
struct TexturedQuad;
class TWindowItem;
class TWindowItemCursor;

class TWindowBase : public TObject {
public:
    TWindowBase(WindowDescriptor *descriptor, s16 client, const NJS_POINT2 *position);
    virtual ~TWindowBase();
    void reparent_to_main_ctrl();
    void draw_window_frame(WindowDrawContext *context);
    void draw_window_frame_strips(TexturedQuad *quad, WindowDrawContext *context);
    void draw_message_frame_row(TexturedQuad *quad, WindowDrawContext *context);
    void resort_window_order();
    void close();
    void request_close();
    void request_refresh();
    void request_show();
    // The per-frame open/close animation every window runs from its run_task.
    void update_open_close();
    void update_window();
    void set_depth(f32 depth);
    void set_position(NJS_POINT2 *pos);
    void calc_inner_rect(WindowDrawContext *context);
    void bring_to_front();
    void update_window_entry_list(const WindowLayoutEntries *entries);
    void update_fade();
    void draw_quest_message_frame(WindowDrawContext *c);
    void init_window(WindowDescriptor *descriptor, const NJS_POINT2 *position, s16 client);
    WindowDrawContext *setup_window_draw_context(f32 *scale);
    WindowDrawContext *draw_default_entry();
    s32 is_window_reveal_complete();
    s32 is_open_and_unblocked();
    void save_position();
    f32 get_transition_progress();
    f32 get_close_progress();
    f32 get_normalized_progress();
    f32 get_scale();
    s32 is_closed();
    TWindowItem *get_array_entry(int index);
    virtual void render();
    virtual void run_task();
    void slide_to(NJS_POINT2 *pos);
    void set_size(NJS_POINT2 *size);
    void snap_to(NJS_POINT2 *pos);
    void draw_window_scanlines(WindowDrawContext *context);
    void hide_window();
    void draw_window_scanline(s32 row, WindowDrawContext *r, f32 len);

    static const char *class_name;

    f32 sort_depth;
    s16 client_index;
    s16 closing_tick;
    WindowLayoutEntries entry_list;
    s32 window_flags;
    NJS_POINT2 target_position;
    NJS_POINT2 target_size;
    NJS_POINT2 frame_position;
    NJS_POINT2 frame_size;
    u32 tween_ticks;
    f32 draw_depth;
    f32 display_age; // grows 0.1 a tick while a timed chat balloon shows; the older of two overlapping balloons hides
    s32 open_tick;
};

LAYOUT_ASSERT(WindowSortDepthOffset, offsetof(TWindowBase, sort_depth) == 0x1C);
LAYOUT_ASSERT(WindowClientOffset, offsetof(TWindowBase, client_index) == 0x20);
LAYOUT_ASSERT(WindowClosingTickOffset, offsetof(TWindowBase, closing_tick) == 0x22);
LAYOUT_ASSERT(WindowEntriesOffset, offsetof(TWindowBase, entry_list) == 0x24);
LAYOUT_ASSERT(WindowFlagsOffset, offsetof(TWindowBase, window_flags) == 0x2C);
LAYOUT_ASSERT(WindowBaseSize, sizeof(TWindowBase) == 0x60);
LAYOUT_ASSERT(WindowTargetPositionOffset, offsetof(TWindowBase, target_position) == 0x30);
LAYOUT_ASSERT(WindowTargetSizeOffset, offsetof(TWindowBase, target_size) == 0x38);
LAYOUT_ASSERT(WindowFramePositionOffset, offsetof(TWindowBase, frame_position) == 0x40);
LAYOUT_ASSERT(WindowFrameSizeOffset, offsetof(TWindowBase, frame_size) == 0x48);
LAYOUT_ASSERT(WindowTweenOffset, offsetof(TWindowBase, tween_ticks) == 0x50);
LAYOUT_ASSERT(WindowDrawDepthOffset, offsetof(TWindowBase, draw_depth) == 0x54);
LAYOUT_ASSERT(WindowOpenTickOffset, offsetof(TWindowBase, open_tick) == 0x5C);

struct TWindowSubComCard;
class TWindowFukidasi;
BOOL scanline_crosses_window(void *ctx, f32 *position, f32 *size);
void draw_selection_bar(WindowDrawContext *context, TWindowItemCursor *entry, s32 active);
// The highlight sweep drawn over a status window: begin sets the texture and blend, draw_window_sweep_strip draws it
// over quad, end restores; begin and end do nothing while window_scanline_state is START_WAIT or WAIT.
void begin_window_sweep_draw(s32 texture);
void draw_window_sweep_strip(TexturedQuad *quad, WindowDrawContext *context);
void end_window_sweep_draw(s32 texture);
s32 is_balloon_overlapping(const TWindowFukidasi *balloon, const NJS_POINT2 *position, const NJS_POINT2 *size);
void update_window_scanline(void);
void update_com_card();

struct NJS_TEXLIST;
// The HUD palette and glyph texture list loaded for the window system.
extern NJS_TEXLIST *hud_texlist;
void load_hud_palette_textures(void);

struct SelectionBarCoordinates {
    NJS_POINT2 e[2];
};

#endif
