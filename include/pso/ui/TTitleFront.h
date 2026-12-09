#ifndef PSO_UI_TTITLEFRONT_H
#define PSO_UI_TTITLEFRONT_H
#include "types.h"
#include "pso/system/task/TObject.h"

class TTitleFront : public TObject {
public:
    TTitleFront(TObject *parent);
    virtual ~TTitleFront();
    virtual void render();
    virtual void run_task();
    TObject *owner;
};

LAYOUT_ASSERT(TTitleFront_size, sizeof(TTitleFront) == 0x20);

#endif
