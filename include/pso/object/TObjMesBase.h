#ifndef PSO_OBJECT_TOBJMESBASE_H
#define PSO_OBJECT_TOBJMESBASE_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

class TQuestThread;

struct TObjMesBase : public TObjCollidable {
    // messagePhase: interact starts the quest thread when idle and ignores input while it runs.
    enum phase_id {
        PHASE_IDLE = 0,
        PHASE_THREAD_RUNNING = 1,
    };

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
    s32 manager_kind; // set_params[2]: the quest manager (quest_manager_kind) that runs messageLabel
};

LAYOUT_ASSERT(TObjMesBaseSizeCheck, sizeof(TObjMesBase) == 0xBC);

#endif
