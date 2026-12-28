#ifndef PSO_OBJECT_TMOTORCYCLE_H
#define PSO_OBJECT_TMOTORCYCLE_H

#include "types.h"
#include "pso/object/TObjMesBase.h"

struct NJS_TEXLIST;

struct TMotorcycle : public TObjMesBase {
    TMotorcycle(TObject *parent, ObjectSetData *placement);
    virtual ~TMotorcycle();
    virtual void update_idle();
    virtual void debug_draw_label();
    virtual s32 update_object_view_visibility(f32 depth, f32 radius);
    s32 model_index; // model index, picked by placement parity (scale.x)
    virtual void render();
    static void free_statics();
    static void load_resources();
};

LAYOUT_ASSERT(TMotorcycle_size, sizeof(TMotorcycle) == 0xC0);

TObjBase *create_stage_motorcycle(ObjectSetData *placement);

extern const s32 motorcycle_model_ids[];

#endif
