#include "pso/boss/dragon/TObjBoss1Common.h"
#include "pso/system/memory.h"
#include "pso/system/BmlResource.h"
#include "pso/boss/dragon/TObjBoss1Crater.h"
#include "types.h"
#include "pso/network/TLobby.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/render/GinjaTexture.h"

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

extern const char dragon_common_texture_filename[] = "obj_boss1_common.gvm";
extern const char dragon_common_alternate_bml_filename[] = "bm_obj_boss1_common_a.bml";
extern const char dragon_common_alternate_texture_filename[] = "obj_boss1_common_a.gvm";

void TObjBoss1Common::free_resources() {
    if (texture_list != NULL) {
        release_texture_list(texture_list);
        safe_free(texture_list);
        texture_list = NULL;
    }
    delete model_archive;
    model_archive = 0;
}
