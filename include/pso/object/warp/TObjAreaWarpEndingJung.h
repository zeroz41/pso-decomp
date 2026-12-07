#ifndef PSO_OBJECT_WARP_TOBJAREAWARPENDINGJUNG_H
#define PSO_OBJECT_WARP_TOBJAREAWARPENDINGJUNG_H

#include "types.h"
#include "pso/object/warp/TObjAreaWarpEnding.h"

struct TObjAreaWarpEndingJung : public TObjAreaWarpEnding {
    static const char *class_name;
    TObjAreaWarpEndingJung(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjAreaWarpEndingJung();
    virtual void debug_print_area_num();
    void render();
    void run_task();
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjAreaWarpEndingJung_size, sizeof(TObjAreaWarpEndingJung) == 0xDC);

union WarpStringPos {
    s64 packed;

    struct {
        f32 x;
        f32 y;
    } xy;
};

void dispatch_select_phase(TObject *);

#endif
