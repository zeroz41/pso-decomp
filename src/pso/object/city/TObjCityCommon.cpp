#include "pso/system/memory.h"
#include "pso/system/BmlResource.h"
#include "pso/render/GinjaTexture.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/object/city/TObjCityCommon.h"

extern const char city_common_asset_de_obj_bigbeam_gj[] ATTRIBUTE_ALIGN(4) = "de_obj_bigbeam.gj";
extern const char city_common_asset_de_obj_citybeam_gj[] ATTRIBUTE_ALIGN(4) = "de_obj_citybeam.gj";
extern const char city_common_asset_de_obj_o_aircar02_light_gj[] ATTRIBUTE_ALIGN(4) = "de_obj_o_aircar02_light.gj";
extern const char city_common_asset_de_obj_smallbeam_gj[] ATTRIBUTE_ALIGN(4) = "de_obj_smallbeam.gj";
extern const char city_common_asset_ds_obj_o_aircar01_light_gj[] ATTRIBUTE_ALIGN(4) = "ds_obj_o_aircar01_light.gj";
extern const char city_common_asset_ds_obj_o_aircar03_light_gj[] ATTRIBUTE_ALIGN(4) = "ds_obj_o_aircar03_light.gj";
extern const char city_common_asset_ds_obj_o_aircar04_light_gj[] ATTRIBUTE_ALIGN(4) = "ds_obj_o_aircar04_light.gj";
extern const char city_common_asset_ds_obj_o_aircar05_light_gj[] ATTRIBUTE_ALIGN(4) = "ds_obj_o_aircar05_light.gj";
extern const char city_common_asset_fd_obj_n_elv_bmerge4_gj[] ATTRIBUTE_ALIGN(4) = "fd_obj_n_elv_bmerge4.gj";
extern const char city_common_asset_fd_obj_n_tobira_shut_sita_gj[] ATTRIBUTE_ALIGN(4) = "fd_obj_n_tobira_shut_sita.gj";
extern const char city_common_asset_fd_obj_n_tobira_shut_ue_gj[] ATTRIBUTE_ALIGN(4) = "fd_obj_n_tobira_shut_ue.gj";
extern const char city_common_asset_fd_obj_shopdoor_01_gj[] ATTRIBUTE_ALIGN(4) = "fd_obj_shopdoor_01.gj";
extern const char city_common_asset_fd_obj_warp_big_gj[] ATTRIBUTE_ALIGN(4) = "fd_obj_warp_big.gj";
extern const char city_common_asset_fd_obj_warp_small_gj[] ATTRIBUTE_ALIGN(4) = "fd_obj_warp_small.gj";
extern const char city_common_asset_fe_hntdoor_fusagi_gj[] ATTRIBUTE_ALIGN(4) = "fe_hntdoor_fusagi.gj";
extern const char city_common_asset_fe_obj_o_aircar01_nj[] ATTRIBUTE_ALIGN(4) = "fe_obj_o_aircar01.nj";
extern const char city_common_asset_fe_obj_o_aircar02_nj[] ATTRIBUTE_ALIGN(4) = "fe_obj_o_aircar02.nj";
extern const char city_common_asset_fe_obj_o_aircar03_nj[] ATTRIBUTE_ALIGN(4) = "fe_obj_o_aircar03.nj";
extern const char city_common_asset_fe_obj_o_aircar04_nj[] ATTRIBUTE_ALIGN(4) = "fe_obj_o_aircar04.nj";
extern const char city_common_asset_fe_obj_o_aircar05_nj[] ATTRIBUTE_ALIGN(4) = "fe_obj_o_aircar05.nj";
extern const char city_common_asset_fe_obj_o_medical_door01l_gj[] ATTRIBUTE_ALIGN(4) = "fe_obj_o_medical_door01l.gj";
extern const char city_common_asset_hunter_door_gj[] ATTRIBUTE_ALIGN(4) = "hunter_door.gj";
extern const char city_common_asset_aircar_path1_njm[] ATTRIBUTE_ALIGN(4) = "aircar_path1.njm";
extern const char city_common_asset_aircar_path2_njm[] ATTRIBUTE_ALIGN(4) = "aircar_path2.njm";
extern const char city_common_asset_aircar_path3_njm[] ATTRIBUTE_ALIGN(4) = "aircar_path3.njm";
extern const char city_common_asset_aircar_path4_njm[] ATTRIBUTE_ALIGN(4) = "aircar_path4.njm";
extern const char city_common_asset_aircar_path5_njm[] ATTRIBUTE_ALIGN(4) = "aircar_path5.njm";
extern const char city_common_asset_de_obj_bigbeam_njm[] ATTRIBUTE_ALIGN(4) = "de_obj_bigbeam.njm";
extern const char city_common_asset_de_obj_citybeam_njm[] ATTRIBUTE_ALIGN(4) = "de_obj_citybeam.njm";
extern const char city_common_asset_de_obj_smallbeam_njm[] ATTRIBUTE_ALIGN(4) = "de_obj_smallbeam.njm";
extern const char city_common_asset_fd_obj_n_tobira_shut_sita_njm[] ATTRIBUTE_ALIGN(4) =
    "fd_obj_n_tobira_shut_sita.njm";
