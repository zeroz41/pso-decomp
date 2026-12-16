#ifndef PSO_OBJECT_TLIGHT_H
#define PSO_OBJECT_TLIGHT_H
#include "types.h"
#include "pso/system/task/TObject.h"

class TLight : public TObject {
public:
    TLight(TObject *parent);
    virtual ~TLight();
};

#endif
