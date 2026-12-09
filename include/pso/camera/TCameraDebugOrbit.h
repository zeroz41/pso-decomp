#ifndef PSO_CAMERA_TCAMERADEBUGORBIT_H
#define PSO_CAMERA_TCAMERADEBUGORBIT_H
#include "types.h"
#include "pso/camera/TCamera.h"

// CAMERA_MODE_DEBUG_ORBIT: orbits its target, turned by the second controller's stick;
// its buttons BUTTON_L and BUTTON_R move it out and in.
class TCamFree : public TCamera {
public:
    TCamFree();
    virtual ~TCamFree();
    static TCamera *create();
    virtual void run_task();
    f32 distance; // from the target, 10 to 300
};

LAYOUT_ASSERT(TCamFree_size, sizeof(TCamFree) == 0x70);

#endif
