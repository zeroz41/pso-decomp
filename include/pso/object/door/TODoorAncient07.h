#ifndef PSO_OBJECT_DOOR_TODOORANCIENT07_H
#define PSO_OBJECT_DOOR_TODOORANCIENT07_H

#include "types.h"
#include "pso/object/door/TODoorBase.h"

struct NJS_TEXLIST;

struct BmlResource;
struct NJS_OBJECT;
struct BmlResourceDescriptor;

// The door07 bml TODoorAncient05, 06 and 07 all load.
extern BmlResourceDescriptor door_ancient_567_resource_descriptor;

// The ancient-area door with the red/green switch lights, drawing its first
// three model nodes detached while it is not moving.
struct TODoorAncient07 : public TODoorBase {
    TODoorAncient07(TObject *parent, ObjectSetData *set_data);
    virtual ~TODoorAncient07();
    virtual void update_open();
    virtual void update_closed();
    virtual void render();
    static TObjBase *create(ObjectSetData *set_data);
    static void destroy();
    static void load_resources();

    static BmlResource *bml_resource;
    static NJS_TEXLIST **texture_lists; // [0] red (locked), [1] green (open)
    static NJS_OBJECT *model_nodes;     // three nodes copied out of the bml model
};

LAYOUT_ASSERT(TODoorAncient07_size, sizeof(TODoorAncient07) == 0xD4);
#endif
