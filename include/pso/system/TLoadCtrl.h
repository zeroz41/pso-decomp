#ifndef PSO_SYSTEM_TLOADCTRL_H
#define PSO_SYSTEM_TLOADCTRL_H

#include "types.h"
#include "pso/system/task/TObject.h"

class TAdFadeGC;

// The loading screens: start_loading's mode, kept in loading_mode.
enum LoadingScreen {
    LOADING_SCREEN_NOW_LOADING = 0,
    LOADING_SCREEN_QUEST = 1,
    // start_loading picks FLOOR_BACK or FLOOR_FORWARD from select_area_entrance, or NOW_LOADING when the
    // entrance is neither.
    LOADING_SCREEN_FLOOR = 2,
    // The floor-load tube to an earlier floor, and to the same or a later one.
    LOADING_SCREEN_FLOOR_BACK = 3,
    LOADING_SCREEN_FLOOR_FORWARD = 4,
};

struct TLoadCtrl : public TObject {
    TLoadCtrl(TObject *parent);
    virtual ~TLoadCtrl();
    // Nonzero: run_task polls the controllers and the keyboard while loading.
    s32 m_poll_input;
    // Frames since the loader started; the loading screen appears on the second.
    s32 m_frame_count;
    virtual void render();
    virtual void run_task();
    static void cleanup_scene();
    static void start_loading(u32 mode);
    static void poll_default();
    static void step();
    static void set_poll_input(s32 poll_input);
    // Whether a loader is running.
    static BOOL is_loading();

    // The running loader, NULL when none is.
    static TLoadCtrl *instance;
    // The LoadingScreen start_loading picked.
    static s32 loading_mode;
    static const char *class_name;
};

LAYOUT_ASSERT(TLoadCtrl_size, sizeof(TLoadCtrl) == 0x24);

// The fade task the loader started; cleared once it is queued for destruction.
extern TAdFadeGC *load_ctrl_fade_task;
#endif
