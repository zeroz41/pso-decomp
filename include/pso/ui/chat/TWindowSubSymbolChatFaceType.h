#ifndef PSO_UI_CHAT_TWINDOWSUBSYMBOLCHATFACETYPE_H
#define PSO_UI_CHAT_TWINDOWSUBSYMBOLCHATFACETYPE_H

#include <stddef.h>
#include "types.h"

class WindowHeading;

struct NJS_POINT2;
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowLayoutRecord.h"

struct TWindowSubStatusDisp;
struct WindowDrawContext;

struct TWindowSubSymbolChatFaceType : public TWindowBase {
    static const char *class_name;
    TWindowSubSymbolChatFaceType(const NJS_POINT2 *position, s8 *chat_color);
    virtual ~TWindowSubSymbolChatFaceType();
    void update_parts_entries();
    void handle_input();
    s32 is_open();
    s32 is_cancelled();
    s32 get_face_index();
    virtual void render();
    virtual void run_task();
    u8 result_flags;
    u8 cursor_col;
    u8 cursor_row;
    u8 _pad63[0x1];
    s8 *color; // Borrowed symbol chat colour byte.
    WindowHeading *status_disp;
    void close_when_chat_closed();
    void confirm_selection();
    void draw_face_selection(WindowDrawContext *context);
};

LAYOUT_ASSERT(TWindowSubSymbolChatFaceType_size, sizeof(TWindowSubSymbolChatFaceType) == 0x6C);

LAYOUT_ASSERT(FaceType_color, offsetof(TWindowSubSymbolChatFaceType, color) == 0x64);
LAYOUT_ASSERT(FaceType_heading, offsetof(TWindowSubSymbolChatFaceType, status_disp) == 0x68);

void draw_selection_corners(WindowDrawContext *ctx, f32 *pos, f32 size, f32 amp);

// symbol_chat_face_type_layout_entries, the layout table
// symbol_chat_face_type_window_layout points at (a 2x2 grid of face-type sprites).
struct SymbolChatFaceTypeWindowLayout {
    u32 cols;
    u32 rows;
    SpritePartLayoutRecord rec[4];
};

inline s32 TWindowSubSymbolChatFaceType::is_open() {
    return this->result_flags & 1;
}

inline s32 TWindowSubSymbolChatFaceType::is_cancelled() {
    return result_flags & 2;
}

#endif
