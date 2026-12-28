#include "pso/boss/dragon/TObjBoss1Common.h"
#include "pso/system/memory.h"
#include "pso/system/BmlResource.h"
#include "pso/boss/dragon/TObjBoss1Crater.h"
#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/render/GinjaTexture.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/boss/dragon/TBoss1Dragon.h"

const char *bm_obj_boss1_common_model_names[] = {
    "dokutu_hunkakou1.nj",
    "dokutu_fe_obj001_draiwa01.nj",
    "dokutu_fe_obj001_draiwa02.nj",
    "grid2_jimen.nj",
    "dokutu_fe_obj001_drayuka.nj",
    "dokutu_fe_obj001_drayuka.gj",
    NULL,
};
const char *bm_obj_boss1_common_motion_names[] = { NULL };
BmlResourceDescriptor dragon_ground_resource_descriptor = {
    "bm_obj_boss1_common.bml", bm_obj_boss1_common_model_names, bm_obj_boss1_common_motion_names, 6, 0,
};

BmlResource *TObjBoss1Common::model_archive;
NJS_TEXLIST *TObjBoss1Common::texture_list;

void load_dragon_ground_assets() {
    switch (TBoss1Dragon::isV2Mode()) {
    case 0:
        TObjBoss1Common::model_archive = load_enemy_bml_resource(&dragon_ground_resource_descriptor);
        TObjBoss1Common::texture_list = LoadPvmFileTls("obj_boss1_common.gvm");
        break;
    case 1:
        TObjBoss1Common::model_archive =
            load_enemy_bml_resource_named(&dragon_ground_resource_descriptor, "bm_obj_boss1_common_a.bml");
        TObjBoss1Common::texture_list = LoadPvmFileTls("obj_boss1_common_a.gvm");
        break;
    }
}

void TObjBoss1Common::free_resources() {
    if (texture_list != NULL) {
        release_texture_list(texture_list);
        safe_free(texture_list);
        texture_list = NULL;
    }
    delete model_archive;
    model_archive = 0;
}
