#ifndef PSO_OBJECT_CAVE_TOSIGNCAVE01_H
#define PSO_OBJECT_CAVE_TOSIGNCAVE01_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

// A cave signboard: its model tree drawn node by node, each branch below the
// root node drawn in the effect pass.
class TOSignCave01 : public TObjMapObject {
public:
    TOSignCave01(TObject *parent, ObjectSetData *set_data);
    virtual ~TOSignCave01();
    virtual void render();
    static TObjBase *create(ObjectSetData *set_data);
    static void release_static_resource();
    static void load_shared_resource();
};

LAYOUT_ASSERT(TOSignCave01_size, sizeof(TOSignCave01) == 0xC8);
#endif
