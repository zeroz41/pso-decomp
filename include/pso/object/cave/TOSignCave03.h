#ifndef PSO_OBJECT_CAVE_TOSIGNCAVE03_H
#define PSO_OBJECT_CAVE_TOSIGNCAVE03_H

#include "types.h"
#include "pso/object/base/TObjMapObject.h"

// A cave signboard: its model tree drawn node by node, each branch below the
// root node drawn in the effect pass.
class TOSignCave03 : public TObjMapObject {
public:
    TOSignCave03(TObject *parent, ObjectSetData *set_data);
    virtual ~TOSignCave03();
    virtual void render();
    static TObjBase *create(ObjectSetData *set_data);
    static void release_static_resource();
    static void load_shared_resource();
};

LAYOUT_ASSERT(TOSignCave03_size, sizeof(TOSignCave03) == 0xC8);
#endif
