#ifndef PSO_BOSS_OLGAFLOW_TBOSS6TUBE_H
#define PSO_BOSS_OLGAFLOW_TBOSS6TUBE_H

#include "types.h"
#include "pso/system/task/TObject.h"

struct TBoss6PlotFalz;

struct TBoss6Tube : public TObject {
    // state: update_countdown counts frames up to 270, then the warp; activate_warp and start_wobble set the
    // others.
    enum state_id {
        STATE_COUNTDOWN = 0,
        STATE_WARP = 1,
        STATE_WOBBLE = 2,
    };

    // The stretch of tube sections render draws, by where the first form is.
    enum render_mode_id {
        RENDER_MODE_DEFAULT = 0, // -1600 to 2400
        RENDER_MODE_LOWER = 1,   // -4800 to 1600: the first form is below -10
        RENDER_MODE_UPPER = 2,   // -800 to 5600: the first form is above 100
        RENDER_MODE_FULL = 3,    // -4800 to 5600: the DEMO_START and DEMO_DED_T1 scenes
    };

    TBoss6Tube(TObject *parent);
    virtual ~TBoss6Tube();
    // Turns the scroll_phase change since the last call into TBoss6Tube__scroll_delta.
    void update_scroll_delta();
    u32 state;                 // a state_id; run_task: update_countdown, accelerate_scroll_with_sound, update_wobble
    u32 timer;                 // update_countdown's frame count; at 270 it switches to STATE_WARP
    s32 scroll_speed;          // added to scroll_phase each frame
    s32 scroll_phase;          // copied into TBoss6Tube__previous_scroll_phase
    TBoss6PlotFalz *plot_falz; // the parent; render reads its scene state
    virtual void run_task();
    virtual void render();
    static f32 scale_by_const(f32 value);
    static f32 calc_tube_progress(s32 phase);
    static void reset_state();
    void update_wobble();
    void accelerate_scroll();
    void accelerate_scroll_with_sound();
    void update_countdown();
    static TBoss6Tube *create(TObject *parent);
    void activate_warp();
    // Puts run_task in STATE_WOBBLE (update_wobble); TBoss6PlotFalz::free_child calls it.
    void start_wobble();
    static s32 run_task_check_stub();
    static void free_resources();
    static void load_resources();
    static const char *name;
    static s32 previous_scroll_phase;
    static f32 scroll_delta;
};

LAYOUT_ASSERT(TBoss6Tube_size, sizeof(TBoss6Tube) == 0x30);
#endif
