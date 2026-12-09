#ifndef PSO_OBJECT_TACTORLIGHTTABLE_H
#define PSO_OBJECT_TACTORLIGHTTABLE_H
#include "types.h"
#include "pso/system/task/TObject.h"

class TLightCtrl : public TObject {
public:
    TLightCtrl(TObject *parent);
    virtual ~TLightCtrl();
    virtual void run_task();
};

LAYOUT_ASSERT(TLightCtrl_size, sizeof(TLightCtrl) == 0x1C);

#endif
