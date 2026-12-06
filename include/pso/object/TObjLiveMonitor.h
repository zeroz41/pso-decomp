#ifndef PSO_OBJECT_TOBJLIVEMONITOR_H
#define PSO_OBJECT_TOBJLIVEMONITOR_H

#include "pso/system/task/TObject.h"
#include "pso/system/NinjaTypes.h"
#include "types.h"

// TObjLiveMonitor::screen. choose_next_screen picks one at random (PICTURE_1 to _3 in split screen); NONE until the
// first pick draws nothing.
enum TObjLiveMonitor_screen {
    LIVE_MONITOR_SCREEN_LIVE_CAMERA = 0, // the live camera's picture (TObjLiveCameraCtrl)
    LIVE_MONITOR_SCREEN_PICTURE_1 = 1,   // texture slots 0-2, a slot every 3 frames
    LIVE_MONITOR_SCREEN_PICTURE_2 = 2,   // texture slots 3-5, a slot every 90 frames
    LIVE_MONITOR_SCREEN_PICTURE_3 = 3,   // texture slots 6-10, a slot every 3 frames
    LIVE_MONITOR_SCREEN_PLAYER_VIEW = 4, // the captured player's view
    LIVE_MONITOR_SCREEN_NONE = 5,
};

// The big monitor of the Gol Dragon arena: every few seconds it picks another screen.
class TObjLiveMonitor : public TObject {
public:
    static void free_resources();
    static void load_resources();
    TObjLiveMonitor(TObject *parent);
    virtual ~TObjLiveMonitor();
    void choose_next_screen();
    int render_live_monitor_screen();
    virtual void run_task();
    virtual void render();
    static void *create(TObject *parent);

    NJS_OBJECT *model;
    NJS_TEXLIST *texlist; // set_texlist before drawing a picture
    TObjLiveMonitor_screen screen;
    s32 screen_timer; // frames until choose_next_screen picks another screen
};

// The static resource hooks of the live camera controllers: clear the
// controller slots, and nothing.
void reset_live_camera_ctrl_globals(void);
void release_live_camera_ctrl_globals(void);

#endif
