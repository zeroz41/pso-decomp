#ifndef PSO_UI_CHAT_TWINDOWSUBSYMBOLCHATHELP_H
#define PSO_UI_CHAT_TWINDOWSUBSYMBOLCHATHELP_H

#include <stddef.h>
#include "types.h"
#include "pso/ui/window/TWindowBase.h"

struct TWindowSubSymbolChatHelp : public TWindowBase {
    static const char *class_name;
    TWindowSubSymbolChatHelp(s8 *color, s32 *mirror_mode_flag);
    virtual ~TWindowSubSymbolChatHelp();
    void draw_help_entry(struct WindowDrawContext *context, s32 row, s32 color);
    void draw_color_palette(struct WindowDrawContext *context);
    void draw_help_icon(struct WindowDrawContext *context, s32 row, s32 color);
    static int get_chat_help_color(int index);
    s8 feature_flags;
    u8 _pad61[0x3];
    // Borrowed colour, mirror mode and optional flip targets.
    s8 *color_selection;
    s32 *mirror_mode;
    s32 *flip_u;
    s32 *flip_v;
    void disable_color_change();
    void disable_flip();
    void set_flip_targets(s32 *flip_u_flag, s32 *flip_v_flag);
    void enable_add_part();
    void disable_add_part();
    void enable_color_change();
    void draw_help_entries(struct WindowDrawContext *context);
    void handle_toggle_input();
    void handle_color_input();
    virtual void render();
    virtual void run_task();
};

LAYOUT_ASSERT(TWindowSubSymbolChatHelp_size, sizeof(TWindowSubSymbolChatHelp) == 0x74);

LAYOUT_ASSERT(TWindowSubSymbolChatHelp_color_selection_offset,
              offsetof(TWindowSubSymbolChatHelp, color_selection) == 0x64);
LAYOUT_ASSERT(TWindowSubSymbolChatHelp_flip_v_offset, offsetof(TWindowSubSymbolChatHelp, flip_v) == 0x70);

struct HelpEntryUv {
    f32 u, v;
};

struct HelpIconUv {
    f32 u, v;
};

inline void TWindowSubSymbolChatHelp::disable_color_change() {
    feature_flags &= ~2;
}

inline void TWindowSubSymbolChatHelp::disable_flip() {
    feature_flags &= ~4;
}

inline void TWindowSubSymbolChatHelp::set_flip_targets(s32 *flip_u_flag, s32 *flip_v_flag) {
    flip_u = flip_u_flag;
    flip_v = flip_v_flag;
    feature_flags |= 4;
}

inline void TWindowSubSymbolChatHelp::disable_add_part() {
    feature_flags &= ~1;
}

inline void TWindowSubSymbolChatHelp::enable_add_part() {
    feature_flags |= 1;
}

inline void TWindowSubSymbolChatHelp::enable_color_change() {
    feature_flags |= 2;
}

#endif
