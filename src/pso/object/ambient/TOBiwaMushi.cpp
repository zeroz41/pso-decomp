#include "pso/system/BmlAccessors.h"
#include "pso/system/scene/TSceneMaterial.h"
#include "types.h"
#include "pso/system/BmlResource.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <ginja/GinjaModel.h>
#include "pso/system/NinjaTypes.h"
#include <ginja/AngleLookup.h>
#include "pso/boss/olgaflow/TBoss6PlotFalz.h"
#include "pso/object/ambient/TOBiwaMushi.h"
#include "pso/object/TOMekaFish00.h"
#include "pso/object/TOMekaFish01.h"
#include <stdlib.h>
#include "AngleUnits.h"

const char *bm_obj_meka_fish_0_model_names[2] = { "uotitti_30_a.gj", NULL };
const char *bm_obj_meka_fish_0_motion_names[2] = { "uotitti_30_a.njm", NULL };
BmlResourceDescriptor bm_obj_meka_fish_0_resource_descriptor = { "bm_obj_meka_fish_0.bml",
                                                                 bm_obj_meka_fish_0_model_names,
                                                                 bm_obj_meka_fish_0_motion_names, 1, 1 };
const char *bm_obj_meka_fish_1_model_names[2] = { "uotitti_30_a_1.gj", NULL };
const char *bm_obj_meka_fish_1_motion_names[2] = { "uotitti_30_a_1.njm", NULL };
BmlResourceDescriptor bm_obj_meka_fish_1_resource_descriptor = { "bm_obj_meka_fish_1.bml",
                                                                 bm_obj_meka_fish_1_model_names,
                                                                 bm_obj_meka_fish_1_motion_names, 1, 1 };
const char *bm_obj_jungle_biwamushi_model_names[2] = { "fe_obj_biwamushi.gj", NULL };
const char *bm_obj_jungle_biwamushi_motion_names[2] = { "fe_obj_biwamushi.njm", NULL };
BmlResourceDescriptor bm_obj_jungle_biwamushi_resource_descriptor = { "bm_obj_jungle_biwamushi.bml",
                                                                      bm_obj_jungle_biwamushi_model_names,
                                                                      bm_obj_jungle_biwamushi_motion_names, 1, 1 };

const char *TOMekaFish00::class_name = "TOMekaFish00";
const char *TOMekaFish01::class_name = "TOMekaFish01";
const char *TOBiwaMushi::class_name = "TOBiwaMushi";
BmlResource *TOMekaFish00::model_resource;
BmlResource *TOMekaFish01::model_resource;
BmlResource *TOBiwaMushi::model_resource;

TOMekaFish00::TOMekaFish00(ObjectSetData *set_data) {
    m_name = class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(model_resource, 0);
    texlist = get_bml_texlist(model_resource, 0);
    motion = get_bml_motion(model_resource, 0);
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 1.1f;
    view_range = 500.0f;
    model_radius = static_cast<SceneModel *>(model->model)->center[0];
    object_state = 0;
    bob_rate = __fmadds(0.1f, (f32)set_params[0], 1.0f);
    bob_angle_step = DEGREES_TO_ANGLE * (360.0f / (30.0f / bob_rate));
    bob_angle = DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand()));
    bob_height = __fmadds(0.1f, (f32)set_params[1], 1.0f);
    bob_offset = bob_height * sin_table_lookup(bob_angle);
}

TOMekaFish00::~TOMekaFish00() {}

void TOMekaFish00::load_shared_resource() {
    BmlResource *resource = new BmlResource(1, &bm_obj_meka_fish_0_resource_descriptor, 0, 0, NULL);
    model_resource = resource;
}

void TOMekaFish00::release_static_instance() {
    if (model_resource != NULL) {
        delete model_resource;
        model_resource = NULL;
    }
}

TObjBase *TOMekaFish00::create(ObjectSetData *set_data) {
    return new TOMekaFish00(set_data);
}

TOMekaFish01::TOMekaFish01(ObjectSetData *set_data) {
    m_name = class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(model_resource, 0);
    texlist = get_bml_texlist(model_resource, 0);
    motion = get_bml_motion(model_resource, 0);
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 1.1f;
    view_range = 500.0f;
    model_radius = static_cast<SceneModel *>(model->model)->center[0];
    object_state = 0;
    bob_rate = __fmadds(0.1f, (f32)set_params[0], 1.0f);
    bob_angle_step = DEGREES_TO_ANGLE * (360.0f / (30.0f / bob_rate));
    bob_angle = DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand()));
    bob_height = __fmadds(0.1f, (f32)set_params[1], 1.0f);
    bob_offset = bob_height * sin_table_lookup(bob_angle);
}

TOMekaFish01::~TOMekaFish01() {}

void TOMekaFish01::load_shared_resource() {
    BmlResource *resource = new BmlResource(1, &bm_obj_meka_fish_1_resource_descriptor, 0, 0, NULL);
    model_resource = resource;
}

void TOMekaFish01::free_static_data() {
    if (model_resource != NULL) {
        delete model_resource;
        model_resource = NULL;
    }
}

TObjBase *TOMekaFish01::create(ObjectSetData *set_data) {
    return new TOMekaFish01(set_data);
}

TOBiwaMushi::TOBiwaMushi(ObjectSetData *set_data) {
    m_name = class_name;
    apply_object_set_data(set_data);
    model = get_bml_model(model_resource, 0);
    texlist = get_bml_texlist(model_resource, 0);
    motion = get_bml_motion(model_resource, 0);
    animation_end_frame = (f32)motion->nbFrame - 1.0f;
    animation_step = 1.1f;
    view_range = 500.0f;
    model_radius = static_cast<SceneModel *>(model->model)->center[0];
    object_state = 0;
    bob_rate = __fmadds(0.1f, (f32)set_params[0], 1.0f);
    bob_angle_step = DEGREES_TO_ANGLE * (360.0f / (30.0f / bob_rate));
    bob_angle = DEGREES_TO_ANGLE * (360.0f * ((1.0f / 32768.0f) * (f32)rand()));
    bob_height = __fmadds(0.1f, (f32)set_params[1], 1.0f);
    bob_offset = bob_height * sin_table_lookup(bob_angle);
}

TOBiwaMushi::~TOBiwaMushi() {}

void TOBiwaMushi::load_resource_instance() {
    BmlResource *resource = new BmlResource(1, &bm_obj_jungle_biwamushi_resource_descriptor, 0, 0, NULL);
    model_resource = resource;
}

void TOBiwaMushi::free_shared_data() {
    if (model_resource != NULL) {
        delete model_resource;
        model_resource = NULL;
    }
}

TObjBase *TOBiwaMushi::create(ObjectSetData *set_data) {
    return new TOBiwaMushi(set_data);
}
