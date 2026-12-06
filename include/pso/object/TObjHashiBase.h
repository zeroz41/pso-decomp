#ifndef PSO_OBJECT_TOBJHASHIBASE_H
#define PSO_OBJECT_TOBJHASHIBASE_H
#include "types.h"
#include "pso/object/base/TObjMapObject.h"

// A bridge that rises into place once its floor switch is set.
class TObjHashiBase : public TObjMapObject {
public:
    // Values of object_state.
    enum state_id {
        STATE_WAIT_FOR_SWITCH = 0,
        STATE_RISING = 1,
        STATE_RAISED = 2, // its collision bodies get enabled
        STATE_DONE = 3,
    };

    TObjHashiBase(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjHashiBase();
    virtual void run_task();
    virtual void render();
    virtual s32 update_object_view_visibility(f32 depth, f32 radius);
    static const char *class_name;
    s32 switchId;     // floor switch that raises it (set param 4)
    f32 raisedHeight; // the y it rises to
    f32 riseSpeed;    // y step per frame while rising
};

LAYOUT_ASSERT(TObjHashiBase_size, sizeof(TObjHashiBase) == 0xD4);
#endif
