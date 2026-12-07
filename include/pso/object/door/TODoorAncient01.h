#ifndef PSO_OBJECT_DOOR_TODOORANCIENT01_H
#define PSO_OBJECT_DOOR_TODOORANCIENT01_H

#include "types.h"
#include "pso/object/door/TODoorBase.h"

// The ruins door (bm_fe_obj_o_door01l.bml). Closed, it draws its frame and
// three glowing panels by hand; opening and closing play its motion. The
// texture list follows the lock: [0] locked, [1] unlocked.
class TODoorAncient01 : public TODoorBase {
public:
    TODoorAncient01(TObject *parent, ObjectSetData *set_data);
    virtual ~TODoorAncient01();
    virtual void render();
    virtual void update_closed();
    virtual void update_open();
    virtual void update_demo();
    static TObjBase *create(ObjectSetData *set_data);
    static void free_resources();
    static void load_resources();
};

LAYOUT_ASSERT(TODoorAncient01_size, sizeof(TODoorAncient01) == 0xD4);
#endif
