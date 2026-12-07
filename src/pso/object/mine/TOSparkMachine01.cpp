#include "pso/system/BmlResource.h"
#include "types.h"

#include "pso/system/BmlResourceLoader.h"
#include "pso/system/NinjaTypes.h"
#include "pso/object/mine/TOSparkMachine01.h"
#include <ginja/GinjaMaterial.h>
#include <ginja/MatrixStack.h>
#include <ginja/MatrixStack.h>

#include "pso/effect/particle/TParticleCtrl.h"
#include <ginja/TextureState.h>
#include "pso/ui/frontend/TAdSinglePlyChrSelectGC.h"
#include "pso/system/BmlResourceDescriptor.h"
#include <stdlib.h>
#include "pso/system/task/TObject.h"
#include "pso/system/task/TMainTask.h"
#include <ginja/MatrixReflect.h>
#include "ArrayCount.h"

extern "C" {
extern const char *bm_fe_obj_tank_hikari_motion_names[1];
extern const char *bm_fe_obj_tank_hikari_model_names[2];
const char *bm_fe_obj_tank_hikari_motion_names[1] = { NULL };
__declspec(section ".data") const char *bm_fe_obj_tank_hikari_model_names[2] = { "fe_obj_tank_hikari.gj", NULL };
BmlResourceDescriptor bm_fe_obj_tank_hikari_resource_descriptor = { "bm_fe_obj_tank_hikari.bml",
                                                                    bm_fe_obj_tank_hikari_model_names,
                                                                    bm_fe_obj_tank_hikari_motion_names, 1, 0 };
const char *spark_machine01_name = "TOSparkMachine01";
BmlResource *spark_machine01_static_resource;
extern BmlResourceDescriptor bm_fe_obj_tank_hikari_resource_descriptor;
extern BmlResource *spark_machine01_static_resource;
extern const char *spark_machine01_name;
}

TOSparkMachine01::TOSparkMachine01(ObjectSetData *set_data) : TObjBase(tl_05) {
    s32 i;
    m_name = spark_machine01_name;
    apply_object_set_data(set_data);
    model = spark_machine01_static_resource->models[0].model;
    texlist = spark_machine01_static_resource->models[0].texlist;
    view_range = 500.0f;
    model_radius = 40.0f;
    actorFlags |= ACTOR_FLAG_OBJECT;
    for (i = 0; i < ARRAY_COUNT(spark_timer); i++) {
        spark_timer[i] = 0.0f;
        spark_on[i] = 0;
    }
    spark_speed = -0.98f + scale.x;
}

TOSparkMachine01::~TOSparkMachine01() {}

extern "C" {

void TOSparkMachine01::load_static_resource() {
    BmlResource *archive =
        new BmlResource(1, (BmlResourceDescriptor *)&bm_fe_obj_tank_hikari_resource_descriptor, 0, 0, NULL);
    spark_machine01_static_resource = archive;
}

void TOSparkMachine01::destroy_static_instance() {
    if (spark_machine01_static_resource != NULL) {
        delete (BmlResource *)spark_machine01_static_resource;
        spark_machine01_static_resource = NULL;
    }
}

TObjBase *TOSparkMachine01::create(ObjectSetData *set_data) {
    return new TOSparkMachine01(set_data);
}

void TOSparkMachine01::render() {
    NJS_OBJECT *n;
    s32 i;
    if (update_object_view_visibility(view_range, model_radius) != 0) {
        push_matrix();
        post_translate_matrix(&position.x);
        rotate_matrix_y(NULL, rotation.y);
        set_texture_list(texlist);
        n = model->child;
        begin_effect_render();
        for (i = 0; i < ARRAY_COUNT(spark_on); i++) {
            switch (spark_on[i]) {
            case 1:
                push_matrix();
                post_translate_matrix(n->pos);
                draw_ginja_model(n->model);
                pop_matrix();
                break;
            }
            n = n->sibling;
        }
        end_effect_render();
        pop_matrix();
    }
}

void TOSparkMachine01::run_task() {
    s32 i;
    if (0.0f < this->scale.y) {
        i = 0;
        do {
            update_spark_toggle(i);
            i += 1;
        } while (i < ARRAY_COUNT(spark_timer));
        return;
    }
    spark_on[3] = 0;
    spark_on[2] = 0;
    spark_on[0] = 0;
    update_spark_toggle(1);
}

void TOSparkMachine01::update_spark_toggle(s32 i) {
    switch (spark_on[i]) {
    case 1:
        spark_timer[i] += spark_speed;
        if ((1.0f / 32768.0f) * (f32)rand() < spark_timer[i]) {
            spark_on[i] = 0;
            spark_timer[i] = 0.0f;
        }
        break;
    default:
        spark_timer[i] += spark_speed;
        if ((1.0f / 32768.0f) * (f32)rand() < spark_timer[i]) {
            spark_on[i] = 1;
            spark_timer[i] = 0.0f;
        }
        break;
    }
}
}
