#ifndef PSO_UI_WINDOW_TWINDOWSUBQUESTBOARDSELECT_H
#define PSO_UI_WINDOW_TWINDOWSUBQUESTBOARDSELECT_H

#include "types.h"

class WindowHeading;
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowLayoutRecord.h"

struct TWindowSubStatusDisp;

struct TWindowSubQuestBoardSelect : public TWindowBase {
    static WindowDescriptor window_parameters;
    TWindowSubQuestBoardSelect();
    virtual ~TWindowSubQuestBoardSelect();
    static const char *class_name;
    void update_slot_display_flags();
    s32 get_slot_flag(s8 slot);
    int is_shortcut_active();
    void clear_decided();
    void update_slot_title();
    int is_open();
    int is_cancelled();
    u8 get_page_index();
    virtual void render();
    s8 state_flags;
    s8 slot;
    u8 _pad62[0x2];
    WindowHeading *status_disp;
    void handle_cancel();
    void handle_decide();
    void select_next();
    void handle_page_input();
    void draw_selection_leader_line(WindowDrawContext *ctx);
    virtual void run_task();
};

LAYOUT_ASSERT(TWindowSubQuestBoardSelect_size, sizeof(TWindowSubQuestBoardSelect) == 0x68);

// window_sub_quest_board_select_layout_entries, the layout table
// TWindowSubQuestBoardSelect::window_parameters points at (two text entries, six slot sprites).
struct SubQuestBoardSelectWindowLayout {
    u32 cols;
    u32 rows;
    TextLayoutRecord text[2];
    SpritePartLayoutRecord slot[6];
};

inline void TWindowSubQuestBoardSelect::clear_decided() {
    state_flags &= ~1;
}

#endif