extern const char city_common_asset_fd_obj_n_tobira_shut_ue_njm[] ATTRIBUTE_ALIGN(4) = "fd_obj_n_tobira_shut_ue.njm";
extern const char city_common_asset_fd_obj_shopdoor_01_njm[] ATTRIBUTE_ALIGN(4) = "fd_obj_shopdoor_01.njm";
extern const char city_common_asset_fe_obj_o_medical_door01l_njm[] ATTRIBUTE_ALIGN(4) = "fe_obj_o_medical_door01l.njm";
extern const char city_common_asset_hunter_door_njm[] ATTRIBUTE_ALIGN(4) = "hunter_door.njm";
extern const char city_common_model_archive_filename[] ATTRIBUTE_ALIGN(4) = "bm_obj_city_common.bml";
extern const char city_common_texture_filename[] ATTRIBUTE_ALIGN(4) = "bm_obj_city_common.GVM";

BmlResource *TObjCityCommon::model_archive;
NJS_TEXLIST *TObjCityCommon::texture_list;

void TObjCityCommon::load_resources() {
    BmlResource *resource = new BmlResource(5, &bm_obj_city_common_resource_descriptor.archive, 0, 0, NULL);
    model_archive = resource;
    texture_list = LoadPvmFileTls(city_common_texture_filename);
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

const char *bm_obj_city_common_model_names[] = { city_common_asset_de_obj_bigbeam_gj,
                                                 city_common_asset_de_obj_citybeam_gj,
                                                 city_common_asset_de_obj_o_aircar02_light_gj,
                                                 city_common_asset_de_obj_smallbeam_gj,
                                                 city_common_asset_ds_obj_o_aircar01_light_gj,
                                                 city_common_asset_ds_obj_o_aircar03_light_gj,
                                                 city_common_asset_ds_obj_o_aircar04_light_gj,
                                                 city_common_asset_ds_obj_o_aircar05_light_gj,
                                                 city_common_asset_fd_obj_n_elv_bmerge4_gj,
                                                 city_common_asset_fd_obj_n_tobira_shut_sita_gj,
                                                 city_common_asset_fd_obj_n_tobira_shut_ue_gj,
                                                 city_common_asset_fd_obj_shopdoor_01_gj,
                                                 city_common_asset_fd_obj_warp_big_gj,
                                                 city_common_asset_fd_obj_warp_small_gj,
                                                 city_common_asset_fe_hntdoor_fusagi_gj,
                                                 city_common_asset_fe_obj_o_aircar01_nj,
                                                 city_common_asset_fe_obj_o_aircar02_nj,
                                                 city_common_asset_fe_obj_o_aircar03_nj,
                                                 city_common_asset_fe_obj_o_aircar04_nj,
                                                 city_common_asset_fe_obj_o_aircar05_nj,
                                                 city_common_asset_fe_obj_o_medical_door01l_gj,
                                                 city_common_asset_hunter_door_gj,
                                                 0 };
const char *bm_obj_city_common_motion_names[] = { city_common_asset_aircar_path1_njm,
                                                  city_common_asset_aircar_path2_njm,
                                                  city_common_asset_aircar_path3_njm,
                                                  city_common_asset_aircar_path4_njm,
                                                  city_common_asset_aircar_path5_njm,
                                                  city_common_asset_de_obj_bigbeam_njm,
                                                  city_common_asset_de_obj_citybeam_njm,
                                                  city_common_asset_de_obj_smallbeam_njm,
                                                  city_common_asset_fd_obj_n_tobira_shut_sita_njm,
                                                  city_common_asset_fd_obj_n_tobira_shut_ue_njm,
                                                  city_common_asset_fd_obj_shopdoor_01_njm,
                                                  city_common_asset_fe_obj_o_medical_door01l_njm,
                                                  city_common_asset_hunter_door_njm,
                                                  0 };
BmObjCityCommonResourceDescriptor bm_obj_city_common_resource_descriptor = {
    { city_common_model_archive_filename, bm_obj_city_common_model_names, bm_obj_city_common_motion_names, 22, 13 }, 0
};
