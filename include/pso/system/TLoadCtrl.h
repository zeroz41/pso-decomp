#ifndef PSO_SYSTEM_TLOADCTRL_H
#define PSO_SYSTEM_TLOADCTRL_H

#include "types.h"
#include "pso/system/task/TObject.h"

class TAdFadeGC;

struct TLoadCtrl : public TObject {
    // loading_mode: which loading screen and loading music start_loading sets up.
    enum loading_mode_id {
        LOADING_MODE_NOW_LOADING = 0, // TNowLoading
        LOADING_MODE_QUEST = 1,       // TAdLoadQuestGC
        // Only passed to start_loading: picks LOADING_MODE_FLOOR_MAP1/MAP2 by the area entrance, else
        // LOADING_MODE_NOW_LOADING.
        LOADING_MODE_FLOOR = 2,
        LOADING_MODE_FLOOR_MAP1 = 3, // TAdFloorLoadGC: the tube to an earlier floor
        LOADING_MODE_FLOOR_MAP2 = 4, // TAdFloorLoadGC: the tube to the same or a later floor
    };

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
    static loading_mode_id loading_mode;
    static const char *class_name;
};

LAYOUT_ASSERT(TLoadCtrl_size, sizeof(TLoadCtrl) == 0x24);

// The fade task the loader started; cleared once it is queued for destruction.
extern TAdFadeGC *load_ctrl_fade_task;
#endif
