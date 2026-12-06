#ifndef PSO_UI_FRONTEND_TADMCSELECTMCGC_H
#define PSO_UI_FRONTEND_TADMCSELECTMCGC_H
#include "pso/system/task/TObject.h"
#include "types.h"

struct NJS_TEXLIST;

// One textured screen quad: position rect, then texture-coordinate rect
struct McSelectMcQuad {
    f32 x0, y0, x1, y1;
    f32 u0, v0, u1, v1;
};

// run_task: the picture stays hidden until the slot's memory card check (TAdMcCheckGC_check_step) has passed each
// stage.
enum TAdMcSelectMcGC_fade_step {
    MC_SELECT_MC_STEP_WAIT_CARD = 0,         // until the check is past MC_CHECK_STEP_NO_CARD; also re-entered there
    MC_SELECT_MC_STEP_WAIT_PAST_DAMAGED = 1, // until the check is past MC_CHECK_STEP_DAMAGED
    MC_SELECT_MC_STEP_WAIT_PAST_CORRUPT = 2, // until the check is past MC_CHECK_STEP_CORRUPT
    MC_SELECT_MC_STEP_SHOWN = 3,             // alpha 0xFF
};

// Memory card picture of one slot on the memory card select screen
class TAdMcSelectMcGC : public TObject {
public:
    static NJS_TEXLIST *texture_list_ptr;
    static const char *class_name;
    s32 render_direct; // 1 (ctor): drawn outside render pass 1; TAdMcSelectGC clears it
    McSelectMcQuad quads[8];
    u32 alpha;                           // alpha of the picture
    TAdMcSelectMcGC_fade_step fade_step; // follows the slot's memory card check
    s32 pad_128;
    s32 slot; // memory card slot (ctor argument)
    s32 pad_130;

    TAdMcSelectMcGC(TObject *parent, s32 slot);
    virtual ~TAdMcSelectMcGC();
    void draw_status_window();
    virtual void render();
    virtual void run_task();
    static void release_selected_entry();
    static void init_memorycard();
    void set_render_direct(s32 v); // stores render_direct; defined in TAdMcSelectGC.cpp
};

LAYOUT_ASSERT(TAdMcSelectMcGC_size, sizeof(TAdMcSelectMcGC) == 0x134);

#endif
