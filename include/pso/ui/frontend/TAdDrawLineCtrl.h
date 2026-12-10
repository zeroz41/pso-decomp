#ifndef PSO_UI_FRONTEND_TADDRAWLINECTRL_H
#define PSO_UI_FRONTEND_TADDRAWLINECTRL_H
#include "pso/system/task/TObject.h"
#include <stddef.h>
#include "types.h"

struct DrawLineRecord;

struct DrawLineKey {
    s32 key;
    s32 line_index;
};

struct DrawLineGroup {
    s32 key_count;
    DrawLineKey *keys;
    DrawLineRecord *lines;
};

void free_draw_line_task_resource();
void load_draw_line_task_resource();

// Relocated AdDrawLineTask.prs root; one group per controller.
extern DrawLineGroup *draw_line_task_data;

LAYOUT_ASSERT(DrawLineKeySize, sizeof(DrawLineKey) == 8);
LAYOUT_ASSERT(DrawLineGroupSize, sizeof(DrawLineGroup) == 12);

class TAdDrawLineCtrl : public TObject {
public:
    static const char *class_name;
    TAdDrawLineCtrl(TObject *parent, DrawLineGroup *data, f32 depth);
    virtual ~TAdDrawLineCtrl();
    void start_lines_for_key(s32);
    void set_depth_all_nodes(f32);
    void start_line(s32);
    virtual void run_task();
    virtual void render();
    void set_render_mode(s32 mode); // stores render_mode; defined in TAdMcSelectGC.cpp
    DrawLineGroup *line_data;
    TObject *child_root;
    f32 line_depth;
    s32 render_mode;
};

LAYOUT_ASSERT(TAdDrawLineCtrlSize, sizeof(TAdDrawLineCtrl) == 0x2C);
LAYOUT_ASSERT(TAdDrawLineCtrlDataOffset, offsetof(TAdDrawLineCtrl, line_data) == 0x1C);
LAYOUT_ASSERT(TAdDrawLineCtrlRootOffset, offsetof(TAdDrawLineCtrl, child_root) == 0x20);
LAYOUT_ASSERT(TAdDrawLineCtrlDepthOffset, offsetof(TAdDrawLineCtrl, line_depth) == 0x24);
LAYOUT_ASSERT(TAdDrawLineCtrlModeOffset, offsetof(TAdDrawLineCtrl, render_mode) == 0x28);

TAdDrawLineCtrl *create_draw_line_ctrl(TObject *parent, s32 group_index, f32 depth);

#endif
