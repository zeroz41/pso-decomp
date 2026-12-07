#include "types.h"
#include "pso/npc/TObjNpcNurseBase.h"
#include "pso/object/TObjControl.h"
#include "pso/player/TObjPlayer.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include "pso/system/task/TMainTask.h"

const char *bm_n_nurse_i_body_motion_names[1] = { NULL };
__declspec(section ".data") const char *bm_n_nurse_i_body_model_names[2] = { "n_nurse_i_body.nj", NULL };
BmlResourceDescriptor bm_n_nurse_i_body_resource_descriptor = { "bm_n_nurse_i_body.bml", bm_n_nurse_i_body_model_names,
                                                                bm_n_nurse_i_body_motion_names, 1, 0 };
const char *TObjNpcNurseBase::name = "TObjNpcNurseBase";
BmlResource *TObjNpcNurseBase::shared_model_resource;

TObjNpcNurseBase::TObjNpcNurseBase(TObject *parent, EnemyPlacement *set_data) : TObjNpcFemale(parent) {
    this->m_name = name;
    this->apply_set_data(set_data);
    init_position_vectors();
    this->model = shared_model_resource->models->model;
    this->texlist = shared_model_resource->models->texlist;
    this->setup_common();
}

TObjNpcNurseBase::~TObjNpcNurseBase() {}

void TObjNpcNurseBase::load_shared_data() {
    BmlResource *resource = new BmlResource(1, &bm_n_nurse_i_body_resource_descriptor, 0, 0, NULL);
    shared_model_resource = resource;
}

void TObjNpcNurseBase::free_shared_data() {
    if (shared_model_resource != NULL) {
        delete shared_model_resource;
        shared_model_resource = NULL;
    }
}

TObjEnemy *TObjNpcNurseBase::create(EnemyPlacement *set_data) {
    TObjControl *control = new TObjControl(tl_04);
    return new TObjNpcNurseBase(control, set_data);
}
