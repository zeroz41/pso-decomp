#ifndef PSO_OBJECT_CAVE_TOROCKCAVESL02_H
#define PSO_OBJECT_CAVE_TOROCKCAVESL02_H

#include "types.h"
#include "pso/object/cave/TORockCaveSimple.h"

struct TORockCaveSL02 : public TORockCaveSimple {
    TORockCaveSL02(ObjectSetData *set_data);
    virtual ~TORockCaveSL02();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TORockCaveSL02_size, sizeof(TORockCaveSL02) == 0xB4);

// The object factory entry (ObjectFactoryTables.cpp).

#endif
