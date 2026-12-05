#ifndef PSO_CAMERA_TCAMERAORBIT_H
#define PSO_CAMERA_TCAMERAORBIT_H
#include "types.h"
#include "pso/camera/TCameraController.h"

struct ControllerInputContext;

// CAMERA_MODE_ORBIT: orbits player 0, starting behind it. While the first
// controller holds BUTTON_X its stick turns the camera and BUTTON_L/BUTTON_R move it
// out and in.
class TCameraOrbit : public TCameraController {
public:
    TCameraOrbit();
    virtual ~TCameraOrbit();
    static TCameraController *create();
    void update_orbit_camera();
    void reset_behind_player();
    // Aims the camera 10 above player 0.
    void follow_player0();
    virtual void reset_state();
    virtual void run_task();
    ControllerInputContext *pad;
    f32 distance; // from player 0, 15 to 1000
};

LAYOUT_ASSERT(TCameraOrbit_size, sizeof(TCameraOrbit) == 0x74);

#endif
