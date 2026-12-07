#ifndef PSO_OBJECT_LAB_TOCAPSULELABO_H
#define PSO_OBJECT_LAB_TOCAPSULELABO_H

#include "types.h"
#include "pso/quest/TOQuestTalkBase.h"
#include "pso/system/BmlResource.h"
#include "pso/system/NinjaTypes.h"

// The Lab's info capsule: its lid spins and its light node (node 3) shows
// only while it is active.
struct TOCapsuleLabo : public TOQuestTalkBase {
    TOCapsuleLabo(TObject *parent, ObjectSetData *set_data);
    virtual ~TOCapsuleLabo();
    virtual void animate();
    virtual void render();

    static TObjBase *create(ObjectSetData *set_data);
    static void unload_resources();
    static void load_resources();

    static const char *class_name;
    static BmlResource *model_resource;
    static NJS_OBJECT *light_node; // hidden while the capsule is inactive

    s32 spin_angle; // the lid's y rotation
};

LAYOUT_ASSERT(TOCapsuleLabo_size, sizeof(TOCapsuleLabo) == 0xE8);

#endif
