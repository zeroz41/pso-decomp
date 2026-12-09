#ifndef PSO_CAMERA_TCAMERAWATCHPLAYER_H
#define PSO_CAMERA_TCAMERAWATCHPLAYER_H
#include "types.h"
#include "pso/camera/TCamera.h"

// CAMERA_MODE_WATCH_PLAYER: looks at player 0 from the position the camera params give.
class TCamPointPlayer : public TCamera {
public:
    TCamPointPlayer();
    virtual ~TCamPointPlayer();
    static TCamera *create();
    virtual void apply_camera_params(s32 pass);
    virtual void run_task();
};

LAYOUT_ASSERT(TCamPointPlayer_size, sizeof(TCamPointPlayer) == 0x6C);

#endif
