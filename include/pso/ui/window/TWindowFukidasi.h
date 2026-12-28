#ifndef PSO_UI_WINDOW_TWINDOWFUKIDASI_H
#define PSO_UI_WINDOW_TWINDOWFUKIDASI_H
#include "types.h"
#include "pso/ui/window/TWindowAddition.h"
#include "pso/ui/window/WindowLayoutRecord.h"

class TWindowItemString;
struct Vec;

struct RotatedQuadSpriteRect;
struct SymbolChatPayload;

class TWindowFukidasi : public TWindowAddition {
public:
    // state, named after what run_task and render do in each.
    enum state_id {
        STATE_PLACE = 0, // render places the balloon at the speaker's head
        STATE_OPEN = 1,
        STATE_OPENING = 2,
        STATE_SHOW = 3,
        STATE_SHOWN = 4,
        STATE_RESTART = 5, // shrink, then open again with the new content
        STATE_RESTARTING = 6,
        STATE_CLOSE = 7,
        STATE_CLOSING = 8,
        STATE_DESTROY = 9,
    };

    // Values of content_kind.
    enum content_kind_id {
        CONTENT_TEXT = 0,
        CONTENT_SYMBOL_CHAT = 1,
        CONTENT_NONE = 2,
    };

    static const char *class_name;
    void init_flags(s32 flags);
    TWindowFukidasi(u16 speaker, const char *text, s32 client, f32 scale);
    virtual ~TWindowFukidasi();
    virtual void run_task();
    void update_reveal_timer();
    void draw_body(WindowDrawContext *context, u32 color, f32 *offset, f32 depth);
    void draw_body_row(RotatedQuadSpriteRect *slice, WindowDrawContext *context, f32 offset_x, f32 row_top, f32 width,
                       f32 height);
    void draw_tail(WindowDrawContext *context, u32 color, f32 *offset, f32 depth);
    void draw_name_plate(WindowDrawContext *context, u32 color);
    void init_balloon(u16 speaker, const char *text, s32 client, f32 scale);
    s32 clamp_position(NJS_POINT2 *pos, f32 scale_factor);
    void set_color(u16);
    void follow_anchor();
    s32 is_speaker_far_or_offscreen();
    s32 project_anchor(Vec *pos, f32 *out);
    void place_rect_at_head_or_slot();
    void request_balloon_hide();
    void calc_text_size(NJS_POINT2 *);
    s32 calc_name_plate_angle(Vec *world, f32 *scr, f32 *rect, f32 *size); // dead-stripped
    virtual void render();
    void clear_active();
    u16 get_speaker_id();
    s16 get_client_index();
    int has_fixed_slot();
    s8 alloc_nearest_free_slot();
    int is_speaker_in_view();
    int is_active();
    void set_active();
    void clear_speaker_in_view();
    int holds_slot();
    void set_speaker_in_view();
    void set_holds_slot();
    void clear_holds_slot();
    void clear_avoids_overlap();
    void set_placed_in_slot();
    void clear_placed_in_slot();
    void set_avoids_overlap();

    TWindowFukidasi *find_overlapping_balloon(const NJS_POINT2 *position, const NJS_POINT2 *size, TObject *first);
    TWindowFukidasi *find_overlapping_balloon_in_viewport(const NJS_POINT2 *position, const NJS_POINT2 *size,
                                                          s32 viewport);
    // Window flag 0x400 marks the balloon that loses an overlap (resolve_chat_balloon_overlaps).
    void mark_overlapped();
    void clear_overlapped();
    int is_placed_in_slot();
    int avoids_overlap();
    int is_overlapped();
    s32 check_card_match_enabled(const char *text);
    void sync_display_pos();
    s32 approach(f32 target);
    void get_boundary_offset(s32 angle, f32 *out);
    TWindowFukidasi *find_balloon_overlap_for(TObject *first);
    void rearm_balloon(s32 flags);
    void refresh_rect_placement();
    s32 shift_rect_with_head(NJS_POINT2 *rect, NJS_POINT2 *out);
    s32 rest_balloon(NJS_POINT2 *rect, NJS_POINT2 *out);
    s32 try_place_bubble(NJS_POINT2 *rect, NJS_POINT2 *out);
    // random spot in the client view; true when find_overlapping_balloon_in_viewport returns NULL there
    s32 find_random_free_position(NJS_POINT2 *rect, NJS_POINT2 *out);
    void clamp_text_size(NJS_POINT2 *out);
    s32 is_speech_balloon_ready();
    void show_immediately();
    void set_text(const char *str, s32 flags);
    void open(SymbolChatPayload *payload, s32 flags);

