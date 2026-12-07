#include "types.h"
#include "pso/npc/TObjNpcSoldierBase.h"
#include "pso/object/TObjControl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/task/TMainTask.h"

const char *bm_n_gunb2_i_body_motion_names[1] = { NULL };
__declspec(section ".data") const char *bm_n_gunb2_i_body_model_names[2] = { "n_gunb2_i_body.nj", NULL };
BmlResourceDescriptor TObjNpcSoldierBase::body_resource_desc = { "bm_n_gunb2_i_body.bml", bm_n_gunb2_i_body_model_names,
                                                                 bm_n_gunb2_i_body_motion_names, 1, 0 };
const char *TObjNpcSoldierBase::name = "TObjNpcSoldierBase";
BmlResource *TObjNpcSoldierBase::shared_model_resource;

TObjNpcSoldierBase::TObjNpcSoldierBase(TObject *parent, EnemyPlacement *set_data) : TObjNpcMale(parent) {
    this->m_name = name;
    this->apply_set_data(set_data);
    init_position_vectors();
    this->model = shared_model_resource->models->model;
    this->texlist = shared_model_resource->models->texlist;
    this->setup_common();
}

TObjNpcSoldierBase::~TObjNpcSoldierBase() {}

void TObjNpcSoldierBase::load_shared_resource() {
    BmlResource *resource = new BmlResource(1, &body_resource_desc, 0, 0, NULL);
    shared_model_resource = resource;
}

void TObjNpcSoldierBase::release_static_instance() {
    if (shared_model_resource != NULL) {
        delete shared_model_resource;
        shared_model_resource = NULL;
    }
}

TObjEnemy *TObjNpcSoldierBase::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjNpcSoldierBase(control, set_data);
}
