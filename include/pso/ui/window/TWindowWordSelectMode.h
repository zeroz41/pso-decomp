#ifndef PSO_UI_WINDOW_TWINDOW_WORD_SELECT_MODE_H
#define PSO_UI_WINDOW_TWINDOW_WORD_SELECT_MODE_H
#include "types.h"
#include "pso/ui/window/TWindowBase.h"

// The three-row mode indicator owned by the Word Select window.
class TWindowDD_WS_Func : public TWindowBase {
public:
    TWindowDD_WS_Func();
    virtual ~TWindowDD_WS_Func();
    virtual void run_task();
    virtual void render();
    s32 get_selected_row();
    void hide_selection();
    static TWindowDD_WS_Func *create();
    void set_clamped_selection(s32 clamped_selection);
    void handle_input();
    void set_clamped_page(s32 clamped_page);
    s32 highlight_hidden; // nonzero hides the selected row's highlight
    s32 grey_row_count;   // rows below this index draw grey, the rest white
    s32 selected_row;
};

LAYOUT_ASSERT(TWindowDD_WS_Func_size, sizeof(TWindowDD_WS_Func) == 0x6C);

LAYOUT_ASSERT(TWindowDD_WS_Func_highlight_hidden, offsetof(TWindowDD_WS_Func, highlight_hidden) == 0x60);
LAYOUT_ASSERT(TWindowDD_WS_Func_grey_row_count, offsetof(TWindowDD_WS_Func, grey_row_count) == 0x64);
LAYOUT_ASSERT(TWindowDD_WS_Func_selected_row, offsetof(TWindowDD_WS_Func, selected_row) == 0x68);

#endif
