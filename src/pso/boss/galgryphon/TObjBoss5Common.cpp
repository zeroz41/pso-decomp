#include "pso/system/EnemyBmlResource.h"
#include "types.h"
#include "pso/boss/goldragon/BossAssetVariant.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/boss/galgryphon/TObjBoss5Common.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/BmlResource.h"
#include "pso/system/memory.h"
#include "pso/render/GinjaTexture.h"

const char *bm_obj_boss5_common_model_names[9] = {
    "fe_obj001_hasira_kuzure.gj",
    "fe_obj001_hasira_sita.gj",
    "obj001_hasira_null_matome.gj",
    "fe_obj001_hasira_kuzure_gri.gj",
    "fe_obj001_hasira_sita_gri.gj",
    "fe_obj001_yuka_ware.gj",
    "fe_obj001_kusa.gj",
    "obj001_kusa_null_matome.gj",
    NULL,
};
const char *bm_obj_boss5_common_motion_names[5] = {
    "fe_obj001_hasira_kuzure.njm",
    "fe_obj001_hasira_sita.njm",
    "fe_obj001_hasira_kuzure02.njm",
    "fe_obj001_hasira_sita02.njm",
    NULL,
};
BmlResourceDescriptor bm_obj_boss5_common_resource_descriptor = { "bm_obj_boss5_common.bml",
                                                                  bm_obj_boss5_common_model_names,
                                                                  bm_obj_boss5_common_motion_names, 8, 4 };
BmlResource *TObjBoss5Common::model_archive;
NJS_TEXLIST *TObjBoss5Common::texture_list;

void TObjBoss5Common::load_resources() {
    switch (get_boss_asset_variant()) {
    case 0:
        model_archive = load_enemy_bml_resource(&bm_obj_boss5_common_resource_descriptor);
        texture_list = LoadPvmFileTls("obj_boss5_common.gvm");
        break;
    }
}

void TObjBoss5Common::free_resources() {
    if (texture_list != NULL) {
        release_texture_list(texture_list);
        safe_free(texture_list);
        texture_list = NULL;
    }
    delete model_archive;
    model_archive = 0;
}
