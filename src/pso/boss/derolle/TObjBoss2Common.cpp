#include "pso/boss/derolle/TObjBoss2Common.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/enemy/dd/TObjEneDD.h"
#include "pso/network/TLobby.h"
#include "pso/render/GinjaTexture.h"
#include "pso/render/psoLoadTexture.h"

#include "ArrayCount.h"

const char *bm_obj_boss2_common_model_names[] = {
    "fe_boss02iwa1.gj",
    "fe_boss02iwa2.gj",
    "fe_boss02iwa3.gj",
    "fe_crobj2.gj",
    "fe_crobj1.gj",
    "fe_crobj3.gj",
    "fe_obj001_complex3.gj",
    "fe_obj002_complex4.gj",
    "fe_obj003_obj1_1.gj",
    "fe_obj004_obj1.gj",
    "fe_obj006_grid2.gj",
    "fe_obj007_cube18_3.gj",
    "fe_obj008_cube18_3.gj",
    "fe_obj010_start.gj",
    "fe_obj001_muzu.gj",
    "fe_obj002_mizu.gj",
    "fe_obj003_mizu.gj",
    "fe_obj004_mizu.gj",
    "fe_obj006_mizu.gj",
    "fe_obj007_mizu.gj",
    "fe_obj008_mizu.gj",
    "fe_obj006_mizu1.gj",
    NULL,
};

const char *bm_obj_boss2_common_motion_names[] = { NULL };

BmlResourceDescriptor bm_obj_boss2_common_resource_descriptor = {
    "bm_obj_boss2_common.bml",
    bm_obj_boss2_common_model_names,
    bm_obj_boss2_common_motion_names,
    ARRAY_COUNT(bm_obj_boss2_common_model_names) - 1,
    0,
};

void *boss2_dermt_slot_table[7];
BmlResource *TObjBoss2Common::model_archive;
NJS_TEXLIST *TObjBoss2Common::texture_list;
const f32 boss2_tunnel_max_scroll_speed = 9.259259f;

void TObjBoss2Common::load_resources() {
    BmlResource *resource = new BmlResource(5, &bm_obj_boss2_common_resource_descriptor, 0, 0, NULL);
    model_archive = resource;
    texture_list = resource->models[6].texlist;
    if (TObjEneDD::check_v2_mode()) {
        psoLoadTexturePvmFile("obj_boss2_common_a.gvm", texture_list);
    } else {
        psoLoadTexturePvmFile("obj_boss2_common.gvm", texture_list);
    }
}

void TObjBoss2Common::free_resources() {
    s32 i;
    for (i = 0; i < ARRAY_COUNT(boss2_dermt_slot_table); i++) {
        boss2_dermt_slot_table[i] = 0;
    }
    release_texture_list(texture_list);
    delete model_archive;
    model_archive = 0;
}
