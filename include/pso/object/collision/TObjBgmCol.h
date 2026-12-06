#ifndef PSO_OBJECT_COLLISION_TOBJBGMCOL_H
#define PSO_OBJECT_COLLISION_TOBJBGMCOL_H

#include "types.h"
#include "pso/object/base/TObjMotion.h"

// TObjBgmCol::check's result: where the local player is against the zone since the last check.
enum TObjBgmCol_check {
    BGM_COL_CHECK_INSIDE = 0,  // still in range
    BGM_COL_CHECK_ENTERED = 1, // came into range this check
    BGM_COL_CHECK_OUTSIDE = 2, // still out of range
    BGM_COL_CHECK_LEFT = 3,    // went out of range this check
};

struct TObjBgmCol : public TObjBase {
    TObjBgmCol(TObject *parent, ObjectSetData *set_data);
    virtual ~TObjBgmCol();
    u32 outside; // 1 while the local player is outside the zone
    u8 pad_94[0x4];
    f32 radius;
    s32 category; // area_music_filename_table index (set_params[0] % BGM_ZONE_COUNT)
    TObjBgmCol_check check();
    virtual void run_task();
    s32 is_within_distance(f32 distance_sq);
    static void *create(ObjectSetData *set_data);
};

LAYOUT_ASSERT(TObjBgmCol_size, sizeof(TObjBgmCol) == 0xA0);
#endif
