#include "types.h"
#include "pso/render/ColorLineList.h"
#include "pso/render/render_util.h"

#include "pso/ui/window/TWindowCtrlMain.h"
#include "pso/boss/darkfalz/TBoss4Fade.h"
#include "pso/system/task/TMainTask.h"

// The 640x480 screen corners the fade quad is drawn over.
NJS_POINT2 TBoss4Fade::fullscreen_vertices[4] = {
    { 0.0f, 0.0f },
    { 640.0f, 0.0f },
    { 640.0f, 480.0f },
    { 0.0f, 480.0f },
};

const char *TBoss4Fade::name = "TBoss4Fade";

// The fade runs under the window controller, or under tl_clipout when there is none.
TBoss4Fade *create_boss4_fade() {
    TObject *parent = TWindowCtrlMain::get_instance();
    if (parent == NULL) {
        parent = tl_clipout;
    }
    return new TBoss4Fade(parent);
}

TBoss4Fade::TBoss4Fade(TObject *parent) : TObject(parent) {
    m_name = TBoss4Fade::name;
    frames[0].active = 0;
    frames[1].active = 0;
    write_index = 0;
}

TBoss4Fade::~TBoss4Fade() {}

void TBoss4Fade::run_task() {
    write_index ^= 1;
    frames[write_index].active = 0;
}

void TBoss4Fade::render() {
    u32 c;
    int first_slot;
    FadeStrip q;
    s32 i = write_index ^ 1;
    if (frames[i].active != 0) {
        c = (frames[i].color & (~0xFF000000)) | (((u32)(255.0f * frames[i].alpha)) << 24);
        q.col = q.colors;
        q.colors[3].color = c;
        q.colors[2].color = c;
        first_slot = 0;
        q.colors[1].color = c;
        q.colors[first_slot].color = c;
        q.tex = NULL;
        q.num = 4;
        q.p = TBoss4Fade::fullscreen_vertices;
        set_depth_buffer_settings_1();
        draw_strip_swap_color(&q, 4, 6, -1.0f);
        restore_saved_depth_alpha_state();
    }
}

void TBoss4Fade::set_fade(s32 color, f32 alpha) {
    frames[write_index].active = 1;
    frames[write_index].color = color;
    frames[write_index].alpha = alpha;
}
