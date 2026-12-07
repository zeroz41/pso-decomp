#ifndef PSO_OBJECT_TOVS2WRECK05_H
#define PSO_OBJECT_TOVS2WRECK05_H

#include "types.h"
#include "pso/object/TOVS2.h"

struct TOVS2Wreck05 : public TOVS2 {
    TOVS2Wreck05(ObjectSetData *set_data);
    virtual ~TOVS2Wreck05();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TOVS2Wreck05_size, sizeof(TOVS2Wreck05) == 0xD0);

#endif
