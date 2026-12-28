#ifndef PSO_UI_WINDOW_TWINDOWMESETA_H
#define PSO_UI_WINDOW_TWINDOWMESETA_H

#include "types.h"
#include "pso/ui/window/TWindowBase.h"
#include "pso/ui/window/WindowLayoutRecord.h"

struct TWindowMeseta : public TWindowBase {
    static WindowDescriptor window_descriptor;
    TWindowMeseta(const NJS_POINT2 *position, s32 client, const char *text);
    virtual ~TWindowMeseta();
    static const char *class_name;
    virtual void render();
    f32 width;
    u32 client;
    u32 meseta;
    f32 draw_scale[2];
    void run_task();
    s32 get_meseta_value();
    void draw_value(WindowDrawContext *context);
    void set_value(s32 value);
};

LAYOUT_ASSERT(TWindowMeseta_scale_offset, offsetof(TWindowMeseta, draw_scale) == 0x6C);
LAYOUT_ASSERT(TWindowMeseta_size, sizeof(TWindowMeseta) == 0x74);

// window_meseta_layout_entries, the layout table TWindowMeseta::window_descriptor points at
// (a label and the meseta counter, then an all-zero record).
struct MesetaWindowLayout {
    u32 cols;
    u32 rows;
    TextLayoutRecord rec_0;
    ValueLayoutRecord rec_1;
    TextLayoutRecord rec_2;
};

struct TWindowMeseta;
TWindowMeseta *create_meseta_window(s32 client);

#endif
