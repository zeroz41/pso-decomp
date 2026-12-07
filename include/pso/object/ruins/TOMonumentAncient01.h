#ifndef PSO_OBJECT_RUINS_TOMONUMENTANCIENT01_H
#define PSO_OBJECT_RUINS_TOMONUMENTANCIENT01_H

#include "types.h"
#include "pso/quest/TOQuestTalkBase.h"
#include "pso/system/BmlResource.h"

// The Ruins' stone tablet: the stone, then its crystal and its letters drawn
// as effects.
struct TOMonumentAncient01 : public TOQuestTalkBase {
    TOMonumentAncient01(TObject *parent, ObjectSetData *set_data);
    virtual ~TOMonumentAncient01();
    virtual void update_demo();
    virtual void render();

    static TObjBase *create(ObjectSetData *set_data);
    static void unload_resources();
    static void load_resources();

    static const char *class_name;
    static BmlResource *model_resource;
};

LAYOUT_ASSERT(TOMonumentAncient01_size, sizeof(TOMonumentAncient01) == 0xE4);

#endif
