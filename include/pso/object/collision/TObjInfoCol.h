#ifndef PSO_OBJECT_COLLISION_TOBJINFOCOL_H
#define PSO_OBJECT_COLLISION_TOBJINFOCOL_H

#include "types.h"
#include <dolphin/mtx.h>
#include "pso/object/base/TObjMotion.h"

class TObjInfoCol : public TObjCollidable {
public:
    TObjInfoCol(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjInfoCol();
    f32 interaction_radius;

    s32 is_target_in_range(f32 radius_squared);
    void run_task();
    static TObjBase *create(ObjectSetData *set_data);
};

#include <stddef.h>
LAYOUT_ASSERT(TObjInfoColRadiusOffset, offsetof(TObjInfoCol, interaction_radius) == 0xAC);

LAYOUT_ASSERT(TObjInfoCol_size, sizeof(TObjInfoCol) == 0xB0);

#endif
