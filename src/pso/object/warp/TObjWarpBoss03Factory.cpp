#include "types.h"
#include "pso/object/warp/TObjWarpBoss03.h"
#include "pso/system/task/TMainTask.h"

TObjBase *TObjWarpBoss03::create(ObjectSetData *set_data) {
    return new TObjWarpBoss03(tl_05, set_data);
}
