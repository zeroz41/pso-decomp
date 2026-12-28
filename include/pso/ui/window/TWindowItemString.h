#ifndef PSO_UI_WINDOW_TWINDOWITEMSTRING_H
#define PSO_UI_WINDOW_TWINDOWITEMSTRING_H

#include "types.h"
#include "pso/ui/window/TWindowItemCursor.h"

struct WindowDrawContext;
struct TextLayoutRecord;

// A text label part of a window entry list (LAYOUT_RECORD_TEXT in init_window_layout_entries): filled by
// set_text_entry_string, revealed by update and drawn by render.
class TWindowItemString : public TWindowItemCursor {
public:
    f32 depth;      // added to the context depth for the text scale
    f32 reveal_pos; // characters revealed so far; a huge value = fully shown
    char *text;
    s32 color;
    f32 reveal_step; // reveal_pos growth per tick

    TWindowItemString(TextLayoutRecord *rec, s32 client);
    virtual ~TWindowItemString();
    virtual void update();
    virtual void render(WindowDrawContext *context);
    // Sets width and height from the text, wrapping lines at max_width.
    void measure_text(f32 max_width);
    char *get_text();
    // Shows the whole text at once (reveal_pos = 900000).
    void reveal_all();
    // Flag 0x10: render drew the text to its end.
    int is_fully_shown();
    // Shows the name of the player with client_id in its name colour (red while dead); hides the entry
    // when there is no such active player.
    void show_player_name(s32 client_id);
    void set_text_entry_string(const char *str, s32 flags);
};

LAYOUT_ASSERT(TWindowItemString_size, sizeof(TWindowItemString) == 0x2C);

inline char *TWindowItemString::get_text() {
    return text;
}

// Measures a text entry on one line: no wrap width.
inline void measure_message_text_width_default(TWindowItemString *entry) {
    entry->measure_text(1000000.0f);
}

#endif
