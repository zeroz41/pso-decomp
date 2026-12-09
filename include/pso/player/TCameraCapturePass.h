#ifndef PSO_PLAYER_TCAMERACAPTUREPASS_H
#define PSO_PLAYER_TCAMERACAPTUREPASS_H
#include "types.h"
#include "pso/system/task/TObject.h"

// One of the two camera capture passes TLobby::create_tasks starts: flags 1 draws the captured
// overlay over the screen, flags 0 captures the viewport into the capture texture.
class TEffFrameBufTask : public TObject {
public:
    TEffFrameBufTask(TObject *parent, s32 flags);
    virtual ~TEffFrameBufTask();
    virtual void render_shadows();
    virtual void render();
    virtual void run_task();
    s32 flags;
};

LAYOUT_ASSERT(TEffFrameBufTask_size, sizeof(TEffFrameBufTask) == 0x20);

#endif
