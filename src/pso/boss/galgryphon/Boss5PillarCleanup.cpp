#include "types.h"
#include "pso/boss/galgryphon/Boss5PillarCleanup.h"
#include "pso/boss/galgryphon/TObjBoss5Ctrl.h"
#include "pso/boss/galgryphon/TBoss5GryphonSnarl.h"
#include "pso/boss/galgryphon/Boss5CommonResource.h"
#include "pso/network/TLobby.h"
#include "pso/boss/galgryphon/TObjBoss5PillarDemo.h"
#include "pso/boss/galgryphon/TObjBoss5PillarCtrl.h"
#include "pso/system/task/TObject.h"
#include "pso/object/door/TODoorFourLightSpace.h"

void load_gryphon_area_objects() {
    load_boss5_common_assets();
    TObjBoss5PillarDemo::update_active_pillar();
    load_gryphon_area_objects_stub();
    TObjBoss5PillarCtrl::forward_pillar_2B710();
    load_pillar_demo_stub();
    boss5_ctrl_instance = NULL;
}

void free_gryphon_area_objects() {
    if (boss5_ctrl_instance != NULL) {
        boss5_ctrl_instance->queue_destruction();
        boss5_ctrl_instance = NULL;
    }
    free_pillar_demo_stub();
    TObjBoss5PillarCtrl::update_pillar();
    free_gryphon_area_objects_stub();
    clear_pillar_target_refs();
    free_boss5_common_assets();
}
