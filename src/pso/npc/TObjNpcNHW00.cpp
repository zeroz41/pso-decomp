#include "pso/system/memory.h"
#include "types.h"
#include "pso/npc/TObjNpcNHW00.h"
#include "pso/object/TObjControl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/render/GinjaTexture.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/system/task/TMainTask.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/network/TLobby.h"
#include "pso/system/MallocLoadFilePrc.h"

const char *TObjNpcNHW00::name = "TObjNpcNHW00";
NJS_OBJECT **TObjNpcNHW00::shared_named_model_object;
NJS_TEXLIST *TObjNpcNHW00::texture_gvm_handle;

TObjNpcNHW00::TObjNpcNHW00(TObject *parent, EnemyPlacement *set_data) : TObjNpcFemale(parent) {
    this->m_name = name;
    this->apply_set_data(set_data);
    init_position_vectors();
    this->model = (NJS_OBJECT *)*shared_named_model_object;
    this->texlist = texture_gvm_handle;
    this->setup_common();
}

TObjNpcNHW00::~TObjNpcNHW00() {}

void TObjNpcNHW00::load_resources() {
    shared_named_model_object = static_cast<NJS_OBJECT **>(create_named_object("npc_b00_data.rel"));
    texture_gvm_handle = LoadPvmFileTls("n_b00_body.gvm");
}

void TObjNpcNHW00::free_static_resources() {
    if (texture_gvm_handle != NULL) {
        release_texture_list(texture_gvm_handle);
        safe_free(texture_gvm_handle);
        texture_gvm_handle = NULL;
    }
    if (shared_named_model_object != NULL) {
        free_resource_files_with_root(shared_named_model_object);
        shared_named_model_object = NULL;
    }
}

TObjEnemy *TObjNpcNHW00::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjNpcNHW00(control, set_data);
}
