#ifndef PSO_OBJECT_QUEST_TOBJQUESTCOLBASE_H
#define PSO_OBJECT_QUEST_TOBJQUESTCOLBASE_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

class TQuestThread;

// What update_trigger_state reports about the local player and the trigger's range.
enum quest_col_trigger_state {
    QUEST_COL_TRIGGER_INSIDE = 0,  // still in range
    QUEST_COL_TRIGGER_ENTERED = 1, // came into range this update
    QUEST_COL_TRIGGER_OUTSIDE = 2, // still out of range
    QUEST_COL_TRIGGER_LEFT = 3,    // went out of range this update
};

// A quest collision trigger (TObjQuestCol.cpp holds the whole family and TQuestColCtrl).
// run_task asks the subclass whether it triggered and, if so, has it start its quest thread.
struct TObjQuestColBase : public TObjCollidable {
    TObjQuestColBase(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjQuestColBase();
    virtual void draw_debug_bounds();
    virtual int is_triggered();
    virtual TQuestThread *start_quest_thread();
    quest_col_trigger_state update_trigger_state(f32);
    virtual void render();
    f32 radius; // scale.x; is_within_range tests radius squared (inferred name)
    u32 label;
    u32 outside;                // 1 while the local player is out of range (update_trigger_state)
    TQuestThread *quest_thread; // the quest thread run_task started, until it is queued for destruction
    s32 is_within_range(f32 range_sq);
    virtual void run_task();
};

LAYOUT_ASSERT(TObjQuestColBase_size, sizeof(TObjQuestColBase) == 0xBC);

#endif
