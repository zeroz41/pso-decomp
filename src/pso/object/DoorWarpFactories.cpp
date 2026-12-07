#include "types.h"
#include "pso/object/door/TODoorFourLightRuins.h"
#include "pso/object/door/TODoorFourLightSpace.h"
#include "pso/object/door/TODoorFourLightSeabed.h"
#include "pso/object/door/TODoorFourLightSeabedU.h"
#include "pso/object/door/TODoorLabo.h"
#include "pso/object/door/TODoorLaboNormal.h"
#include "pso/object/base/TObjMotion.h"
#include "pso/object/collision/TObjInfoCol.h"
#include "pso/system/vector.h"
#include "pso/system/task/TMainTask.h"
#include "pso/object/warp/TObjWarpLobby.h"
#include "pso/object/warp/TObjAreaWarpEnding.h"
#include "pso/object/warp/TObjAreaWarpQuest.h"
#include "pso/object/warp/TObjAreaWarpForest.h"
#include "pso/object/warp/TObjMapWarpForest.h"
#include "pso/object/warp/TObjMapForceWarp.h"
#include "pso/system/task/TObject.h"

TObjBase *TObjMapForceWarp::create(ObjectSetData *set_data) {
    return new TObjMapForceWarp(tl_05, set_data);
}

TObjBase *TObjMapWarpForest::create(ObjectSetData *set_data) {
    return new TObjMapWarpForest(tl_05, set_data);
}

TObjBase *TObjAreaWarpForest::create(ObjectSetData *set_data) {
    return new TObjAreaWarpForest(tl_05, set_data);
}

TObjBase *TObjAreaWarpQuest::create(ObjectSetData *set_data) {
    return new TObjAreaWarpQuest(tl_05, set_data);
}

TObjBase *TObjAreaWarpEnding::create(ObjectSetData *set_data) {
    return new TObjAreaWarpEnding(tl_05, set_data);
}

TObjBase *TObjWarpLobby::create(ObjectSetData *set_data) {
    return new TObjWarpLobby(tl_05, set_data);
}

TObjBase *TObjInfoCol::create(ObjectSetData *set_data) {
    TObjBase *o = new TObjInfoCol(tl_05, set_data);
    return o;
}

TObjBase *TODoorFourLightSpace::create(ObjectSetData *set_data) {
    TObjBase *o = new TODoorFourLightSpace(tl_05, set_data);
    return o;
}

TObjBase *TODoorFourLightRuins::create(ObjectSetData *set_data) {
    TObjBase *o = new TODoorFourLightRuins(tl_05, set_data);
    return o;
}

TObjBase *TODoorLaboNormal::create(ObjectSetData *set_data) {
    return new TODoorLaboNormal(tl_05, set_data);
}

TObjBase *TODoorLabo::create(ObjectSetData *set_data) {
    return new TODoorLabo(tl_05, set_data);
}

TObjBase *TODoorFourLightSeabedU::create(ObjectSetData *set_data) {
    return new TODoorFourLightSeabedU(tl_05, set_data);
}

TObjBase *TODoorFourLightSeabed::create(ObjectSetData *set_data) {
    return new TODoorFourLightSeabed(tl_05, set_data);
}
