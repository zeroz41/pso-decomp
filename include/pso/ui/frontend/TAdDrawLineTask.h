#ifndef PSO_UI_FRONTEND_TADDRAWLINETASK_H
#define PSO_UI_FRONTEND_TADDRAWLINETASK_H

#include "pso/system/task/TObject.h"

class TAdDrawLineCtrl;

union DrawLineColor {
    u32 value;
    struct {
        u8 alpha;
        u8 red;
        u8 green;
        u8 blue;
    } channels;
};

struct DrawLineVertex {
    f32 x;
    f32 y;
    f32 w;
    DrawLineColor color;
};

struct DrawLineRecord {
    s32 key;
    DrawLineVertex start;
    DrawLineVertex end;
    f32 speed;
    f32 width;
};

class TAdDrawLineTask : public TObject {
public:
    static const char *class_name;
    TAdDrawLineTask(TObject *parent, const DrawLineRecord *record, TAdDrawLineCtrl *controller);
    virtual ~TAdDrawLineTask();
    virtual void render();
    virtual void run_task();
    void set_depth(f32 depth);

    TAdDrawLineCtrl *controller;
    DrawLineRecord line;
    f32 frame;
    f32 duration;
    f32 step_x;
    f32 step_y;
    f32 step_w;
    DrawLineColor color_step;
    DrawLineVertex vertices[4];
    DrawLineColor color;
    f32 half_width_x;
    f32 half_width_y;
};

// Copies one DrawLineRecord field by field (defined in RelocatedFileRoot.cpp).
extern "C" void copy_draw_line_record(DrawLineRecord *destination, const DrawLineRecord *source);

TAdDrawLineTask *create_draw_line_task(TObject *parent, const DrawLineRecord *record, TAdDrawLineCtrl *controller);
// Copies one DrawLineVertex (position, w and colour) from source to destination.
void copy_line_vertex(void *destination, void *source);

LAYOUT_ASSERT(DrawLineRecordSize, sizeof(DrawLineRecord) == 0x2C);

LAYOUT_ASSERT(TAdDrawLineTaskSize, sizeof(TAdDrawLineTask) == 0xB0);

#endif
