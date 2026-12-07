#ifndef PSO_OBJECT_RUINS_TOCAPSULEANCIENT01_H
#define PSO_OBJECT_RUINS_TOCAPSULEANCIENT01_H

#include "types.h"
#include "pso/quest/TOQuestTalkBase.h"
#include "pso/system/BmlResource.h"

// The Ruins' message capsule: its lid spins while it is active.
struct TOCapsuleAncient01 : public TOQuestTalkBase {
    TOCapsuleAncient01(TObject *parent, ObjectSetData *set_data);
    virtual ~TOCapsuleAncient01();
    virtual void animate();
    virtual void render();

    static TObjBase *create(ObjectSetData *set_data);
    static void unload_resources();
    static void load_resources();

    static const char *class_name;
    static BmlResource *model_resource;

    s32 spin_angle; // the lid's y rotation
};

LAYOUT_ASSERT(TOCapsuleAncient01_size, sizeof(TOCapsuleAncient01) == 0xE8);

#endif
