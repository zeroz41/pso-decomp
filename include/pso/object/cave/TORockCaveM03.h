#ifndef PSO_OBJECT_CAVE_TOROCKCAVEM03_H
#define PSO_OBJECT_CAVE_TOROCKCAVEM03_H

#include "types.h"
#include "pso/object/cave/TORockCave.h"

struct TORockCaveM03 : public TORockCave {
    TORockCaveM03(ObjectSetData *set_data);
    virtual ~TORockCaveM03();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TORockCaveM03_size, sizeof(TORockCaveM03) == 0xB4);

// The object factory entry (ObjectFactoryTables.cpp).

#endif
