#ifndef PSO_OBJECT_DOOR_TODOORFOURLIGHTRUINS_H
#define PSO_OBJECT_DOOR_TODOORFOURLIGHTRUINS_H

#include "types.h"
#include "pso/object/door/TODoorBase.h"
#include "pso/system/NinjaTypes.h"

struct QuestObjectEntry;

struct TODoorFourLightRuins : public TODoorBase {
    TODoorFourLightRuins(TObject *parent, ObjectSetData *set_data);
    virtual ~TODoorFourLightRuins();
    virtual s32 init_door_switch_binding();
    virtual void update_door_switch_state();
    virtual void apply_saved_state(QuestObjectEntry *, s32);
    NJS_OBJECT *model_tree; // the door model's node tree
    // Draws the door, its four switch lights green when their switch is set.
    void draw_model_and_lights();
    virtual void render();
    // The model nodes of the four switch lights: the lamps, then their glows.
    NJS_OBJECT *light_nodes[8];
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TODoorFourLightRuins_size, sizeof(TODoorFourLightRuins) == 0xF8);
#endif
