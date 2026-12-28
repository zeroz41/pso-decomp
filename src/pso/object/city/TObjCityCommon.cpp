#include "pso/system/memory.h"
#include "pso/system/BmlResource.h"
#include "pso/render/GinjaTexture.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/object/city/TObjCityCommon.h"

BmlResource *TObjCityCommon::model_archive;
NJS_TEXLIST *TObjCityCommon::texture_list;

void TObjCityCommon::load_resources() {
    BmlResource *resource = new BmlResource(5, &bm_obj_city_common_resource_descriptor, 0, 0, NULL);
    model_archive = resource;
    texture_list = LoadPvmFileTls("bm_obj_city_common.GVM");
}

void TObjCityCommon::free_resources() {
    if (texture_list != NULL) {
        release_texture_list(texture_list);
        safe_free(texture_list);
        texture_list = NULL;
    }
    delete model_archive;
    model_archive = NULL;
}

NJS_OBJECT *TObjCityCommon::get_model(s32 i) {
    return model_archive->models[i].model;
}

NJS_MOTION *TObjCityCommon::get_motion(s32 i) {
    return model_archive->motions[i].motion;
}

const char *bm_obj_city_common_model_names[] = { "de_obj_bigbeam.gj",
                                                 "de_obj_citybeam.gj",
                                                 "de_obj_o_aircar02_light.gj",
                                                 "de_obj_smallbeam.gj",
                                                 "ds_obj_o_aircar01_light.gj",
                                                 "ds_obj_o_aircar03_light.gj",
                                                 "ds_obj_o_aircar04_light.gj",
                                                 "ds_obj_o_aircar05_light.gj",
                                                 "fd_obj_n_elv_bmerge4.gj",
                                                 "fd_obj_n_tobira_shut_sita.gj",
                                                 "fd_obj_n_tobira_shut_ue.gj",
                                                 "fd_obj_shopdoor_01.gj",
                                                 "fd_obj_warp_big.gj",
                                                 "fd_obj_warp_small.gj",
                                                 "fe_hntdoor_fusagi.gj",
                                                 "fe_obj_o_aircar01.nj",
                                                 "fe_obj_o_aircar02.nj",
                                                 "fe_obj_o_aircar03.nj",
                                                 "fe_obj_o_aircar04.nj",
                                                 "fe_obj_o_aircar05.nj",
                                                 "fe_obj_o_medical_door01l.gj",
                                                 "hunter_door.gj",
                                                 0 };
const char *bm_obj_city_common_motion_names[] = { "aircar_path1.njm",
                                                  "aircar_path2.njm",
                                                  "aircar_path3.njm",
                                                  "aircar_path4.njm",
                                                  "aircar_path5.njm",
                                                  "de_obj_bigbeam.njm",
                                                  "de_obj_citybeam.njm",
                                                  "de_obj_smallbeam.njm",
                                                  "fd_obj_n_tobira_shut_sita.njm",
                                                  "fd_obj_n_tobira_shut_ue.njm",
                                                  "fd_obj_shopdoor_01.njm",
                                                  "fe_obj_o_medical_door01l.njm",
                                                  "hunter_door.njm",
                                                  0 };
BmlResourceDescriptor bm_obj_city_common_resource_descriptor = { "bm_obj_city_common.bml",
                                                                 bm_obj_city_common_model_names,
                                                                 bm_obj_city_common_motion_names, 22, 13 };
