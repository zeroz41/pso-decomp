#ifndef PSO_SYSTEM_TSCREENFADECONTROLLER_H
#define PSO_SYSTEM_TSCREENFADECONTROLLER_H
#include "types.h"
#include "pso/system/task/TObject.h"
#include "pso/render/RgbaColor.h"

class TScreenFadeController : public TObject {
public:
    enum mode_id {
        MODE_IDLE = 0,
        MODE_FADE_IN = 1,          // step_fade_opacity_decrease
        MODE_FADE_OUT = 2,         // step_fade_opacity_increase
        MODE_HALF_FADE_UNUSED = 3, // tick_fade_counter: fades to alpha 128; nothing sets it
    };

    TScreenFadeController(TObject *parent);
    virtual ~TScreenFadeController();
    virtual void run_task();
    virtual void render();
    void step_fade_opacity_decrease();
    void step_fade_opacity_increase();
    void tick_fade_counter();
    f32 alpha; // 0 to 255, like TScreenFade::alpha

    union {
        u32 packed_color; // color as one word
        RgbaBytes color;
    };

    mode_id mode;
    void (*callback)(); // called once the fade ends
};

LAYOUT_ASSERT(TScreenFadeController_size, sizeof(TScreenFadeController) == 0x2C);
TScreenFadeController::mode_id get_quest_thread_state();

#endif
