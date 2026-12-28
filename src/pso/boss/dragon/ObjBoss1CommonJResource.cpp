#include "pso/boss/dragon/ObjBoss1CommonJResource.h"
#include "pso/system/memory.h"
#include "pso/system/EnemyBmlResource.h"
#include "pso/system/BmlResource.h"
#include "pso/render/GinjaTexture.h"
#include "pso/render/psoLoadTexture.h"

const char *bm_obj_boss1_common_j_model_names[] = {
    "dokutu_fe_obj001_drayuka.nj",  "dokutu_hunkakou1.nj", "dokutu_fe_obj001_draiwa01.nj",
    "dokutu_fe_obj001_draiwa02.nj", "grid2_jimen.nj",      NULL,
};
const char *bm_obj_boss1_common_j_motion_names[] = { NULL };
BmlResourceDescriptor bm_obj_boss1_common_j_resource_descriptor = {
    "bm_obj_boss1_common_j.bml", bm_obj_boss1_common_j_model_names, bm_obj_boss1_common_j_motion_names, 5, 0,
};

BmlResource *boss8_dragon_ground_model_archive;
NJS_TEXLIST *boss8_dragon_ground_texture_list;

void load_boss8_dragon_ground_assets() {
    boss8_dragon_ground_model_archive = load_enemy_bml_resource(&bm_obj_boss1_common_j_resource_descriptor);
    boss8_dragon_ground_texture_list = LoadPvmFileTls("obj_boss1_common_j.gvm");
}

void free_boss8_dragon_ground_assets() {
    if (boss8_dragon_ground_texture_list != NULL) {
        release_texture_list(boss8_dragon_ground_texture_list);
        safe_free(boss8_dragon_ground_texture_list);
        boss8_dragon_ground_texture_list = NULL;
    }
    delete boss8_dragon_ground_model_archive;
    boss8_dragon_ground_model_archive = 0;
}
