#ifndef PSO_OBJECT_TOBJMESBASE_H
#define PSO_OBJECT_TOBJMESBASE_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

class TQuestThread;

// TObjMesBase::messagePhase: interact starts the quest thread when idle and ignores input while it runs.
enum TObjMesBase_phase {
    MES_BASE_PHASE_IDLE = 0,
    MES_BASE_PHASE_THREAD_RUNNING = 1,
};

struct TObjMesBase : public TObjCollidable {
    TObjMesBase(TObject *parent, ObjectSetData *placement);
    virtual ~TObjMesBase();
    virtual void update_idle();
    virtual void clear_ref_if_destroyed();
    virtual void debug_draw_label();
    virtual void interact(u16 client);
    virtual void run_task();
    TQuestThread *messageChild;
    s32 messagePhase;
    s32 messageLabel;
    s32 messageBank; // set_params[2]: the quest_manager_kind that runs messageLabel
};

LAYOUT_ASSERT(TObjMesBaseSizeCheck, sizeof(TObjMesBase) == 0xBC);

#endif
