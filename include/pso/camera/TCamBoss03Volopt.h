#ifndef PSO_CAMERA_TCAMBOSS03VOLOPT_H
#define PSO_CAMERA_TCAMBOSS03VOLOPT_H

#include "types.h"
#include "pso/camera/TCamera.h"

// CAMERA_MODE_VOL_OPT, the Vol Opt fight: looks at TBoss3Volopt::get_camera_focus
// from 30 units behind player 0.
class TCamBoss03Volopt : public TCamera {
public:
    TCamBoss03Volopt();
    virtual ~TCamBoss03Volopt();
    virtual void run_task();
    static TCamera *create();
};

LAYOUT_ASSERT(TCamBoss03Volopt_size, sizeof(TCamBoss03Volopt) == 0x6C);

#endif
