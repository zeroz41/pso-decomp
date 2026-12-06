#ifndef PSO_UI_FRONTEND_TADPLYPLTANIMCTRLGC_H
#define PSO_UI_FRONTEND_TADPLYPLTANIMCTRLGC_H

#include "types.h"
#include "pso/system/task/TObject.h"

// Screen position of the player plates
struct PlyPltAnimVec2 {
    f32 x, y;
};

class TAdPlyPltAnimGC;

enum TAdPlyPltAnimCtrlGC_state {
    PLY_PLT_ANIM_CTRL_STATE_IDLE = 0,
    // Each waits for its entry of ply_plt_anim_time_threshold_table, then starts that plate's animation.
    PLY_PLT_ANIM_CTRL_STATE_START_PLATE_0 = 1,
    PLY_PLT_ANIM_CTRL_STATE_START_PLATE_1 = 2,
    PLY_PLT_ANIM_CTRL_STATE_START_PLATE_2 = 3,
    PLY_PLT_ANIM_CTRL_STATE_START_PLATE_3 = 4,
    PLY_PLT_ANIM_CTRL_STATE_START_PLATE_4 = 5,
    PLY_PLT_ANIM_CTRL_STATE_WAIT_END = 6, // until frame 27
    PLY_PLT_ANIM_CTRL_STATE_DONE = 7,
};

struct TAdPlyPltAnimCtrlGC : public TObject {
    static const char *class_name;
    TAdPlyPltAnimCtrlGC(TObject *parent);
    virtual ~TAdPlyPltAnimCtrlGC();
    virtual void render();
    TAdPlyPltAnimCtrlGC_state state;
    u32 frame;
    PlyPltAnimVec2 plate_position;
    static void render(void *self);
    void init(void *a1);
    virtual void run_task();
    static TAdPlyPltAnimCtrlGC *get_instance(TObject *parent);
    s32 is_plate_animation_running();
    static TAdPlyPltAnimGC *get_table_value(int index);
};

LAYOUT_ASSERT(TAdPlyPltAnimCtrlGC_size, sizeof(TAdPlyPltAnimCtrlGC) == 0x2C);

extern TAdPlyPltAnimCtrlGC *plyplt_anim_ctrl_instance;

void reset_plate_animations(TAdPlyPltAnimCtrlGC *ctrl);

// Whether every bit of `mask` is set in the flag word.
s32 test_flags_all(s32 *flags, s32 mask);

#endif
