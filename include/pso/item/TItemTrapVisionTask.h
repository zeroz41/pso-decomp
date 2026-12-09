#ifndef PSO_ITEM_TITEMTRAPVISIONTASK_H
#define PSO_ITEM_TITEMTRAPVISIONTASK_H
#include "types.h"
#include "pso/system/task/TObject.h"

struct TObjPlayer;

// Keeps a player's item timer event running for three frames
// (TItemTimerEvent::start_event_by_index), started by TItemObjTrapVision.
class TItemObjectTV : public TObject {
public:
    TItemObjectTV(TObject *parent, TObjPlayer *player);
    virtual ~TItemObjectTV();
    virtual void run_task();
    static void create(TObject *parent, TObjPlayer *player);
    u16 client_id;
    s16 frames_left;
};

LAYOUT_ASSERT(TItemObjectTV_size, sizeof(TItemObjectTV) == 0x20);

#endif
