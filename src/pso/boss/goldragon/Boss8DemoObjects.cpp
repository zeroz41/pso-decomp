#include "types.h"
#include "pso/object/TObjLiveMonitorSmall.h"
#include "pso/object/TObjLiveMonitor.h"
#include "pso/camera/TObjLiveCameraCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/object/base/TObjCharaHelpers.h"
#include "pso/boss/goldragon/TObjBoss8PillerCtrl.h"
#include "pso/boss/goldragon/TObjBoss8DemoRoom.h"
#include "pso/network/TLobby.h"
#include "pso/boss/goldragon/Boss8DemoObjects.h"
#include "pso/system/task/TMainTask.h"
#include "pso/map/FloorPopulation.h"
#include "pso/boss/goldragon/TBoss8DragonEffTail.h"
#include "pso/boss/goldragon/TObjBoss8Piller.h"
#include "pso/camera/TObjLiveCamera.h"
#include "pso/map/area/AreaScene.h"
#include "pso/map/FloorResourceCallbacks.h"

// Load and release hooks in pairs, run forwards by run_load_callback_table and backwards by call_funcs_reverse.
FloorResourceCallbacks static_resource_callback_table[5] = {
    { TBoss8DragonEffTail::load_statics, TBoss8DragonEffTail::free_statics },
    { reset_live_camera_ctrl_globals, release_live_camera_ctrl_globals },
    { TObjLiveCamera::load_static_resource, TObjLiveCamera::free_static_resource },
    { TObjBoss8Piller::load_resource_descriptor, TObjBoss8Piller::free_held_object },
    { TObjBoss8DemoRoom::load_resource, TObjBoss8DemoRoom::free_static_instance },
};

void load_static_resource_callbacks(void) {
    run_load_callback_table(static_resource_callback_table, sizeof(static_resource_callback_table));
}

void free_static_resource_callbacks(void) {
    call_funcs_reverse(static_resource_callback_table, (unsigned int)(sizeof(static_resource_callback_table)));
}

void create_boss8_demo_objects(void) {
    if (!is_split_screen()) {
        new TObjLiveCameraCtrl(tl_05);
    }
    TObjLiveMonitor::create(tl_05);
    TObjLiveMonitorSmall::spawn_all(tl_05);
    if (!is_room_enemy_set_cleared(get_current_floor(), 1)) {
        new TObjBoss8DemoRoom(tl_05);
    }
}

void create_boss8_piller_ctrl(const Vec *position, u16 id, f32 ignored) {
    new TObjBoss8PillerCtrl(tl_05, ignored, position, id);
}
