#include "pso/system/memory.h"
#include "types.h"
#include "pso/render/GinjaTexture.h"
#include "pso/object/TObjControl.h"
#include "pso/system/task/TMainTask.h"
#include "pso/npc/TObjNpcARW00.h"
#include "pso/render/psoLoadTexture.h"
#include "pso/system/MallocLoadFilePrc.h"
#include "pso/npc/TObjNpcFemale.h"
#include "pso/network/TLobby.h"
#include "pso/npc/TObjNpcBase.h"
#include "pso/npc/TObjNpcFemaleBase.h"
#include "pso/player/TObjPlayer.h"
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/SoundEffect.h"
#include "pso/render/GinjaTexture.h"

const char *TObjNpcARW00::name = "TObjNpcARW00";

NJS_OBJECT **TObjNpcARW00::static_model;
NJS_TEXLIST *TObjNpcARW00::gvm_texture_handle;

void TObjNpcARW00::play_voice() {
    play_sound_effect(0x40004C15, &position, 0, 0);
}

TObjNpcARW00::TObjNpcARW00(TObject *parent, EnemyPlacement *set_data) : TObjNpcFemale(parent) {
    this->m_name = name;
    this->apply_set_data(set_data);
    init_position_vectors();
    this->model = (NJS_OBJECT *)*static_model;
    this->texlist = gvm_texture_handle;
    this->setup_common();
}

TObjNpcARW00::~TObjNpcARW00() {}

void TObjNpcARW00::load_resources() {
    static_model = static_cast<NJS_OBJECT **>(create_named_object("npc_f00_data.rel"));
    gvm_texture_handle = LoadPvmFileTls("n_f00_w_body.gvm");
}

void TObjNpcARW00::free_resources() {
    if (gvm_texture_handle != NULL) {
        release_texture_list(gvm_texture_handle);
        safe_free(gvm_texture_handle);
        gvm_texture_handle = NULL;
    }
    if (static_model != NULL) {
        free_resource_files_with_root(static_model);
        static_model = NULL;
    }
}

TObjEnemy *TObjNpcARW00::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjNpcARW00(control, set_data);
}
