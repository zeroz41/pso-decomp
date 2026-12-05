#ifndef PSO_CAMERA_TCAMERADEBUGORBIT_H
#define PSO_CAMERA_TCAMERADEBUGORBIT_H
#include "types.h"
#include "pso/camera/TCameraController.h"

// CAMERA_MODE_DEBUG_ORBIT: orbits its target, turned by the second controller's stick;
// its buttons BUTTON_L and BUTTON_R move it out and in.
class TCameraDebugOrbit : public TCameraController {
public:
    TCameraDebugOrbit();
    virtual ~TCameraDebugOrbit();
    static TCameraController *create();
    virtual void run_task();
    f32 distance; // from the target, 10 to 300
};

LAYOUT_ASSERT(TCameraDebugOrbit_size, sizeof(TCameraDebugOrbit) == 0x70);

#endif
