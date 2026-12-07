#ifndef PSO_OBJECT_CAVE_TOSIGNCAVE02_H
#define PSO_OBJECT_CAVE_TOSIGNCAVE02_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

// A cave signboard: its model tree drawn node by node, each branch below the
// root node drawn in the effect pass.
class TOSignCave02 : public TObjMapObject {
public:
    TOSignCave02(TObject *parent, ObjectSetData *set_data);
    virtual ~TOSignCave02();
    virtual void render();
    static TObjBase *create(ObjectSetData *set_data);
    static void release_static_resource();
    static void load_shared_resource();
};

LAYOUT_ASSERT(TOSignCave02_size, sizeof(TOSignCave02) == 0xC8);
#endif
