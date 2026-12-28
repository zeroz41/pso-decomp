#ifndef PSO_UI_CHAT_TWINDOWSUBSYMBOLCHATPARTSSET_H
#define PSO_UI_CHAT_TWINDOWSUBSYMBOLCHATPARTSSET_H

#include <stddef.h>
#include "types.h"

class WindowHeading;
#include "pso/ui/chat/TWindowChatSymbol.h"

struct TWindowSubStatusDisp;
struct SymbolChatPart;
struct WindowDrawContext;

class TWindowBase;

// TWindowSubSymbolChatPartsSet::selection_mode: what the cursor places. A face part goes anywhere on
// the 64x64 face (with an optional mirrored twin); an object part goes in one of the four corners
// (SymbolChatPayload::object_parts).
enum symbol_chat_parts_set_mode_id {
    SYMBOL_CHAT_PARTS_SET_ADD_FACE_PART = 0,    // start_face_part_placement
    SYMBOL_CHAT_PARTS_SET_ADD_OBJECT_PART = 1,  // start_object_part_placement
    SYMBOL_CHAT_PARTS_SET_MOVE_FACE_PART = 2,   // start_part_move
    SYMBOL_CHAT_PARTS_SET_MOVE_OBJECT_PART = 3, // start_part_move
};

struct TWindowSubSymbolChatPartsSet : public TWindowChatSymbol {
    static const char *class_name;
    TWindowSubSymbolChatPartsSet(const NJS_POINT2 *position, s16 index, s32 *flip_u, s32 *flip_v);
    virtual ~TWindowSubSymbolChatPartsSet();
    void update_part_sprites();
    s32 is_active();
    s32 get_cursor_pos();
    s32 get_cursor_x();
    s32 is_cancelled();
    void start_object_part_placement(s8 *color);
    s32 start_part_move(s8 *color, s32 *mirror_mode);
    void start_face_part_placement(s32 *mirror_mode);
    virtual void render();
    u8 result_flags;
    s8 selection_mode;
    s16 cursor_x;
    s16 cursor_y;
    s16 part_id;
    s8 *color_out;
    s32 first_part_index;
    s32 second_part_index;
    s32 *flip_u_out;
    s32 *flip_v_out;
    s32 *mirror_mode_out;
    WindowHeading *heading_display;
    void draw_selected_part_cursor(WindowDrawContext *ctx);
    void handle_cancel();
    void handle_decide();
    void toggle_selected_part();
    void handle_cursor_input();
    virtual void run_task();
    f32 offset_x;
    f32 offset_y;
    f32 scale;
    // Reads symbol_chat_parts_color_table.
    static int get_parts_color(int index);
    static void set_pos(TWindowItemTexture *sprite, s16 x, s16 y);
    static void set_part_sprite(TWindowItemTexture *sprite, s16 id, s32 flip_u, s32 flip_v);
    TWindowItemTexture *get_entry_offset_d(s32 sel);
    TWindowItemTexture *get_parts_entry(s32 index);
    // The slot's part sprite: setup_part_sprites gives it the part's texture, colour and UV cell.
    TWindowItemTexture *get_part_sprite(int index);
    static void setup_part_sprites(TWindowItemTexture *part_sprite, TWindowItemTexture *alternate,
                                   TWindowItemTexture *shortcut_icon, u16 code, s32 color, s32 flip_u, s32 flip_v,
                                   s32 uv_index);
};

class TWindowBase;
TWindowItemTexture *get_shortcut_icon_entry(TWindowBase *window, s32 index);

LAYOUT_ASSERT(TWindowSubSymbolChatPartsSet_size, sizeof(TWindowSubSymbolChatPartsSet) == 0x98);

inline s32 TWindowSubSymbolChatPartsSet::get_cursor_pos() {
    return cursor_y;
}

inline s32 TWindowSubSymbolChatPartsSet::get_cursor_x() {
    return cursor_x;
}

inline s32 TWindowSubSymbolChatPartsSet::is_active() {
    return this->result_flags & 1;
}

inline s32 TWindowSubSymbolChatPartsSet::is_cancelled() {
    return result_flags & 2;
}

#endif
