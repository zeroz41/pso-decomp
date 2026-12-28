#include "pso/system/memory.h"
#include "types.h"
#include "pso/render/GinjaTexture.h"
#include "pso/object/TObjControl.h"
#include "pso/npc/TObjNpcHFW01.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/npc/TObjNpcForce.h"
#include "pso/network/TLobby.h"
#include "pso/npc/TObjNpcBase.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include "pso/render/GinjaTexture.h"

const char *TObjNpcHFW01::name = "TObjNpcHFW01";
NJS_OBJECT **TObjNpcHFW01::resource_node;
NJS_TEXLIST *TObjNpcHFW01::texture_handle;

TObjNpcHFW01::TObjNpcHFW01(TObject *parent, EnemyPlacement *set_data) : TObjNpcForce(parent) {
    this->m_name = name;
    this->apply_set_data(set_data);
    init_position_vectors();
    this->model = (NJS_OBJECT *)*resource_node;
    this->texlist = texture_handle;
    this->setup_common();
}

TObjNpcHFW01::~TObjNpcHFW01() {}

void TObjNpcHFW01::load_resources() {
    resource_node = static_cast<NJS_OBJECT **>(create_named_object("npc_g01_data.rel"));
    texture_handle = LoadPvmFileTls("n_g01_e_body.gvm");
}

void TObjNpcHFW01::free_static_resources() {
    if (texture_handle != NULL) {
        release_texture_list(texture_handle);
        safe_free(texture_handle);
        texture_handle = NULL;
    }
    if (resource_node != NULL) {
        free_resource_files_with_root(resource_node);
        resource_node = NULL;
    }
}

TObjEnemy *TObjNpcHFW01::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjNpcHFW01(control, set_data);
}
