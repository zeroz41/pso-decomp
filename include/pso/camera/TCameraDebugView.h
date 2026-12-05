#ifndef PSO_CAMERA_TCAMERADEBUGVIEW_H
#define PSO_CAMERA_TCAMERADEBUGVIEW_H
#include "types.h"
#include "pso/camera/TCameraController.h"

// CAMERA_MODE_DEBUG_VIEW: orbits get_demo_camera_position(), driven by the third
// controller: BUTTON_X held turns it with the stick, BUTTON_Y held moves it in and out
// with BUTTON_UP/BUTTON_DOWN, and BUTTON_Z held shows the projection angle ("PERS = %d") and
// changes it with BUTTON_L/BUTTON_R.
class TCameraDebugView : public TCameraController {
public:
    TCameraDebugView();
    virtual ~TCameraDebugView();
    static TCameraController *create();
    virtual void run_task();
    // The eye of the current demo camera, or the origin without one.
    static Vec get_demo_camera_position();
    f32 distance; // from the target, 20 to 400
};

LAYOUT_ASSERT(TCameraDebugView_size, sizeof(TCameraDebugView) == 0x70);

#endif
