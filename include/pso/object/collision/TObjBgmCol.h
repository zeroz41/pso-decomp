#ifndef PSO_OBJECT_COLLISION_TOBJBGMCOL_H
#define PSO_OBJECT_COLLISION_TOBJBGMCOL_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

struct TObjBgmCol : public TObjBase {
    // check's result: where the local player is against the zone since the last check.
    enum check_id {
        CHECK_INSIDE = 0,  // still in range
        CHECK_ENTERED = 1, // came into range this check
        CHECK_OUTSIDE = 2, // still out of range
        CHECK_LEFT = 3,    // went out of range this check
    };

    TObjBgmCol(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjBgmCol();
    u32 outside; // 1 while the local player is outside the zone
    u8 pad_94[0x4];
    f32 radius;
    s32 category; // area_music_filename_table index (set_params[0] % BGM_ZONE_COUNT)
    check_id check();
    virtual void run_task();
    s32 is_within_distance(f32 distance_sq);
    static TObjBase *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjBgmCol_size, sizeof(TObjBgmCol) == 0xA0);
#endif
