#ifndef PSO_OBJECT_FENCE_TOBARRIERENERGY01_H
#define PSO_OBJECT_FENCE_TOBARRIERENERGY01_H

#include "types.h"
#include "pso/object/door/TODoorBase.h"

// The laser guard (bm_fs_obj_lazerguard.bml): a switch-locked energy barrier
// that hums while it stands and swaps to its "open" texture list when its lock
// releases. It has no open/close motion of its own: the motion just loops.
class TOBarrierEnergy01 : public TODoorBase {
public:
    TOBarrierEnergy01(TObject *parent, ObjectSetData *set_data);
    virtual ~TOBarrierEnergy01();
    virtual void render();
    virtual void update_closed();
    virtual void update_opening();
    virtual void update_open();
    virtual void update_closing();
    virtual void update_demo();
    void play_ambient_loop_sound();
    static TObjBase *create(ObjectSetData *set_data);
    static void free_resources();
    static void load_resources();
};

LAYOUT_ASSERT(TOBarrierEnergy01_size, sizeof(TOBarrierEnergy01) == 0xD4);
struct G_UpdateObjectState_6x0B;
G_UpdateObjectState_6x0B *init_collision_subcommand_header(G_UpdateObjectState_6x0B *packet);

#endif
