#ifndef PSO_BOSS_TBOSS2TUNNEL_DOOR_H
#define PSO_BOSS_TBOSS2TUNNEL_DOOR_H
#include "types.h"
#include "pso/boss/derolle/TObjBoss2Common.h"
#include "pso/system/task/TObject.h"

class TBoss2Tunnel_Door : public TObject, public TObjBoss2Common {
public:
    TBoss2Tunnel_Door(TObject *parent);
    virtual ~TBoss2Tunnel_Door();
    virtual void run_task();
    // TObjBoss2Tunnel creates it when the brake starts: after 30 frames it slides the two
    // NJS_OBJECTs clear_target_flags picked 1 unit apart per frame, up to 70.
    s32 frame;
    f32 slide;
};

LAYOUT_ASSERT(TBoss2Tunnel_Door_size, sizeof(TBoss2Tunnel_Door) == 0x24);

#endif