    u8 state; // state_id

    // Bits of balloon_flags.
    enum balloon_flag_id {
        BALLOON_HOLDS_SLOT = 0x1, // placed in one of TWindowCtrl's balloon slots; the destructor releases it
        BALLOON_FIXED_SLOT = 0x2, // opened with flag 0x20: always placed in the fixed slot
        BALLOON_ACTIVE = 0x4,     // fully open: the entries are updated
        BALLOON_TIMED = 0x8,      // opened with flag 0x2: closes when hide_ticks runs out
        BALLOON_CLOSING = 0x10,
        BALLOON_SPEAKER_IN_VIEW = 0x20, // the speaker is on screen and near: the tail is drawn
        BALLOON_PLACED_AT_ONCE = 0x40,  // show_immediately: the balloon does not glide to its place
    };

    u8 balloon_flags; // balloon_flag_id bits
    u8 content_kind;  // content_kind_id
    s8 slot;          // the balloon slot taken from TWindowCtrl (alloc_nearest_free_slot)
    s16 hide_ticks;   // frames left before the balloon starts to close (counts down in STATE_SHOWN)
    u16 speaker_id;   // Speaker entity ID, or NO_ENTITY_ID for no entity.
    char *name;       // speaker name, drawn by draw_name_plate
    f32 scale;
    f32 tail_scale;
    s32 balloon_color;
    f32 balloon_center[2];
    f32 head_position[2];
};

LAYOUT_ASSERT(TWindowFukidasi_fields_offset, offsetof(TWindowFukidasi, state) == 0x70);
LAYOUT_ASSERT(TWindowFukidasi_name_offset, offsetof(TWindowFukidasi, name) == 0x78);
LAYOUT_ASSERT(TWindowFukidasi_scale_offset, offsetof(TWindowFukidasi, scale) == 0x7C);
LAYOUT_ASSERT(TWindowFukidasi_speaker_offset, offsetof(TWindowFukidasi, speaker_id) == 0x76);
LAYOUT_ASSERT(TWindowFukidasi_tail_scale_offset, offsetof(TWindowFukidasi, tail_scale) == 0x80);
LAYOUT_ASSERT(TWindowFukidasi_balloon_center_offset, offsetof(TWindowFukidasi, balloon_center) == 0x88);
LAYOUT_ASSERT(TWindowFukidasi_head_position_offset, offsetof(TWindowFukidasi, head_position) == 0x90);
LAYOUT_ASSERT(TWindowFukidasi_size, sizeof(TWindowFukidasi) == 0x98);

// The balloon's layout: one text record, its text given later.
struct WindowFukidasiLayoutEntries {
    u32 cols;
    u32 rows;
    TextLayoutRecord record;
};

inline void TWindowFukidasi::mark_overlapped() {
    window_flags |= 0x400;
}

inline void TWindowFukidasi::clear_overlapped() {
    window_flags &= ~0x400;
}

inline int TWindowFukidasi::is_placed_in_slot() {
    return ((u32)window_flags >> 9) & 0x1;
}

inline int TWindowFukidasi::is_overlapped() {
    return ((u32)window_flags >> 10) & 0x1;
}

inline s16 TWindowFukidasi::get_client_index() {
    return this->client_index;
}

#endif
