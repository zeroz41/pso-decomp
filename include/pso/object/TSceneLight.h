#ifndef PSO_OBJECT_TSCENELIGHT_H
#define PSO_OBJECT_TSCENELIGHT_H
#include "types.h"
#include "pso/system/task/TObject.h"

class TLight : public TObject {
public:
    TLight(TObject *parent);
    virtual ~TLight();
};

#endif
